/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 Sylvain Labopin
 */

/**
 * @file lexleo_vm_borrower.c
 * @ingroup lexleo_vm_internal_group
 * @brief Runtime implementation for the LexLeo VM module.
 *
 * @details
 * This file implements the borrower-facing runtime functions used to run
 * previously created and initialized LexLeo VM handles.
 */

#include "lexleo_vm_ram/lexleo_vm_ram.h"

#include "internal/lexleo_vm_handle.h"

#include "lexleo_vm/borrowers/lexleo_vm_borrowers_api.h"

#include "lexleo_policy/lexleo_assert.h"

/* Dirty functional test - begin */
#include "osal/str/osal_str.h"
#include "lexleo_vm_rom/lexleo_vm_rom.h"
#include "logger/borrowers/logger_borrowers_api.h"
/* Dirty functional test - end */

lexleo_vm_status_t lexleo_vm_run(lexleo_vm_t *vm)
{
	LEXLEO_ASSERT(vm);

	/* Dirty functional test - begin */
	char message[1024] = { 0 };
	int ret =
	osal_snprintf(
		message,
		sizeof(message),
		"ROM starts with 0x%02X",
		(unsigned int)lexleo_vm_rom_read_byte(&vm->rom, 0)
	);
	LEXLEO_ASSERT(ret >= 0 && (size_t)ret < sizeof(message));
	logger_status_t logger_st = logger_log(vm->logger, message);
	LEXLEO_ASSERT(logger_st == LOGGER_STATUS_OK);
	/* Dirty functional test - end */

	return LEXLEO_VM_STATUS_OK; // placeholder
}
