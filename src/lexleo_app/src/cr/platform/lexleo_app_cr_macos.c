/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 Sylvain Labopin
 */

/**
 * @file lexleo_app_cr_macos.c
 * @ingroup lexleo_app_internal_group
 * @brief macOS services for the application composition root.
 *
 * @details
 * Provides the default system-wide configuration file path and prepares
 * parent directories for files that the application needs to create.
 */

#include "internal/cr/lexleo_app_cr_platform.h"

#include "internal/lexleo_app_internal_limits.h"

#include "osal/file/osal_file_ops.h"
#include "osal/str/osal_str.h"

#include "lexleo_policy/cstd/lexleo_cstd_types.h"
#include "lexleo_policy/lexleo_assert.h"

#define LEXLEO_APP_DEFAULT_CONFIG_PATH "/usr/local/etc/lexleo/lexleo.conf"

/**
 * @brief Resolve the default application configuration file path on macOS.
 *
 * @param[out] out Destination buffer for the resolved path.
 * @param[in] out_size Buffer capacity in bytes, including room for the
 * terminating null byte.
 *
 * @pre `out` points to a writable buffer of at least `out_size` bytes.
 * @pre `out_size > 0`.
 *
 * @retval true The complete, null-terminated path was stored in `out`.
 * @retval false Formatting failed or the path was truncated.
 */
bool lexleo_app_platform_resolve_default_config_path(
	char *out,
	size_t out_size
) {
	LEXLEO_ASSERT(out && out_size > 0);

	int ret =
		osal_snprintf(
			out,
			out_size,
			"%s",
			LEXLEO_APP_DEFAULT_CONFIG_PATH
		);

	return (ret >= 0 && (size_t)ret < out_size);
}

/**
 * @brief Create missing parent directories for a file on macOS.
 *
 * @details
 * Processes directory prefixes from left to right without creating or opening
 * the file itself. A bare filename or a file directly under the root directory
 * requires no directory creation.
 *
 * @param[in] file_path Absolute or relative path to the file.
 * @param[in] file_ops Borrowed file operations table.
 *
 * @pre @p file_ops provides a valid mkdir operation.
 *
 * @retval true No directory creation was needed, or each mkdir call returned
 * OSAL_FILE_STATUS_OK or OSAL_FILE_STATUS_EXISTS.
 * @retval false The path is null, empty, too long, or ends with a slash, or
 * path formatting or directory creation failed.
 *
 * @note OSAL_FILE_STATUS_EXISTS alone does not establish that the existing
 * entry is a directory. Directories created before a failure are left in
 * place.
 */
bool lexleo_app_platform_ensure_parent_dir_exists(
	const char *file_path,
	const osal_file_ops_t *file_ops
) {
	LEXLEO_ASSERT(file_ops && file_ops->mkdir);

	if (!file_path) { return false; }

	char dir[LEXLEO_APP_PATH_BUFFER_SIZE];
	int len = osal_snprintf(dir, sizeof(dir), "%s", file_path);
	if (len <= 0 || (size_t)len >= sizeof(dir)) { return false; }
	if (dir[len - 1] == '/') { return false; }

	for (char *p = dir + 1; *p; ++p) {
		if (*p != '/' || p[-1] == '/') { continue; }

		*p = '\0';
		osal_file_status_t st = file_ops->mkdir(dir);
		*p = '/';

		if (st != OSAL_FILE_STATUS_OK && st != OSAL_FILE_STATUS_EXISTS) {
			return false;
		}
	}

	return true;
}
