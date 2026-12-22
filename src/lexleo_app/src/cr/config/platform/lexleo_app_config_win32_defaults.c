/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 Sylvain Labopin
 */

/**
 * @file lexleo_app_config_win32_defaults.c
 * @ingroup lexleo_app_internal_group
 * @brief Win32-specific defaults for the application configuration.
 *
 * @details
 * This translation unit implements the Win32-specific services used to resolve
 * default application configuration values.
 *
 * The supported defaults are
 * - the application log file path
 * - the virtual machine ROM image path
 *
 * These defaults are used when the application configuration file is absent or
 * the corresponding configuration entries are missing or empty.
 */

#include "internal/cr/config/lexleo_app_config_platform_defaults.h"

#include "internal/lexleo_app_internal_limits.h"

#include "osal/str/osal_str.h"

#include "lexleo_policy/cstd/lexleo_cstd_types.h"
#include "lexleo_policy/cstd/lexleo_cstd_wchar.h"
#include "lexleo_policy/lexleo_assert.h"
#include "lexleo_policy/win32/lexleo_win32_base.h"

/* Convert the Win32 directory to UTF-8 before appending the relative path. */
static bool lexleo_app_config_join_path(
    char *out,
    size_t out_size,
    const WCHAR *dir,
    const char *relative_path
) {
    char base[LEXLEO_APP_PATH_BUFFER_SIZE];

    int size =
        WideCharToMultiByte(
            CP_UTF8, WC_ERR_INVALID_CHARS, dir, -1,
            base, (int)sizeof(base), NULL, NULL
        );
    if (size <= 1) { return false; }

    /* The byte count includes the terminating null byte. */
    if (base[size - 2] == '\\' || base[size - 2] == '/') {
        base[size - 2] = '\0';
    }

    int ret = osal_snprintf(out, out_size, "%s\\%s", base, relative_path);

    return (ret >= 0 && (size_t)ret < out_size);
}

/**
 * @brief Resolve the default application log file path on Windows.
 *
 * @param[out] out Destination buffer for the resolved UTF-8 path.
 * @param[in] out_size Buffer capacity in bytes, including room for the
 * terminating null byte.
 *
 * @pre `out` points to a writable buffer of at least `out_size` bytes.
 * @pre `out_size > 0`.
 *
 * @retval true The complete, null-terminated path was stored in `out`.
 * @retval false `LOCALAPPDATA` is unset or empty, path construction failed, or
 * a buffer was too small.
 */
bool lexleo_app_platform_resolve_default_log_path(
    char *out,
    size_t out_size
) {
    LEXLEO_ASSERT(out && out_size > 0);

    WCHAR dir[LEXLEO_APP_PATH_BUFFER_SIZE];
    DWORD len =
        GetEnvironmentVariableW(
            L"LOCALAPPDATA",
            dir,
            LEXLEO_APP_PATH_BUFFER_SIZE
        );

    if (len == 0 || len >= LEXLEO_APP_PATH_BUFFER_SIZE) { return false; }

    return lexleo_app_config_join_path(
        out,
        out_size,
        dir,
        "LexLeo\\logs\\lexleo.log"
    );
}

/**
 * @brief Resolve the default VM ROM image path on Windows.
 *
 * @details
 * The executable is installed under `bin` and the ROM image under `share`. Both
 * paths are relative to the installation directory.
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
bool lexleo_app_platform_resolve_default_vm_rom_image_path(
    char *out,
    size_t out_size
) {
    LEXLEO_ASSERT(out && out_size > 0);

    WCHAR dir[LEXLEO_APP_PATH_BUFFER_SIZE];
    DWORD len = GetModuleFileNameW(NULL, dir, LEXLEO_APP_PATH_BUFFER_SIZE);

    if (len == 0 || len >= LEXLEO_APP_PATH_BUFFER_SIZE) { return false; }

    /* Remove the executable name and its parent directory (`bin`). */
    for (int i = 0; i < 2; ++i) {
        WCHAR *sep = wcsrchr(dir, L'\\');
        if (!sep || sep == dir) { return false; }
        *sep = L'\0';
    }

    return lexleo_app_config_join_path(
        out,
        out_size,
        dir,
        "share\\lexleo\\rom\\rom_image.lexleo_rom_img"
    );
}
