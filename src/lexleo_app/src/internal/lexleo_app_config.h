/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 Sylvain Labopin
 */

/**
 * @file lexleo_app_config.h
 * @ingroup lexleo_app_internal_group
 * @brief Application configuration resolution services.
 *
 * @details
 * Defines the internal representation of application configuration information
 * and declares the associated resolution service.
 *
 * Currently supported configuration entries include
 * - `log_path` in the `[logger]` section
 * - `rom_image_path` in the `[vm]` section
 *
 * Missing or empty entries are resolved using platform-specific default
 * values.
 *
 * If the application configuration file does not exist, all supported entries
 * are resolved using their default values.
 */

#ifndef LEXLEO_APP_CONFIG_H
#define LEXLEO_APP_CONFIG_H

#include "internal/lexleo_app_internal_limits.h"

#include "osal/mem/osal_mem_types.h"
#include "osal/file/osal_file_types.h"

#include "lexleo_policy/cstd/lexleo_cstd_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Application configuration-file information.
 */
typedef struct lexleo_app_cfg_file_info_t {

	/** Effective application log-file path. */
	char log_path[LEXLEO_APP_PATH_BUFFER_SIZE];

	/** Effective virtual machine ROM image path. */
	char vm_rom_image_path[LEXLEO_APP_PATH_BUFFER_SIZE];

} lexleo_app_cfg_file_info_t;

/**
 * @brief Resolve application configuration-file information.
 *
 * @param[out] cfg_file_info Receives the resolved configuration.
 * @param[in] cfg_file_path Application configuration file path.
 * @param[in] mem_ops Borrowed memory operations.
 * @param[in] file_ops Borrowed file operations.
 *
 * @return `true` on success, `false` otherwise.
 *
 * @details
 * Reads the application configuration file when present and resolves missing
 * or empty entries using platform-specific default values.
 *
 * The absence of the configuration file is not an error.
 *
 * On success, both paths are non-empty, null-terminated strings.
 * On failure, the output structure remains unchanged.
 *
 * A failure to close the configuration file triggers `lexleo_panic()`.
 *
 * See @ref specifications_lexleo_app_resolve_cfg_file_info.
 */
bool lexleo_app_resolve_cfg_file_info(
	lexleo_app_cfg_file_info_t *cfg_file_info,
	const char *cfg_file_path,
	const osal_mem_ops_t *mem_ops,
	const osal_file_ops_t *file_ops);

#ifdef __cplusplus
}
#endif

#endif /* LEXLEO_APP_CONFIG_H */
