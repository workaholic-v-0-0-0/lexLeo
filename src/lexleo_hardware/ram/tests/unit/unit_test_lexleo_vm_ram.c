/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 Sylvain Labopin
 */

/**
 * @file unit_test_lexleo_vm_ram.c
 * @ingroup lexleo_vm_ram_unit_tests
 * @brief Unit tests for the simulated RAM controller.
 *
 * @details
 * Tests byte-level read and write operations independently by directly
 * initializing or inspecting the underlying RAM cells.
 */

#include "lexleo_hardware/lexleo_vm_hardware_specs.h"
#include "lexleo_vm_ram/lexleo_vm_ram.h"

#include "osal/mem/osal_mem.h"

#include "lexleo_policy/cstd/lexleo_cstd_types.h"
#include "lexleo_policy/cstd/lexleo_cstd_lib.h"
#include "lexleo_policy/cstd/lexleo_cstd_jmp.h"

#include "lexleo_cmocka.h"

/**********************************************************************************************************************
 * @brief Test `lexleo_vm_ram_write_byte()`.
 *
 * See contract:
 * - @ref specifications_lexleo_vm_ram_write_byte "lexleo_vm_ram_write_byte() specifications".
 *
 * See test description:
 * - @ref testing_lexleo_vm_ram_unit_write_byte "lexleo_vm_ram_write_byte() unit tests section"
 */
static void test_lexleo_vm_ram_write_byte(void **state) {
	(void)state;

	/* ARRANGE */
	lexleo_vm_ram_t *ram = osal_calloc(1, sizeof(*ram));
	assert_non_null(ram);

	/* ACT */
	lexleo_vm_ram_write_byte(ram, 100, 0x07);

	/* ASSERT */
	assert_int_equal(ram->cells[100], 0x07);

	/* CLEANUP */
	osal_free(ram);
}

/**********************************************************************************************************************
 * @brief Test `lexleo_vm_ram_read_byte()`.
 *
 * See contract:
 * - @ref specifications_lexleo_vm_ram_read_byte "lexleo_vm_ram_read_byte() specifications".
 *
 * See test description:
 * - @ref testing_lexleo_vm_ram_unit_read_byte "lexleo_vm_ram_read_byte() unit tests section"
 */
static void test_lexleo_vm_ram_read_byte(void **state) {
	(void)state;

	/* ARRANGE */
	lexleo_vm_ram_t *ram = osal_calloc(1, sizeof(*ram));
	assert_non_null(ram);
	ram->cells[LEXLEO_VM_RAM_SIZE - 1] = 0x07;

	/* ACT */
	uint8_t ret = lexleo_vm_ram_read_byte(ram, LEXLEO_VM_RAM_SIZE - 1);

	/* ASSERT */
	assert_int_equal(ret, 0x07);

	/* CLEANUP */
	osal_free(ram);
}

//-----------------------------------------------------------------------------____________________________________________________________
// MAIN
//-----------------------------------------------------------------------------____________________________________________________________

/** @cond INTERNAL */
int main(void) {
	static const struct CMUnitTest lexleo_vm_ram_tests_non_parametric[] = {
		cmocka_unit_test(test_lexleo_vm_ram_write_byte),
		cmocka_unit_test(test_lexleo_vm_ram_read_byte),
	};

	int failed = 0;
	failed += cmocka_run_group_tests(lexleo_vm_ram_tests_non_parametric, NULL, NULL);

	return failed;
}
/** @endcond */
