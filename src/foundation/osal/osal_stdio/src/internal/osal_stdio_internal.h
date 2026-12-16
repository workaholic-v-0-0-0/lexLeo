/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 Sylvain Labopin
 */

/**
 * @file osal_stdio_internal.h
 * @ingroup osal_stdio_internal_group
 * @brief Private types and services for the default `osal_stdio` backend.
 *
 * @details
 * Defines the private standard stream handle and declares the services
 * shared between the common implementation and platform-specific backends.
 */

#ifndef LEXLEO_OSAL_STDIO_INTERNAL_H
#define LEXLEO_OSAL_STDIO_INTERNAL_H

#include "osal/stdio/osal_stdio_types.h"

#include "lexleo_policy/cstd/lexleo_cstd_types.h"
#include "lexleo_policy/cstd/lexleo_cstd_io.h"

struct OSAL_STDIO {
	FILE *fp;
	void *platform_info;
};

OSAL_STDIO *osal_stdio_platform_stdin(void);

osal_stdio_status_t osal_stdio_map_errno(int errnum);
osal_stdio_status_t osal_stdio_platform_prepare_input(OSAL_STDIO *stdio);
osal_stdio_status_t osal_stdio_platform_restore_input(OSAL_STDIO *stdio);

size_t osal_stdio_platform_read(
	void *ptr,
	size_t size,
	size_t nmemb,
	OSAL_STDIO *stdio,
	osal_stdio_status_t *st);

osal_stdio_status_t osal_stdio_platform_try_read_byte(
	uint8_t *out,
	OSAL_STDIO *stdio);

#endif /* LEXLEO_OSAL_STDIO_INTERNAL_H */
