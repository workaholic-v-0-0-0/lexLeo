/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 Sylvain Labopin
 */

/**
 * @file lexleo_app_cr_win32.c
 * @ingroup lexleo_app_internal_group
 * @brief Win32 services for the application composition root.
 *
 * @details
 * Resolves the configuration file path relative to the installed executable
 * and prepares parent directories for files that the application needs to
 * create. Paths passed to the OSAL use UTF-8.
 */

#include "internal/cr/lexleo_app_cr_platform.h"

#include "internal/lexleo_app_internal_limits.h"

#include "osal/file/osal_file_ops.h"
#include "osal/str/osal_str.h"

#include "lexleo_policy/cstd/lexleo_cstd_types.h"
#include "lexleo_policy/lexleo_assert.h"
#include "lexleo_policy/win32/lexleo_win32_base.h"

#define LEXLEO_APP_CONFIG_RELATIVE_PATH "config\\lexleo.ini"

static bool lexleo_app_win32_has_drive_prefix(const char *path)
{
	char c = path[0];
	bool letter = (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');

	return letter && path[1] == ':';
}

/*
 * Normalize ordinary separators in place and skip the drive or UNC share.
 * Return NULL for incomplete UNC paths and unsupported device namespaces.
 */
static char *lexleo_app_win32_first_component(char *path)
{
	const bool extended = path[0] == '\\' && path[1] == '\\'
		&& path[2] == '?' && path[3] == '\\';

	for (char *p = path; *p; ++p) {
		if (*p != '/') { continue; }
		if (extended) { return NULL; }
		*p = '\\';
	}

	if (lexleo_app_win32_has_drive_prefix(path)) {
		return path[2] == '\\' ? path + 3 : path + 2;
	}

	if (path[0] != '\\') { return path; }
	if (path[1] != '\\') { return path + 1; }

	char *p = path + 2;
	if (p[0] == '.' && p[1] == '\\') { return NULL; }

	if (p[0] == '?' && p[1] == '\\') {
		if (!extended) { return NULL; }
		p += 2;

		if (lexleo_app_win32_has_drive_prefix(p) && p[2] == '\\') {
			return p + 3;
		}

		/* An extended UNC path begins with the UNC marker. */
		if ((p[0] != 'U' && p[0] != 'u')
			|| (p[1] != 'N' && p[1] != 'n')
			|| (p[2] != 'C' && p[2] != 'c')
			|| p[3] != '\\') {
			return NULL;
		}
		p += 4;
	}

	/* Both the server name and the share name belong to the UNC root. */
	for (int i = 0; i < 2; ++i) {
		char *sep = osal_strchr(p, '\\');
		if (!sep || sep == p) { return NULL; }
		p = sep + 1;
	}

	return p;
}

/**
 * @brief Resolve the default application configuration file path on Windows.
 *
 * @details
 * The executable's parent directory is assumed to be the installation's
 * `bin` directory. Its sibling `config` contains `lexleo.ini`. Resolution
 * is independent of the current working directory.
 *
 * @param[out] out Destination buffer for the resolved UTF-8 path.
 * @param[in] out_size Buffer capacity in bytes, including room for the
 * terminating null byte.
 *
 * @pre `out` points to a writable buffer of at least `out_size` bytes.
 * @pre `out_size > 0`.
 *
 * @retval true The complete, null-terminated path was stored in `out`.
 * @retval false The installation directory could not be determined, conversion
 * or formatting failed, or a buffer was too small.
 */
bool lexleo_app_platform_resolve_default_config_path(
	char *out,
	size_t out_size
) {
	LEXLEO_ASSERT(out && out_size > 0);

	WCHAR module[LEXLEO_APP_PATH_BUFFER_SIZE];
	DWORD len = GetModuleFileNameW(NULL, module, LEXLEO_APP_PATH_BUFFER_SIZE);
	if (len == 0 || len >= LEXLEO_APP_PATH_BUFFER_SIZE) { return false; }

	char path[LEXLEO_APP_PATH_BUFFER_SIZE];
	int size =
		WideCharToMultiByte(
			CP_UTF8, WC_ERR_INVALID_CHARS, module, -1,
			path, (int)sizeof(path), NULL, NULL
		);
	if (size <= 1) { return false; }

	char *first = lexleo_app_win32_first_component(path);
	if (!first || first == path || first[-1] != '\\') { return false; }

	/* Remove the executable name and its parent directory (bin). */
	char *sep = osal_strrchr(first, '\\');
	if (!sep || !sep[1]) { return false; }
	*sep = '\0';

	sep = osal_strrchr(path, '\\');
	if (!sep || !sep[1]) { return false; }
	*sep = '\0';

	int ret =
		osal_snprintf(
			out,
			out_size,
			"%s\\%s",
			path,
			LEXLEO_APP_CONFIG_RELATIVE_PATH
		);

	return (ret >= 0 && (size_t)ret < out_size);
}

/**
 * @brief Create missing parent directories for a file on Windows.
 *
 * @details
 * Processes directory prefixes from left to right without creating or opening
 * the file itself. Drive roots and UNC share roots are never passed to mkdir.
 * A bare filename or a file directly under a root needs no directory creation.
 * Ordinary paths accept either separator. Extended drive and UNC paths
 * require backslashes. Other device namespaces are unsupported.
 *
 * @param[in] file_path Absolute or relative UTF-8 path to the file.
 * @param[in] file_ops Borrowed file operations table.
 *
 * @pre @p file_ops provides a valid mkdir operation.
 *
 * @retval true No directory creation was needed, or each mkdir call returned
 * OSAL_FILE_STATUS_OK or OSAL_FILE_STATUS_EXISTS.
 * @retval false The path is null, empty, too long, lacks a filename, uses an
 * unsupported root, or path formatting or directory creation failed.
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

	char *part = lexleo_app_win32_first_component(dir);
	if (!part || !*part || dir[len - 1] == '\\') { return false; }

	char *sep;
	while ((sep = osal_strchr(part, '\\')) != NULL) {
		*sep = '\0';

		if (
			   *part
			&& osal_strcmp(part, ".") != 0
			&& osal_strcmp(part, "..") != 0
		) {
			osal_file_status_t st = file_ops->mkdir(dir);
			if (st != OSAL_FILE_STATUS_OK && st != OSAL_FILE_STATUS_EXISTS) {
				return false;
			}
		}

		*sep = '\\';
		part = sep + 1;
	}

	return true;
}
