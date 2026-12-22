/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 Sylvain Labopin
 */

/**
 * @file lexleo_vm_rom.h
 * @ingroup lexleo_vm_rom_api
 * @brief Simulated ROM representation and controller operations.
 *
 * @details
 * Defines the storage of the simulated ROM and exposes the byte-level
 * read and write operations of its controller.
 *
 * The interconnect is responsible for decoding physical addresses into
 * valid ROM-relative offsets before requesting access to the ROM.
 */

#ifndef LEXLEO_VM_ROM_H
#define LEXLEO_VM_ROM_H

#include "lexleo_hardware/lexleo_vm_hardware_specs.h"

#include "lexleo_policy/cstd/lexleo_cstd_types.h"

/**
 * @brief Simulated random-access memory.
 *
 * @details
 * Stores a fixed number of individually addressable bytes.
 * Storage is provided by the enclosing object.
 */
typedef struct lexleo_vm_rom_t {
	uint8_t cells[LEXLEO_VM_ROM_SIZE];
} lexleo_vm_rom_t;

/**
 * @brief Read a byte from ROM.
 *
 * @param[in] rom ROM instance to read from.
 * @param[in] off ROM-relative byte offset.
 *
 * @return Byte stored at the specified offset.
 *
 * See contract:
 * - @ref specifications_lexleo_vm_rom_read_byte
 */
uint8_t lexleo_vm_rom_read_byte(const lexleo_vm_rom_t *rom, size_t off);

#endif /* LEXLEO_VM_ROM_H */
