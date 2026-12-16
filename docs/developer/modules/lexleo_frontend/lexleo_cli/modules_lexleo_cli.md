@page modules_lexleo_cli CLI

# Overview

The `lexleo_cli` module provides the command-line frontend for LexLeo.
The `main()` function delegates execution to `lexleo_cli_main()` and returns
its exit status.

# Current execution

`lexleo_cli_main()`:

1. Obtains the default configuration from `lexleo_app_default_cfg()`.
2. Creates and initializes the application with `lexleo_app_create_init()`.
   If this step fails, the CLI returns `EXIT_FAILURE` immediately.
3. Runs the application with `lexleo_app_run()`.
4. Destroys the application with `lexleo_app_destroy()`, even if execution fails.

After cleanup, the CLI returns `EXIT_SUCCESS` if `lexleo_app_run()` returned
`LEXLEO_APP_STATUS_OK`, or `EXIT_FAILURE` otherwise.

# Planned functionality

The CLI is intended to parse command-line arguments and populate
`lexleo_app_cfg_t` before application initialization.

This will allow users to select the requested application action and
override default configuration values.

Action-specific initialization and execution will remain the
responsibility of the `lexleo_app` module.

# Components

| Component | Description | Reference |
|-----------|-------------|-----------|
| Public API | `lexleo_cli.h` declares `lexleo_cli_main()`. | @ref lexleo_cli_group |
| Implementation | `lexleo_cli.c` manages the application lifecycle and translates the result into a process exit status. | @ref lexleo_cli_internal_group |

# See also

- @ref specifications_lexleo_cli "CLI specifications"
- @ref modules_lexleo_app "LexLeo application module"
