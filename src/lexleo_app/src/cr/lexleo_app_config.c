/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 Sylvain Labopin
 */

/**
 * @file lexleo_app_config.c
 * @ingroup lexleo_app_internal_group
 * @brief Platform-independent application configuration resolution.
 *
 * @details
 * Implements the parsing of the optional application configuration file and
 * the resolution of effective application settings.
 *
 * Currently supported configuration entries are:
 * - `log_path` in the `[logger]` section;
 * - `rom_image_path` in the `[vm]` section.
 *
 * Missing or empty entries are resolved using platform-specific default path
 * resolution services.
 */

#include "internal/lexleo_app_config.h"

#include "lexleo_app/common/lexleo_app_limits.h"

#include "internal/lexleo_app_config_platform_defaults.h"

#include "osal/file/osal_file.h"
#include "osal/file/osal_file_ops.h"
#include "osal/mem/osal_mem.h"
#include "osal/str/osal_str.h"

#include "lexleo_policy/cstd/lexleo_cstd_types.h"
#include "lexleo_policy/lexleo_assert.h"
#include "lexleo_policy/lexleo_panic.h"

typedef enum {
	LEXLEO_APP_CONFIG_SECTION_UNKNOWN,
	LEXLEO_APP_CONFIG_SECTION_LOGGER,
	LEXLEO_APP_CONFIG_SECTION_VM
} lexleo_app_config_section_t;

static void lexleo_app_config_trim_in_place(char *s)
{
	LEXLEO_ASSERT(s);
	char *begin = s;
	while (osal_isspace((unsigned char)*begin)) { begin++; }
	if (*begin == '\0') { *s = '\0'; return; }
	if (begin != s) { osal_memmove(s, begin, osal_strlen(begin) + 1); }
	char *end = s + osal_strlen(s) - 1;
	while (osal_isspace((unsigned char)*end)) { end--; }
	*++end = '\0';
}

static char *lexleo_app_config_split_key_value_in_place(char *line)
{
    LEXLEO_ASSERT(line);
    char *eq = osal_strchr(line, '=');
    if (!eq) { return NULL; }
    *eq = '\0';
    char *val = eq + 1;
    lexleo_app_config_trim_in_place(line);
    lexleo_app_config_trim_in_place(val);
    return val;
}

static bool lexleo_app_read_cfg_file_info(
	lexleo_app_cfg_file_info_t *cfg_file_info,
	const char *cfg_file_path,
	const osal_mem_ops_t *mem_ops,
	const osal_file_ops_t *file_ops
) {
	LEXLEO_ASSERT(
		   cfg_file_info
		&& cfg_file_path
		&& mem_ops
		&& file_ops
		&& file_ops->open
		&& file_ops->gets
		&& file_ops->close
	);

	lexleo_app_config_section_t section = LEXLEO_APP_CONFIG_SECTION_UNKNOWN;
	bool ret = true;

	OSAL_FILE *cfg_file = NULL;
	osal_file_status_t osal_file_st =
		file_ops->open(&cfg_file, cfg_file_path, "rb", mem_ops);
	if (osal_file_st == OSAL_FILE_STATUS_NOENT) {
		return true;
	}
	if (osal_file_st != OSAL_FILE_STATUS_OK) {
		return false;
	}

	char line[LEXLEO_APP_MAX_LINE_SIZE + 2] = { 0 };
	while (file_ops->gets(line, sizeof(line), cfg_file, &osal_file_st)) {

		if (osal_strlen(line) > LEXLEO_APP_MAX_LINE_SIZE)
		{
			ret = false;
			break;
		}
		lexleo_app_config_trim_in_place(line);

		if (line[0] == '\0' || line[0] == '#' || line[0] == ';') {
			continue;
		}

		if (line[0] == '[') {
			char *end = osal_strchr(line, ']');

			if (!end || end == line + 1 || end[1] != '\0') {
				ret = false;
				break;
			}
			if (osal_strcmp(line, "[logger]") == 0) {
				section = LEXLEO_APP_CONFIG_SECTION_LOGGER;
			} else if (osal_strcmp(line, "[vm]") == 0) {
				section = LEXLEO_APP_CONFIG_SECTION_VM;
			} else { /* Ignore unsupported sections. */
				section = LEXLEO_APP_CONFIG_SECTION_UNKNOWN;
			}
			continue;
		}

		char *val = lexleo_app_config_split_key_value_in_place(line);
		if (!val || line[0] == '\0') {
			ret = false;
			break;
		}

		char *dest;
		size_t capacity;
		switch (section) {
			case LEXLEO_APP_CONFIG_SECTION_LOGGER: {
				if (osal_strcmp(line, "log_path") != 0) { continue; }
				dest = cfg_file_info->log_path;
				capacity = sizeof(cfg_file_info->log_path);
				break;
			}
			case LEXLEO_APP_CONFIG_SECTION_VM: {
				if (osal_strcmp(line, "rom_image_path") != 0) { continue; }
				dest = cfg_file_info->vm_rom_image_path;
				capacity = sizeof(cfg_file_info->vm_rom_image_path);
				break;
			}
			default: {
				LEXLEO_ASSERT(section == LEXLEO_APP_CONFIG_SECTION_UNKNOWN);
				continue;
			}
		}
		size_t size = osal_strlen(val) + 1;
		if (size > capacity) {
			ret = false;
			break;
		}
		osal_memcpy(dest, val, size);
	}

	if (file_ops->close(cfg_file) != OSAL_FILE_STATUS_OK) {
		lexleo_panic("Failed to close the application configuration file.");
	}

	return ret && osal_file_st == OSAL_FILE_STATUS_OK;
}

static bool lexleo_app_complete_cfg_file_info_with_defaults(
	lexleo_app_cfg_file_info_t *cfg_file_info
) {
	LEXLEO_ASSERT(cfg_file_info);

	if (cfg_file_info->log_path[0] == '\0') {
		if (
			!lexleo_app_platform_resolve_default_log_path(
				cfg_file_info->log_path,
				sizeof(cfg_file_info->log_path))
		) {
			return false;
		}
	}

	if (cfg_file_info->vm_rom_image_path[0] == '\0') {
		if (
			!lexleo_app_platform_resolve_default_vm_rom_image_path(
				cfg_file_info->vm_rom_image_path,
				sizeof(cfg_file_info->vm_rom_image_path))
		) {
			return false;
		}
	}

	return true;
}

bool lexleo_app_resolve_cfg_file_info(
	lexleo_app_cfg_file_info_t *cfg_file_info,
	const char *cfg_file_path,
	const osal_mem_ops_t *mem_ops,
	const osal_file_ops_t *file_ops
) {
	LEXLEO_ASSERT(cfg_file_info);

	lexleo_app_cfg_file_info_t tmp = { 0 };

	if (
		!lexleo_app_read_cfg_file_info(
			&tmp,
			cfg_file_path,
			mem_ops,
			file_ops)
	) {
		return false;
	}

	if (!lexleo_app_complete_cfg_file_info_with_defaults(&tmp)) {
		return false;
	}

	*cfg_file_info = tmp;
	return true;
}
