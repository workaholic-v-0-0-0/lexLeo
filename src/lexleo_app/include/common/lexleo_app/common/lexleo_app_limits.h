/* SPDX-License-Identifier: GPL-3.0-or-later
* Copyright (C) 2026 Sylvain Labopin
 */

/**
 * @file lexleo_app_limits.h
 * @ingroup lexleo_app_common_api
 * @brief Configuration limits for `lexleo_app`.
 */

#ifndef LEXLEO_APP_LIMITS_H
#define LEXLEO_APP_LIMITS_H

/**
 * @ingroup lexleo_app_api
 * @brief Maximum length of a configuration file line in bytes.
 *
 * The limit applies before trimming and includes any line ending.
 * It excludes the terminating null byte added by the reader.
 */
#define LEXLEO_APP_MAX_LINE_SIZE 4096

/**
 * @ingroup lexleo_app_api
 * @brief Capacity of `lexleo_app_cfg_t::input_paths` in pointers.
 *
 * One slot is reserved for the terminating `NULL` pointer, leaving room for at
 * most `LEXLEO_APP_MAX_INPUT_PATHS - 1` input file paths.
 */
#define LEXLEO_APP_MAX_INPUT_PATHS 4096

/**
 * @ingroup lexleo_app_api
 * @brief Capacity of `lexleo_app_cfg_t::input_dynamic_libraries` in pointers.
 *
 * One slot is reserved for the terminating `NULL` pointer, leaving room
 * for at most `LEXLEO_APP_MAX_INPUT_DYN_LIB - 1` dynamic library paths.
 */
#define LEXLEO_APP_MAX_INPUT_DYN_LIB 4096

#endif /* LEXLEO_APP_LIMITS_H */
