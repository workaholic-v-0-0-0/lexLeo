/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 Sylvain Labopin
 */

/**
 * @file osal_stdio_types.h
 * @ingroup osal_stdio_api
 * @brief Public types for the `osal_stdio` module.
 */

#ifndef LEXLEO_OSAL_STDIO_TYPES_H
#define LEXLEO_OSAL_STDIO_TYPES_H

typedef struct OSAL_STDIO OSAL_STDIO;

typedef struct osal_stdio_ops_t osal_stdio_ops_t;

/**
 * @brief Portable status codes for low-level OSAL standard stream operations.
 */
typedef enum osal_stdio_status_t {

	/** Operation completed successfully. */
	OSAL_STDIO_STATUS_OK = 0,

	/** End of input was encountered. */
	OSAL_STDIO_STATUS_EOF,

	/** The operation could not complete without blocking. */
	OSAL_STDIO_STATUS_WOULD_BLOCK,

	/** An argument or the current state is invalid for this operation. */
	OSAL_STDIO_STATUS_INVALID,

	/** An input/output operation failed. */
	OSAL_STDIO_STATUS_IO_ERROR

} osal_stdio_status_t;

#endif /* LEXLEO_OSAL_STDIO_TYPES_H */
