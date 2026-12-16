/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 Sylvain Labopin
 */

/**
 * @file osal_stdio_win32.c
 * @ingroup osal_stdio_internal_group
 * @brief Windows implementation of OSAL standard input services.
 *
 * @details
 * Requires Windows 7 or later and a multithreaded C runtime.
 * Define _WIN32_WINNT >= 0x0601 before including Windows headers.
 *
 * Provides the standard input handle and implements blocking reads,
 * non-blocking single-byte reads, and input preparation and restoration.
 *
 * Before preparation, blocking reads use fread() directly. Preparation
 * creates a worker thread that reads one byte on demand. While input is
 * prepared, both read operations consume results published by this worker.
 * Non-blocking reads return WOULD_BLOCK when no result is available yet.
 *
 * Input restoration requests worker termination, attempts to cancel pending
 * synchronous I/O, and waits for the worker to exit before releasing its
 * resources. Any unconsumed byte is pushed back into the standard stream.
 * If termination or pushback fails, state is retained so restoration can
 * be retried. Handle cleanup failures invoke lexleo_panic().
 */

#include "internal/osal_stdio_internal.h"

#include "lexleo_policy/lexleo_assert.h"
#include "lexleo_policy/cstd/lexleo_cstd_types.h"
#include "lexleo_policy/cstd/lexleo_cstd_io.h"
#include "lexleo_policy/cstd/lexleo_cstd_errno.h"
#include "lexleo_policy/win32/lexleo_win32_base.h"
#include "lexleo_policy/win32/lexleo_win32_process.h"
#include "lexleo_policy/lexleo_panic.h"

/* Cancellation retry interval and total wait budget, in milliseconds. */
#define OSAL_STDIO_CANCEL_SLICE_MS 10UL
#define OSAL_STDIO_STOP_WAIT_MS 1000UL

typedef struct osal_stdio_win32_info_t {
    HANDLE read_requested_event;
    HANDLE read_result_available_event;
    HANDLE worker;
    LONG stop_requested;
    bool input_prepared;
    bool request_pending;

    /* Published by read_result_available_event;
     * consumed before another request is sent. */
    uint8_t byte;
	bool byte_available;
	osal_stdio_status_t worker_read_st;
} osal_stdio_win32_info_t;

static osal_stdio_win32_info_t g_stdin_info = { 0 };

static OSAL_STDIO g_stdin = {
    .fp = NULL,
    .platform_info = &g_stdin_info
};

OSAL_STDIO *osal_stdio_platform_stdin(void)
{
    if (!g_stdin.fp) {
        g_stdin.fp = stdin;
    }
    return &g_stdin;
}

static bool stop_requested(osal_stdio_win32_info_t *info)
{
    return InterlockedCompareExchange(&info->stop_requested, 0, 0) != 0;
}

static unsigned __stdcall input_worker(void *arg)
{
	LEXLEO_ASSERT(arg);

    OSAL_STDIO *stdio = arg;
	osal_stdio_win32_info_t *info = stdio->platform_info;

	LEXLEO_ASSERT(stdio->fp && info);

    for (;;) {
        DWORD wait = WaitForSingleObject(info->read_requested_event, INFINITE);
        if (wait != WAIT_OBJECT_0) {
            return 1;
        }
        if (stop_requested(info)) {
            return 0;
        }

    	LEXLEO_ASSERT(!info->byte_available);

    	info->worker_read_st = OSAL_STDIO_STATUS_OK;
    	clearerr(stdio->fp);
    	errno = 0;
    	size_t n = fread(&info->byte, 1, 1, stdio->fp);
    	int saved_errno = errno;
        if (n == 1) {
        	info->byte_available = true;
        } else if (feof(stdio->fp)) {
        	info->worker_read_st = OSAL_STDIO_STATUS_EOF;
        } else if (saved_errno != 0) {
        	info->worker_read_st = osal_stdio_map_errno(saved_errno);
        } else {
        	info->worker_read_st = OSAL_STDIO_STATUS_IO_ERROR;
        }

        /* Publish even if stop arrived during fread: retain a returned byte. */
        if (!SetEvent(info->read_result_available_event)) {
            return 1;
        }
        if (stop_requested(info)) {
            return 0;
        }
    }
}

