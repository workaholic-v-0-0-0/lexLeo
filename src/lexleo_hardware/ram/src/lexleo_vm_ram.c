/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 Sylvain Labopin
 */

/**
 * @file lexleo_vm_ram.c
 * @ingroup lexleo_vm_ram_internal_group
 * @brief Implementation of the simulated RAM controller.
 *
 * @details
 * Implements byte-level read and write operations on simulated RAM
 * using RAM-relative offsets supplied by the interconnect.
 */

#include "lexleo_vm_ram/lexleo_vm_ram.h"

#include "lexleo_policy/lexleo_assert.h"

void lexleo_vm_ram_write_byte(
	lexleo_vm_ram_t *ram,
	size_t off,
	uint8_t val
) {
	LEXLEO_ASSERT(ram && off < LEXLEO_VM_RAM_SIZE);
	ram->cells[off] = val;
}

uint8_t lexleo_vm_ram_read_byte(const lexleo_vm_ram_t *ram, size_t off)
{
	LEXLEO_ASSERT(ram && off < LEXLEO_VM_RAM_SIZE);
	return ram->cells[off];
}
