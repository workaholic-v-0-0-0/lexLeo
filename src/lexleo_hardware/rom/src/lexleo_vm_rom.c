/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 Sylvain Labopin
 */

/**
 * @file lexleo_vm_rom.c
 * @ingroup lexleo_vm_rom_internal_group
 * @brief Implementation of the simulated ROM controller.
 *
 * @details
 * Implements byte-level read access to the simulated ROM using ROM-relative
 * offsets.
 *
 * The interconnect is responsible for decoding physical addresses into valid
 * ROM-relative offsets before requesting access to the ROM.
 *
 * ROM initialization is performed separately during VM initialization.
 */

#include "lexleo_vm_rom/lexleo_vm_rom.h"

#include "lexleo_policy/lexleo_assert.h"

uint8_t lexleo_vm_rom_read_byte(const lexleo_vm_rom_t *rom, size_t off)
{
	LEXLEO_ASSERT(rom && off < LEXLEO_VM_ROM_SIZE);

	return rom->cells[off];
}