size_t osal_stdio_platform_read(
    void *ptr,
    size_t size,
    size_t nmemb,
    OSAL_STDIO *stdio,
    osal_stdio_status_t *st)
{
	LEXLEO_ASSERT(stdio && stdio->fp && stdio->platform_info);

	osal_stdio_win32_info_t *info =
		(osal_stdio_win32_info_t*)stdio->platform_info;

	if (st) {
		*st = OSAL_STDIO_STATUS_OK;
	}

	if (size == 0 || nmemb == 0) {
		return 0;
	}

	LEXLEO_ASSERT(ptr);

	if (nmemb > SIZE_MAX / size || stop_requested(info)) {
		if (st) {
			*st = OSAL_STDIO_STATUS_INVALID;
		}
		return 0;
	}

	/* Usual fread usage. */
	if (!info->input_prepared) {
		LEXLEO_ASSERT(!info->worker);
		clearerr(stdio->fp);
		errno = 0;
		size_t ret = fread(ptr, size, nmemb, stdio->fp);
		int saved_errno = errno;
		if (ferror(stdio->fp) && st) {
			*st = osal_stdio_map_errno(saved_errno);
		} else if (feof(stdio->fp) && st) {
			*st = OSAL_STDIO_STATUS_EOF;
		} else  if (st) {
			*st = OSAL_STDIO_STATUS_OK;
		}
		return ret;
	}

	/* Read through the thread input_worker. */
	size_t requested_bytes_nb = size * nmemb;
	size_t read_bytes_nb = 0;
	uint8_t *bytes = ptr;
	HANDLE waits[2] = {info->read_result_available_event, info->worker};
	while (read_bytes_nb < requested_bytes_nb) {
		if (!info->request_pending) {
			if (!SetEvent(info->read_requested_event)) {
				if  (st) {
					*st = OSAL_STDIO_STATUS_IO_ERROR;
				}
				break;
			}
			info->request_pending = true;
		}
		DWORD wait =
			WaitForMultipleObjects(
				2,
				waits,
				false,
				INFINITE
			);
		if (wait != WAIT_OBJECT_0) {
			if (st) {
				*st = OSAL_STDIO_STATUS_IO_ERROR;
			}
			break;
		}
		if (info->byte_available) {
			*bytes++ = info->byte;
			read_bytes_nb++;
			info->byte_available = false;
		}
		if (st) {
			*st = info->worker_read_st;
		}
		info->request_pending = false;
		if (info->worker_read_st != OSAL_STDIO_STATUS_OK) {
			break;
		}
	}

	return read_bytes_nb / size;
}

osal_stdio_status_t osal_stdio_platform_try_read_byte(
    uint8_t *out,
    OSAL_STDIO *stdio)
{ /* Read through the thread input_worker so that it doesn't block. */
	LEXLEO_ASSERT(stdio && stdio->fp && stdio->platform_info && out);

	osal_stdio_win32_info_t *info =
		(osal_stdio_win32_info_t*)stdio->platform_info;

	LEXLEO_ASSERT(info->worker && info->input_prepared);

	if (stop_requested(info)) {
		return OSAL_STDIO_STATUS_INVALID;
	}

	if (!info->request_pending) {
		if (!SetEvent(info->read_requested_event)) {
			return OSAL_STDIO_STATUS_IO_ERROR;
		}
		info->request_pending = true;
	}

	HANDLE waits[2] = {info->read_result_available_event, info->worker};
	DWORD wait =
		WaitForMultipleObjects(
			2,
			waits,
			false,
			0
		);
	switch (wait) {
		case WAIT_OBJECT_0: {
			if (info->byte_available) {
				*out = info->byte;
				info->byte_available = false;
			}
			info->request_pending = false;
			return info->worker_read_st;
		}
		case WAIT_OBJECT_0 + 1: {
			return OSAL_STDIO_STATUS_IO_ERROR;
		}
		case WAIT_TIMEOUT: {
			return OSAL_STDIO_STATUS_WOULD_BLOCK;
		}
		default: {
			return OSAL_STDIO_STATUS_IO_ERROR;
		}
	}
}

