# SPDX-License-Identifier: GPL-3.0-or-later
# Copyright (C) 2026 Sylvain Labopin

add_executable(
    unit_test_lexleo_vm_ram
    "${CMAKE_CURRENT_SOURCE_DIR}/unit_test_lexleo_vm_ram.c"
)

target_link_libraries(
    unit_test_lexleo_vm_ram
    PRIVATE
        lexleo_vm_ram
        osal_mem
        lexleo_cmocka_support
        lexleo_policy_headers
)

add_test(
    NAME unit_test_lexleo_vm_ram
    COMMAND unit_test_lexleo_vm_ram
)
