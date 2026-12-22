/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 Sylvain Labopin
 */

/**
 * @file lexleo_vm_handle.h
 * @ingroup lexleo_vm_internal_group
 * @brief Private LexLeo VM handle definition.
 *
 * @details
 * Defines the internal representation of the opaque `lexleo_vm_t`
 * handle, including its borrowed runtime dependencies and simulated
 * hardware components.
 *
 * This header is private to the `lexleo_vm` implementation and must not
 * be included by public API clients.
 */

#ifndef LEXLEO_VM_HANDLE_H
#define LEXLEO_VM_HANDLE_H

#include "osal/mem/osal_mem_types.h"
#include "osal/file/osal_file_types.h"
#include "osal/str/osal_str_types.h"
#include "osal/time/osal_time_types.h"

#include "stream/common/stream_opaque_type.h"

#include "logger/common/logger_opaque_type.h"

#include "lexleo_vm_ram/lexleo_vm_ram.h"
#include "lexleo_vm_rom/lexleo_vm_rom.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Private LexLeo VM handle structure.
 *
 * @details
 * Groups the external borrowed dependencies injected at creation time
 * and the hardware components that constitute the virtual machine.
 */
struct lexleo_vm_t {

	/** Borrowed memory operations. */
	const osal_mem_ops_t *mem_ops;

	/** Borrowed file operations. */
	const osal_file_ops_t *file_ops;

	/** Borrowed string operations. */
	const osal_str_ops_t *str_ops;

	/** Borrowed time operations. */
	const osal_time_ops_t *time_ops;

	/** Borrowed input stream. */
	stream_t *in;

	/** Borrowed output stream. */
	stream_t *out;

	/** Borrowed logger. */
	logger_t *logger;

	/* Hardware components */

	/** Embedded RAM. */
	lexleo_vm_ram_t ram;

	/** Embedded ROM. */
	lexleo_vm_rom_t rom;

	/* TODO: Other hardware components. */
};

#ifdef __cplusplus
}
#endif

#endif /* LEXLEO_VM_HANDLE_H */
