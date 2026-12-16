/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 Sylvain Labopin
 */

/**
 * @file osal_env_tests_posix_env.h
 * @ingroup osal_env_tests_group
 * @brief POSIX environment manipulation services for `osal_env` tests.
 *
 * @details
 * This header declares test-only services for setting and removing
 * process environment variables.
 */

#ifndef LEXLEO_OSAL_ENV_TESTS_POSIX_ENV_H
#define LEXLEO_OSAL_ENV_TESTS_POSIX_ENV_H

int osal_env_tests_posix_setenv(const char *name, const char *value, int overwrite);

int osal_env_tests_posix_unsetenv(const char *name);

#endif /* LEXLEO_OSAL_ENV_TESTS_POSIX_ENV_H */
