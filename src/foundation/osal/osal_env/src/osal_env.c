/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 Sylvain Labopin
 */

/**
 * @file osal_env.c
 * @ingroup osal_env_internal_group
 * @brief Default implementation of the `osal_env` module.
 *
 * @details
 * This file implements process environment variable lookup through
 * the standard C library.
 */

#include "osal/env/osal_env.h"

#include "lexleo_policy/cstd/lexleo_cstd_lib.h"

const char *osal_getenv(const char* name)
{
	return getenv(name);
}
