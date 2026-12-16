@page specifications_lexleo_cli_main lexleo_cli_main() specifications

# Signature

```c
int lexleo_cli_main(void);
```

# Purpose

Run LexLeo with the default application configuration and return a process
exit status to `main()`.

# Preconditions

- None.

# Success

- Obtains the default configuration from `lexleo_app_default_cfg()`.
- Creates and initializes the application with `lexleo_app_create_init()`
  using that configuration.
- Calls `lexleo_app_run()` once with the initialized application.
- If `lexleo_app_run()` returns `LEXLEO_APP_STATUS_OK`, destroys the application
  and returns `EXIT_SUCCESS`.

# Failure

- If `lexleo_app_create_init()` returns `false`, returns `EXIT_FAILURE`
  without calling `lexleo_app_run()` or `lexleo_app_destroy()`.
- If `lexleo_app_run()` returns any status other than `LEXLEO_APP_STATUS_OK`,
  destroys the application and returns `EXIT_FAILURE`.

# Ownership

- If `lexleo_app_create_init()` succeeds, the CLI owns the application handle
  and calls `lexleo_app_destroy()` exactly once after `lexleo_app_run()`
  returns, regardless of its status.
