/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 Sylvain Labopin
 */

/**
 * @file lexleo_vm_rom.c
 * @ingroup lexleo_vm_rom_internal_group
 * @brief Implementation of the simulated ROM controller.
 *
 * @details
 *
 */

#include "lexleo_vm_rom/lexleo_vm_rom.h"

/* todo
 * initialize rom from the relative file whose path is given by client code and is fetched from
 * typedef struct lexleo_vm_cfg_t {
 *		const char *rom_image_path;
 * } lexleo_vm_cfg_t;
 */

#define LEXLEO_ROM_IMAGE_PATH
