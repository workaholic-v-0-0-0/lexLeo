/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 Sylvain Labopin
 */

/**
 * @file osal_stdio.c
 * @ingroup osal_stdio_internal_group
 * @brief Common implementation of the default `osal_stdio` backend.
 *
 * @details
 * Provides standard output and error handles, output operations, and
 * errno-to-status mapping.
 *
 * Exposes common and platform-specific services through the injectable
 * `osal_stdio_ops_t` operations table.
 */

#include "internal/osal_stdio_internal.h"

#include "osal/stdio/osal_stdio_ops.h"

#include "lexleo_policy/cstd/lexleo_cstd_types.h"
#include "lexleo_policy/lexleo_assert.h"
#include "lexleo_policy/cstd/lexleo_cstd_io.h"
#include "lexleo_policy/cstd/lexleo_cstd_errno.h"

static struct OSAL_STDIO g_stdout = {
	.fp = NULL,
	.platform_info = NULL /* N/A */
};

static struct OSAL_STDIO g_stderr = {
	.fp = NULL,
	.platform_info = NULL /* N/A */
};

static OSAL_STDIO *osal_stdio_stdout(void)
{
	if (!g_stdout.fp) g_stdout.fp = stdout;
	return &g_stdout;
}

static OSAL_STDIO *osal_stdio_stderr(void)
{
	if (!g_stderr.fp) g_stderr.fp = stderr;
	return &g_stderr;
}

osal_stdio_status_t osal_stdio_map_errno(int errnum)
{
#ifdef EAGAIN
	if (errnum == EAGAIN) {
		return OSAL_STDIO_STATUS_WOULD_BLOCK;
	}
#endif

#ifdef EWOULDBLOCK
	if (errnum == EWOULDBLOCK) {
		return OSAL_STDIO_STATUS_WOULD_BLOCK;
	}
#endif

#ifdef EINVAL
	if (errnum == EINVAL) {
		return OSAL_STDIO_STATUS_INVALID;
	}
#endif

	return OSAL_STDIO_STATUS_IO_ERROR;
}

static size_t osal_stdio_write(
	const void *ptr,
	size_t size,
	size_t nmemb,
	OSAL_STDIO *stdio,
	osal_stdio_status_t *st)
{
	LEXLEO_ASSERT(ptr && stdio && stdio->fp);
	if (st) {
		*st = OSAL_STDIO_STATUS_OK;
	}
	clearerr(stdio->fp);
	errno = 0;
	size_t ret = fwrite(ptr, size, nmemb, stdio->fp);
	int saved_errno = errno;
	if (ferror(stdio->fp) && st) {
		*st = osal_stdio_map_errno(saved_errno);
	}
	return ret;
}

static osal_stdio_status_t osal_stdio_flush(OSAL_STDIO *stdio)
{
	LEXLEO_ASSERT(stdio && stdio->fp);
	if (fflush(stdio->fp) == 0) {
		return OSAL_STDIO_STATUS_OK;
	} else {
		return osal_stdio_map_errno(errno);
	}
}

const osal_stdio_ops_t *osal_stdio_default_ops(void)
{
	static const osal_stdio_ops_t OPS = {
		.get_stdin = osal_stdio_platform_stdin,
		.get_stdout = osal_stdio_stdout,
		.get_stderr = osal_stdio_stderr,
		.read = osal_stdio_platform_read,
		.try_read_byte = osal_stdio_platform_try_read_byte,
		.write = osal_stdio_write,
		.flush = osal_stdio_flush,
		.prepare_input = osal_stdio_platform_prepare_input,
		.restore_input = osal_stdio_platform_restore_input
	};
	return &OPS;
}
