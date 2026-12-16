/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 Sylvain Labopin
 */

#ifndef _POSIX_C_SOURCE
#define _POSIX_C_SOURCE 200809L
#endif

/**
 * @file osal_stdio_posix.c
 * @ingroup osal_stdio_internal_group
 * @brief POSIX implementation of OSAL standard input services.
 *
 * @details
 * Provides the standard input handle and implements blocking reads,
 * non-blocking single-byte reads, and input preparation and restoration.
 *
 * Preparation saves the initial descriptor flags and enables O_NONBLOCK.
 * Blocking reads temporarily disable O_NONBLOCK when necessary and attempt
 * to restore the previous flags before returning. Non-blocking reads
 * require prepared input and check that O_NONBLOCK is still enabled.
 *
 * Input restoration reinstates the flags saved during preparation.
 */

#include "internal/osal_stdio_internal.h"

#include "lexleo_policy/lexleo_assert.h"
#include "lexleo_policy/cstd/lexleo_cstd_errno.h"
#include "lexleo_policy/posix/lexleo_posix_fcntl.h"

typedef struct osal_stdio_posix_info_t {
	int fd;
	int initial_flags;
	bool input_prepared;
} osal_stdio_posix_info_t;

static osal_stdio_posix_info_t g_stdin_info = {
	.fd = -1,
	.initial_flags = 0,
	.input_prepared = false
};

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

size_t osal_stdio_platform_read(
    void *ptr,
    size_t size,
    size_t nmemb,
    OSAL_STDIO *stdio,
    osal_stdio_status_t *st)
{
    LEXLEO_ASSERT(
    	   stdio
    	&& stdio->fp
    	&& stdio->fp == stdin
		&& stdio->platform_info
    );

	osal_stdio_posix_info_t *info = stdio->platform_info;

	LEXLEO_ASSERT(!info->input_prepared || info->fd >= 0);

    if (st) {
	    *st = OSAL_STDIO_STATUS_OK;
    }

    if (size == 0 || nmemb == 0) {
        return 0;
    }

	LEXLEO_ASSERT(ptr);

	if (nmemb > SIZE_MAX / size) {
		if (st) {
			*st = OSAL_STDIO_STATUS_INVALID;
		}
		return 0;
	}

    size_t ret = 0;

	int fd = (info->input_prepared) ? info->fd : fileno(stdio->fp);
    if (fd == -1) {
    	if (st) {
    		*st = osal_stdio_map_errno(errno);
    	}
    	return ret;
    }

    int saved_flags = fcntl(fd, F_GETFL);
    if (saved_flags == -1) {
    	if (st) {
    		*st = osal_stdio_map_errno(errno);
    	}
    	return ret;
    }

    if (saved_flags & O_NONBLOCK) {
        if (fcntl(fd, F_SETFL, saved_flags & ~O_NONBLOCK) == -1) {
        	if (st) {
        		*st = osal_stdio_map_errno(errno);
        	}
        	return ret;
        }
    }

    clearerr(stdio->fp);
	errno = 0;
    ret = fread(ptr, size, nmemb, stdio->fp);
    int saved_errno = errno;

    if (ferror(stdio->fp) && st) {
    	*st = osal_stdio_map_errno(saved_errno);
    } else if (feof(stdio->fp) && st) {
        *st = OSAL_STDIO_STATUS_EOF;
    }

    /*
     * Restore the previous mode even if the read encountered EOF
     * or an error. Preserve the count of elements already read.
     */
    if (saved_flags & O_NONBLOCK) {
        if (fcntl(fd, F_SETFL, saved_flags) == -1 && st) {
            *st = OSAL_STDIO_STATUS_IO_ERROR;
        }
    }

	return ret;
}

osal_stdio_status_t osal_stdio_platform_try_read_byte
(
    uint8_t *out,
    OSAL_STDIO *stdio
) {
	LEXLEO_ASSERT(
		   out
		&& stdio
		&& stdio->fp
		&& stdio->fp == stdin
		&& stdio->platform_info
	);

	osal_stdio_posix_info_t *info = stdio->platform_info;

	LEXLEO_ASSERT(info->input_prepared && info->fd >= 0);

	osal_stdio_status_t st = OSAL_STDIO_STATUS_OK;

    int fd = info->fd;

    int flags = fcntl(fd, F_GETFL);
    if (flags == -1) {
        return osal_stdio_map_errno(errno);
    }

    if (!(flags & O_NONBLOCK)) {
        return OSAL_STDIO_STATUS_INVALID;
    }

    clearerr(stdio->fp);
	errno = 0;
    size_t n = fread(out, 1, 1, stdio->fp);
    int saved_errno = errno;

    if (ferror(stdio->fp)) {
        st = osal_stdio_map_errno(saved_errno);

        if (st == OSAL_STDIO_STATUS_WOULD_BLOCK) {
            clearerr(stdio->fp);
        }
    } else if (feof(stdio->fp)) {
        st = OSAL_STDIO_STATUS_EOF;
    } else if (n != 1) {
    	st = OSAL_STDIO_STATUS_IO_ERROR;
    }

	return st;
}

osal_stdio_status_t osal_stdio_platform_prepare_input(OSAL_STDIO *stdio)
{
	LEXLEO_ASSERT(
		   stdio
		&& stdio->fp
		&& stdio->fp == stdin
		&& stdio->platform_info
	);

	osal_stdio_posix_info_t *info = stdio->platform_info;

	LEXLEO_ASSERT(!info->input_prepared);

	int fd = fileno(stdio->fp);
	if (fd == -1) {
		return osal_stdio_map_errno(errno);
	}

	int flags = fcntl(fd, F_GETFL);
	if (flags == -1) {
		return osal_stdio_map_errno(errno);
	}

	if (!(flags & O_NONBLOCK)) {
		if (fcntl(fd, F_SETFL, flags | O_NONBLOCK) == -1) {
			return osal_stdio_map_errno(errno);
		}
	}

	info->fd = fd;
	info->initial_flags = flags;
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

	osal_stdio_posix_info_t *info = stdio->platform_info;
	if (!info->input_prepared) {
		return OSAL_STDIO_STATUS_OK;
	}

	LEXLEO_ASSERT(info->fd != -1);

	if (fcntl(info->fd, F_SETFL, info->initial_flags) == -1) {
		return osal_stdio_map_errno(errno);
	}

	info->input_prepared = false;
	info->fd = -1;

	return OSAL_STDIO_STATUS_OK;
}
