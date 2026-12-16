/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 Sylvain Labopin
 */

/**
 * @file lexleo_vm_ram.h
 * @ingroup lexleo_vm_ram_api
 * @brief Simulated RAM representation and controller operations.
 *
 * @details
 * Defines the storage of the simulated RAM and exposes the byte-level
 * read and write operations of its controller.
 *
 * The interconnect is responsible for decoding physical addresses into
 * valid RAM-relative offsets before requesting access to the RAM.
 */

#ifndef LEXLEO_VM_RAM_H
#define LEXLEO_VM_RAM_H

#include "lexleo_hardware/lexleo_vm_hardware_specs.h"

#include "lexleo_policy/cstd/lexleo_cstd_types.h"

/**
 * @brief Simulated random-access memory.
 *
 * @details
 * Stores a fixed number of individually addressable bytes.
 * Storage is provided by the enclosing object.
 */
typedef struct lexleo_vm_ram_t {
	uint8_t cells[LEXLEO_VM_RAM_SIZE];
} lexleo_vm_ram_t;

/**
 * @brief Write a byte to RAM.
 *
 * @param[in,out] ram RAM instance to write to.
 * @param[in] off RAM-relative byte offset.
 * @param[in] val Byte to store.
 *
 * See contract:
 * - @ref specifications_lexleo_vm_ram_write_byte
 */
void lexleo_vm_ram_write_byte(
	lexleo_vm_ram_t *ram,
	size_t off,
	uint8_t val);

/**
 * @brief Read a byte from RAM.
 *
 * @param[in] ram RAM instance to read from.
 * @param[in] off RAM-relative byte offset.
 *
 * @return Byte stored at the specified offset.
 *
 * See contract:
 * - @ref specifications_lexleo_vm_ram_read_byte
 */
uint8_t lexleo_vm_ram_read_byte(const lexleo_vm_ram_t *ram, size_t off);

#endif /* LEXLEO_VM_RAM_H */
