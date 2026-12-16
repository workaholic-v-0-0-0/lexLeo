/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 Sylvain Labopin
 */

/**
 * @file lexleo_app_log_path.c
 * @ingroup lexleo_app_internal_group
 * @brief Platform-independent log-file path resolution for `lexleo_app`.
 *
 * @details
 * This translation unit implements the common application log-file path
 * resolution logic.
 *
 * It provides:
 * - extraction of `log_path` from the `[logger]` section of the application
 *   configuration file;
 * - fallback to the platform-default log-file path when needed;
 * - delegation to platform-specific services for configuration-path
 *   discovery, default log-file path resolution, and parent-directory
 *   creation.
 */

#include "internal/lexleo_app_log_path.h"

#include "lexleo_app/common/lexleo_app_limits.h"

#include "osal/file/osal_file_ops.h"
#include "osal/str/osal_str_ops.h"
#include "osal/str/osal_str.h"
#include "osal/mem/osal_mem_ops.h"
#include "osal/mem/osal_mem.h"

#include "lexleo_policy/lexleo_panic.h"

static bool lexleo_app_trim_in_place(char* s)
{
	char *begin;
	char *end;

	if (!s)
		return false;

	begin = s;
	while (*begin && osal_isspace((unsigned char)*begin)) begin++;

	if (begin != s) {
		osal_memmove(
			s,
			begin,
			osal_strlen(begin) + 1);
	}

	if (*s == '\0')
		return true;

	end = s + osal_strlen(s) - 1;
	while (osal_isspace((unsigned char)*end)) {
		*end = '\0';
		end--;
	}

	return true;
}

static bool lexleo_app_copy_string(
	char *out,
	size_t out_size,
	const char *src
) {
	int ret;

	if (!out || out_size == 0 || !src)
		return false;

	ret = osal_snprintf(out, out_size, "%s", src);
	if (ret < 0 || (size_t)ret >= out_size)
		return false;

	return true;
}

static void lexleo_app_close_config_file(
	OSAL_FILE *cfg_file,
	const osal_file_ops_t *file_ops
) {
	if (file_ops->close(cfg_file) != OSAL_FILE_STATUS_OK) {
		lexleo_panic("Failed to close application config file.");
	}
}

static bool lexleo_app_try_read_log_path_from_config(
	char* out,
	size_t out_size,
	const char *config_path,
	const osal_mem_ops_t *mem_ops,
	const osal_file_ops_t *file_ops
) {
	if (!out || out_size == 0 || !config_path)
		return false;

	OSAL_FILE *cfg_file = NULL;
	osal_file_status_t st =
		file_ops->open(
			&cfg_file,
			config_path,
			"rb",
			mem_ops
		);

	if (st != OSAL_FILE_STATUS_OK)
		return false;

	char line[LEXLEO_APP_MAX_LINE_SIZE + 2] = { 0 };
	bool in_logger_section = false;
	while (file_ops->gets(line, sizeof(line), cfg_file, &st)) {
		if (
			   st != OSAL_FILE_STATUS_OK
			|| osal_strlen(line) > LEXLEO_APP_MAX_LINE_SIZE)
		{
			lexleo_app_close_config_file(cfg_file, file_ops);
			return false;
		}

		if (!lexleo_app_trim_in_place(line))
			continue;

		if (line[0] == '\0' || line[0] == ';' || line[0] == '#')
			continue;

		if (line[0] == '[') {
			in_logger_section = (osal_strcmp(line, "[logger]") == 0);
			continue;
		}

		if (!in_logger_section)
			continue;

		char* eq = osal_strchr(line, '=');
		if (!eq)
			continue;

		*eq = '\0';
		char* key = line;
		char* val = eq + 1;

		if (!lexleo_app_trim_in_place(key) || !lexleo_app_trim_in_place(val)) {
			lexleo_app_close_config_file(cfg_file, file_ops);
			return false;
		}

		if (osal_strcmp(key, "log_path") != 0)
			continue;

		if (val[0] == '"' || val[0] == '\'') {
			size_t len = osal_strlen(val);
			if (len >= 2 && val[len - 1] == val[0]) {
				val[len - 1] = '\0';
				val++;
			}
		}

		if (val[0] == '\0') {
			lexleo_app_close_config_file(cfg_file, file_ops);
			return false;
		}

		lexleo_app_close_config_file(cfg_file, file_ops);
		return lexleo_app_copy_string(out, out_size, val);
	}

	lexleo_app_close_config_file(cfg_file, file_ops);
	return false;
}

/**
 * @brief Resolve the effective application log-file path.
 *
 * @param[out] out Destination buffer for the resolved path.
 * @param[in] out_size Capacity of the destination buffer in bytes.
 * @param[in] mem_ops Borrowed memory operations.
 * @param[in] file_ops Borrowed file operations.
 *
 * @return `true` on success, `false` otherwise.
 *
 * See contract:
 * - @ref specifications_lexleo_app_resolve_log_path
 */
bool lexleo_app_resolve_log_path(
	char *out,
	size_t out_size,
	const osal_mem_ops_t *mem_ops,
	const osal_file_ops_t *file_ops
) {
	if (!out || out_size == 0)
		return false;

	out[0] = '\0';
	const char *config_path = lexleo_app_platform_default_config_path();

	if (!lexleo_app_try_read_log_path_from_config(out, out_size, config_path, mem_ops, file_ops)) {
		if (!lexleo_app_platform_resolve_default_log_path(out, out_size))
			return false;
	}

	return lexleo_app_platform_ensure_log_parent_dir_exists(out, file_ops);
}
