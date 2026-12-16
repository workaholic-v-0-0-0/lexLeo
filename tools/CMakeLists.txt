# SPDX-License-Identifier: GPL-3.0-or-later
# Copyright (C) 2026 Sylvain Labopin

add_subdirectory(osal_tools)

add_executable(
    open_docs_executable
    "open_docs.c"
)

target_link_libraries(
    open_docs_executable
    PRIVATE
        osal_tools
)

add_executable(
    deploy_docs_executable
    "deploy_docs.c"
)

target_link_libraries(
    deploy_docs_executable
    PRIVATE
        osal_process
        osal_str
        osal_stdio
        lexleo_policy_headers
)
