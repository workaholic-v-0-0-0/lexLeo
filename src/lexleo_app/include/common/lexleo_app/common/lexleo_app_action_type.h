/* SPDX-License-Identifier: GPL-3.0-or-later
* Copyright (C) 2026 Sylvain Labopin
 */

/**
 * @file lexleo_app_action_type.h
 * @ingroup lexleo_app_common_api
 * @brief Application actions for `lexleo_app`.
 */

#ifndef LEXLEO_APP_ACTION_TYPE_H
#define LEXLEO_APP_ACTION_TYPE_H

/**
 * @ingroup lexleo_app_api
 * @brief Action requested through `lexleo_app_cfg_t::action`.
 *
 * @note The Composition Root currently accepts only
 * `LEXLEO_APP_ACTION_CONTROL_VM`.
 */
typedef enum lexleo_app_action_t {

	/** No action has been selected. */
	LEXLEO_APP_ACTION_UNDEFINED = 0,

	/** Run the LexLeo virtual machine. */
	LEXLEO_APP_ACTION_CONTROL_VM,

	/** Compile LexLeo source files. */
	LEXLEO_APP_ACTION_COMPILE,

	/** Assemble LexLeo assembly files into object files. */
	LEXLEO_APP_ACTION_ASSEMBLE,

	/** Link object files into a LexLeo executable. */
	LEXLEO_APP_ACTION_LINK,

	/** Run a LexLeo executable on the virtual machine. */
	LEXLEO_APP_ACTION_EXECUTE,

	/** Interpret source files or input from the configured stream. */
	LEXLEO_APP_ACTION_INTERPRET,

	/** Display command-line help. */
	LEXLEO_APP_ACTION_HELP,

	/** Report a command-line usage error. */
	LEXLEO_APP_ACTION_USAGE_ERROR,

	/** Display the application version. */
	LEXLEO_APP_ACTION_VERSION

} lexleo_app_action_t;

#endif /* LEXLEO_APP_ACTION_TYPE_H */