/* Used only before worker creation, or after its termination is confirmed. */
static bool close_handles(osal_stdio_win32_info_t *info)
{
    bool ok = true;
    if (info->read_requested_event) {
        if (!CloseHandle(info->read_requested_event)) {
            ok = false;
        }
        info->read_requested_event = NULL;
    }
    if (info->read_result_available_event) {
        if (!CloseHandle(info->read_result_available_event)) {
            ok = false;
        }
        info->read_result_available_event = NULL;
    }
	if (info->worker) {
		if (!CloseHandle(info->worker)) {
			ok = false;
		}
		info->worker = NULL;
	}
    return ok;
}

osal_stdio_status_t osal_stdio_platform_prepare_input(OSAL_STDIO *stdio)
{
    LEXLEO_ASSERT(
		   stdio
		&& stdio->fp
		&& stdio->fp == stdin
		&& stdio->platform_info
	);

    osal_stdio_win32_info_t *info = stdio->platform_info;

	LEXLEO_ASSERT(
		   !info->input_prepared
		&& !info->read_requested_event
		&& !info->read_result_available_event
		&& !info->worker
		&& !info->stop_requested
		&& !info->request_pending
		&& !info->byte_available
	);

    info->read_requested_event = CreateEventW(NULL, FALSE, FALSE, NULL);
    if (!info->read_requested_event) {
        return OSAL_STDIO_STATUS_IO_ERROR;
    }
    info->read_result_available_event = CreateEventW(NULL, FALSE, FALSE, NULL);
    if (!info->read_result_available_event) {
        if (!close_handles(info)) {
        	lexleo_panic(
				"osal_stdio: failed to close handles "
				"during input preparation cleanup"
			);
        }
        return OSAL_STDIO_STATUS_IO_ERROR;
    }

	info->worker_read_st = OSAL_STDIO_STATUS_OK;
    info->worker =
    	(HANDLE)_beginthreadex(
    		NULL,
    		0,
    		input_worker,
    		stdio,
    		0,
    		NULL
    	);
	if (!info->worker) {
		if (!close_handles(info)) {
			lexleo_panic(
				"osal_stdio: failed to close handles "
				"during input preparation cleanup"
			);
		}
		return OSAL_STDIO_STATUS_IO_ERROR;
	}

	info->input_prepared = true;

	return OSAL_STDIO_STATUS_OK;
}

osal_stdio_status_t osal_stdio_platform_restore_input(OSAL_STDIO *stdio)
{
    LEXLEO_ASSERT(
		   stdio
		&& stdio->fp
		&& stdio->fp == stdin
		&& stdio->platform_info
	);

    osal_stdio_win32_info_t *info = stdio->platform_info;
    if (!info->input_prepared) {
        return OSAL_STDIO_STATUS_OK;
    }

    InterlockedExchange(&info->stop_requested, 1);
    if (!SetEvent(info->read_requested_event)) {
        return OSAL_STDIO_STATUS_IO_ERROR;
    }

    ULONGLONG start = GetTickCount64();
    for (;;) {
        DWORD wait = WaitForSingleObject(info->worker, 0);
        if (wait == WAIT_OBJECT_0) {
            break;
        }
        if (wait != WAIT_TIMEOUT) {
            return OSAL_STDIO_STATUS_IO_ERROR;
        }

        /*
         * Retry: the worker may have passed its stop check without issuing
         * its synchronous I/O yet. ERROR_NOT_FOUND is not proof of exit.
         * Even successful cancellation must be followed by a join.
         */
        (void)CancelSynchronousIo(info->worker);
        wait = WaitForSingleObject(info->worker, OSAL_STDIO_CANCEL_SLICE_MS);
        if (wait == WAIT_OBJECT_0) {
            break;
        }
        if (
        	   wait != WAIT_TIMEOUT
        	|| GetTickCount64() - start >= OSAL_STDIO_STOP_WAIT_MS
        ) {
            /* Retain every resource; the worker may still be using it. */
            return OSAL_STDIO_STATUS_IO_ERROR;
        }
    }

    /* No worker or public reader must access the FILE at this point. */
    clearerr(stdio->fp);
    if (info->byte_available) {
        if (ungetc(info->byte, stdio->fp) == EOF) {
            return OSAL_STDIO_STATUS_IO_ERROR;
        }
        info->byte_available = false;
    }

    if (!close_handles(info)) {
    	lexleo_panic(
			"osal_stdio: failed to close handles during input restoration"
		);
    }

	info->request_pending = false;
    info->input_prepared = false;
    InterlockedExchange(&info->stop_requested, 0);

	return OSAL_STDIO_STATUS_OK;
}
