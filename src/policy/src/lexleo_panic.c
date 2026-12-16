/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 Sylvain Labopin
 */

#include "lexleo_policy/lexleo_panic.h"
#include "lexleo_policy/cstd/lexleo_cstd_lib.h"

#include "osal/stdio/osal_stdio_ops.h"
#include "osal/str/osal_str.h"

void lexleo_panic(const char *msg) {
	const osal_stdio_ops_t *stdio_ops = osal_stdio_default_ops();
	OSAL_STDIO *err = stdio_ops->get_stderr();
	const char *text = msg ? msg : "(no message)";
	static const char prefix[] = "LexLeo panic: ";
	(void)stdio_ops->write(prefix, 1, sizeof(prefix) - 1, err, NULL);
	(void)stdio_ops->write(text, 1, osal_strlen(text),  err, NULL);
	(void)stdio_ops->write("\n", 1, 1, err, NULL);
	(void)stdio_ops->flush(err);
	abort();
}

void lexleo_panic_oom(void) {
	lexleo_panic("out of memory");
}
