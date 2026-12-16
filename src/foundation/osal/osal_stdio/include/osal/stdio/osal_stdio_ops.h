/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 Sylvain Labopin
 */

/**
 * @file osal_stdio_ops.h
 * @ingroup osal_stdio_api
 * @brief Injectable standard I/O operations table for the `osal_stdio` module.
 *
 * @details
 * This header declares the standard I/O operations interface used to inject
 * standard stream services into modules that must not depend directly on the
 * default standard I/O backend.
 */

#ifndef LEXLEO_OSAL_STDIO_OPS_H
#define LEXLEO_OSAL_STDIO_OPS_H

#include "osal/stdio/osal_stdio_types.h"

#include "lexleo_policy/cstd/lexleo_cstd_types.h"

#ifdef __cplusplus
extern "C" {
#endif

struct osal_stdio_ops_t {

	/**
	 * @brief Return the standard input handle.
	 *
	 * @return Borrowed, non-NULL standard input handle.
	 *
	 * See contract:
	 * - @ref specifications_osal_stdio_get_stdin
	 */
	OSAL_STDIO *(*get_stdin)(void);

	/**
	 * @brief Return the standard output handle.
	 *
	 * @return Borrowed, non-NULL standard output handle.
	 *
	 * See contract:
	 * - @ref specifications_osal_stdio_get_stdout
	 */
	OSAL_STDIO *(*get_stdout)(void);

	/**
	 * @brief Return the standard error handle.
	 *
	 * @return Borrowed, non-NULL standard error handle.
	 *
	 * See contract:
	 * - @ref specifications_osal_stdio_get_stderr
	 */
	OSAL_STDIO *(*get_stderr)(void);

	/**
	 * @brief Read elements from standard input.
	 *
	 * @param[out] ptr Destination buffer; may be NULL for a zero-length request.
	 * @param[in] size Size of each element, in bytes.
	 * @param[in] nmemb Maximum number of elements to read.
	 * @param[in,out] stdio Standard input handle.
	 * @param[out] st Operation status; may be NULL.
	 *
	 * @return Number of complete elements read.
	 *
	 * See contract:
	 * - @ref specifications_osal_stdio_read
	 */
	size_t (*read)(
		void *ptr,
		size_t size,
		size_t nmemb,
		OSAL_STDIO *stdio,
		osal_stdio_status_t *st);

	/**
	 * @brief Attempt to read one byte without waiting for new input.
	 *
	 * @param[out] out Destination byte; valid on success.
	 * @param[in,out] stdio Prepared standard input handle.
	 *
	 * @return Operation status.
	 *
	 * See contract:
	 * - @ref specifications_osal_stdio_try_read_byte
	 */
	osal_stdio_status_t (*try_read_byte)(
		uint8_t *out,
		OSAL_STDIO *stdio);

	/**
	 * @brief Write elements to a standard output stream.
	 *
	 * @param[in] ptr Non-NULL source buffer.
	 * @param[in] size Size of each element, in bytes.
	 * @param[in] nmemb Number of elements to write.
	 * @param[in,out] stdio Standard output or standard error handle.
	 * @param[out] st Operation status; may be NULL.
	 *
	 * @return Number of complete elements written.
	 *
	 * See contract:
	 * - @ref specifications_osal_stdio_write
	 */
	size_t (*write)(
		const void *ptr,
		size_t size,
		size_t nmemb,
		OSAL_STDIO *stdio,
		osal_stdio_status_t *st);

	/**
	 * @brief Flush pending output from a standard output stream.
	 *
	 * @param[in,out] stdio Standard output or standard error handle.
	 *
	 * @return Operation status.
	 *
	 * See contract:
	 * - @ref specifications_osal_stdio_flush
	 */
	osal_stdio_status_t (*flush)(OSAL_STDIO *stdio);

	/**
	 * @brief Prepare standard input for non-blocking single-byte reads.
	 *
	 * @param[in,out] stdio Standard input handle.
	 *
	 * @return Operation status.
	 *
	 * See contract:
	 * - @ref specifications_osal_stdio_prepare_input
	 */
	osal_stdio_status_t (*prepare_input)(OSAL_STDIO *stdio);

	/**
	 * @brief Restore input settings and release preparation resources.
	 *
	 * @param[in,out] stdio Standard input handle.
	 *
	 * @return Operation status.
	 *
	 * See contract:
	 * - @ref specifications_osal_stdio_restore_input
	 */
	osal_stdio_status_t (*restore_input)(OSAL_STDIO *stdio);
};

const osal_stdio_ops_t *osal_stdio_default_ops(void);

#ifdef __cplusplus
}
#endif

#endif /* LEXLEO_OSAL_STDIO_OPS_H */
