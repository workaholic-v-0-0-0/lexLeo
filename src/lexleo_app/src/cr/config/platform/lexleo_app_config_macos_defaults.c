/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 Sylvain Labopin
 */

/**
 * @file lexleo_app_config_macos_defaults.c
 * @ingroup lexleo_app_internal_group
 * @brief macOS-specific defaults for the application configuration.
 *
 * @details
 * This translation unit implements the macOS-specific services used to resolve
 * default application configuration values.
 *
 * Currently supported defaults include:
 * - the application log file path;
 * - the virtual machine ROM image path.
 *
 * These defaults are used when the application configuration file is absent or
 * the corresponding configuration entries are missing or empty.
 */

#include "internal/cr/config/lexleo_app_config_platform_defaults.h"

#include "osal/env/osal_env.h"
#include "osal/str/osal_str.h"

#include "lexleo_policy/cstd/lexleo_cstd_types.h"
#include "lexleo_policy/lexleo_assert.h"

/**
 * @brief Resolve the default application log file path on macOS.
 *
 * @param[out] out Destination buffer for the resolved path.
 * @param[in] out_size Buffer capacity in bytes, including room for the
 * terminating null byte.
 *
 * @pre `out` points to a writable buffer of at least `out_size` bytes.
 * @pre `out_size > 0`.
 *
 * @retval true The complete, null-terminated path was stored in `out`.
 * @retval false `HOME` is unset or empty, formatting failed, or the path was
 * truncated.
 */
bool lexleo_app_platform_resolve_default_log_path(
    char *out,
    size_t out_size
) {
    LEXLEO_ASSERT(out && out_size > 0);

    const char *home = osal_getenv("HOME");
    if (!home || !*home) { return false; }

    int ret =
        osal_snprintf(
            out,
            out_size,
            "%s/Library/Logs/LexLeo/lexleo.log",
            home
        );

    return (ret >= 0 && (size_t)ret < out_size);
}

/**
 * @brief Resolve the default VM ROM image path on macOS.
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
bool lexleo_app_platform_resolve_default_vm_rom_image_path(
    char *out,
    size_t out_size
) {
    LEXLEO_ASSERT(out && out_size > 0);

    int ret =
        osal_snprintf(
            out,
            out_size,
            "/usr/local/share/lexleo/rom/rom_image.lexleo_rom_img"
        );

    return (ret >= 0 && (size_t)ret < out_size);
}
