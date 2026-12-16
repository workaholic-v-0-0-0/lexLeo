/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 Sylvain Labopin
 */

/**
 * @file osal_env_tests_posix_env.c
 * @ingroup osal_env_tests_group
 * @brief POSIX implementation of environment manipulation test services.
 *
 * @details
 * This file provides the environment manipulation primitives required
 * to prepare and clean up test fixtures.
 */

#ifndef _POSIX_C_SOURCE
#define _POSIX_C_SOURCE 200809L
#endif

#include "osal/env/tests/osal_env_tests_posix_env.h"

#include "lexleo_policy/cstd/lexleo_cstd_lib.h"

int osal_env_tests_posix_setenv(const char *name, const char *value, int overwrite)
{
	return setenv(name, value, overwrite);
}

int osal_env_tests_posix_unsetenv(const char *name)
{
	return unsetenv(name);
}
