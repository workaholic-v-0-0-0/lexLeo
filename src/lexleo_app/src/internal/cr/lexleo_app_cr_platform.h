/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 Sylvain Labopin
 */

/**
 * @file lexleo_app_cr_platform.h
 * @ingroup lexleo_app_internal_group
 * @brief Platform-specific services for the application composition root.
 *
 * @details
 * Declares the platform-specific services required by the application
 * composition root during initialization.
 *
 * The build system selects the appropriate implementation for the target
 * platform.
 */

#ifndef LEXLEO_APP_CR_PLATFORM_H
#define LEXLEO_APP_CR_PLATFORM_H

#include "osal/file/osal_file_types.h"

#include "lexleo_policy/cstd/lexleo_cstd_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Resolve the default application configuration file path.
 *
 * @param[out] out Destination buffer for the resolved path.
 * @param[in] out_size Buffer capacity in bytes, including room for the
 * terminating null byte.
 *
 * @pre `out` points to a writable buffer of at least `out_size` bytes.
 * @pre `out_size > 0`.
 *
 * @retval true The complete, null-terminated path was stored in `out`.
 * @retval false Path resolution failed or the buffer was too small.
 *
 * @see
 * - @ref specifications_lexleo_app_platform_resolve_default_config_path
 */
bool lexleo_app_platform_resolve_default_config_path(
	char *out,
	size_t out_size);

/**
 * @brief Create missing parent directories for a file.
 *
 * @details
 * Processes directory prefixes from left to right without creating or opening
 * the file itself.
 *
 * @param[in] file_path Path to the file.
 * @param[in] file_ops Borrowed file operations table.
 *
 * @pre `file_ops` provides a valid `mkdir` operation.
 *
 * @retval true No directory creation was needed, or each `mkdir` call returned
 * `OSAL_FILE_STATUS_OK` or `OSAL_FILE_STATUS_EXISTS`.
 * @retval false The path is invalid or unsupported, a buffer was too small, or
 * directory preparation failed.
 *
 * @note `OSAL_FILE_STATUS_EXISTS` alone does not establish that the existing
 * entry is a directory.
 * @note Directories created before a failure are left in place.
 *
 * @see
 * - @ref specifications_lexleo_app_platform_ensure_parent_dir_exists
 */
bool lexleo_app_platform_ensure_parent_dir_exists(
	const char *file_path,
	const osal_file_ops_t *file_ops);

#ifdef __cplusplus
}
#endif

#endif /* LEXLEO_APP_CR_PLATFORM_H */
