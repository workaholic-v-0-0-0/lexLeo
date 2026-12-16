/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 Sylvain Labopin
 */

/**
 * @file lexleo_cli.c
 * @ingroup lexleo_cli_internal_group
 * @brief Implementation of the LexLeo command-line interface.
 *
 * @details
 * Initializes the application using its default configuration, runs it,
 * releases its resources, and translates the execution status into a
 * process exit code.
 */

#include "lexleo_cli.h"

#include "lexleo_app/cr_opaque/lexleo_app_cr_opaque_api.h"
#include "lexleo_app/borrowers/lexleo_app_borrowers_api.h"

#include "lexleo_policy/cstd/lexleo_cstd_lib.h"

int lexleo_cli_main(void)
{
	lexleo_app_t *app;

	lexleo_app_cfg_t app_cfg = lexleo_app_default_cfg();

	if (!lexleo_app_create_init(&app, &app_cfg)) {
		return EXIT_FAILURE;
	}

	if (lexleo_app_run(app) != LEXLEO_APP_STATUS_OK) {
		lexleo_app_destroy(&app);
		return EXIT_FAILURE;
	}

	lexleo_app_destroy(&app);

	return EXIT_SUCCESS;
}
