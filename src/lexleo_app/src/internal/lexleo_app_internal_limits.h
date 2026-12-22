/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 Sylvain Labopin
 */

/**
 * @file lexleo_app_internal_limits.h
 * @ingroup lexleo_app_internal_group
 * @brief Internal limits for the LexLeo application.
 *
 * @details
 * Defines implementation-specific limits shared by the internal components
 * of `lexleo_app`.
 */

#ifndef LEXLEO_APP_INTERNAL_LIMITS_H
#define LEXLEO_APP_INTERNAL_LIMITS_H

/**
 * @ingroup lexleo_app_internal_group
 * @brief Capacity of internal path buffers.
 *
 * The capacity includes room for the terminating null character.
 * For a `char` buffer, at most `LEXLEO_APP_PATH_BUFFER_SIZE - 1` bytes
 * may be used to store the path itself.
 */
#define LEXLEO_APP_PATH_BUFFER_SIZE 1024

#endif /* LEXLEO_APP_INTERNAL_LIMITS_H */
