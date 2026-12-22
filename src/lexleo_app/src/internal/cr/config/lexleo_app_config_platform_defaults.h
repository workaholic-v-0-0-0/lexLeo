/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 Sylvain Labopin
 */

/**
 * @file lexleo_app_config_platform_defaults.h
 * @ingroup lexleo_app_internal_group
 * @brief Platform-specific defaults for the application configuration.
 *
 * @details
 * Declares the platform-specific services used by the configuration resolver
 * to obtain default values when the application configuration file is absent
 * or individual configuration entries are missing or empty.
 */

#ifndef LEXLEO_APP_CONFIG_PLATFORM_DEFAULTS_H
#define LEXLEO_APP_CONFIG_PLATFORM_DEFAULTS_H

#include "lexleo_policy/cstd/lexleo_cstd_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Resolve the default application log file path.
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
 * - @ref specifications_lexleo_app_platform_resolve_default_log_path
 */
bool lexleo_app_platform_resolve_default_log_path(
	char *out,
	size_t out_size);

/**
 * @brief Resolve the default VM ROM image path.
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
 * - @ref specifications_lexleo_app_platform_resolve_default_vm_rom_image_path
 */
bool lexleo_app_platform_resolve_default_vm_rom_image_path(
	char *out,
	size_t out_size);

#ifdef __cplusplus
}
#endif

#endif /* LEXLEO_APP_CONFIG_PLATFORM_DEFAULTS_H */
