@page specifications_lexleo_app_platform_resolve_default_log_path lexleo_app_platform_resolve_default_log_path() specifications

# Signature

~~~c
bool lexleo_app_platform_resolve_default_log_path(
    char *out,
    size_t out_size);
~~~

# Purpose

Build the default log file path for a missing or empty `log_path`
setting in the `[logger]` section.

# Preconditions

- `out` points to a writable buffer of at least `out_size` bytes.
- `out_size` is greater than zero and includes space for the terminating
  null byte.

# Platform defaults

- Linux uses `$HOME/.local/state/lexleo/lexleo.log`.
- macOS uses `$HOME/Library/Logs/LexLeo/lexleo.log`.
- Windows uses `%LOCALAPPDATA%\LexLeo\logs\lexleo.log`. The resolver
  reads the Windows environment value in UTF-16 and returns a UTF-8 path.

# Success

- Returns `true` and stores the complete null-terminated path in `out`.
- Creates no directories and performs no access to the log file.
  The application prepares the parent directories when it needs to
  create a logger stream.

# Failure

- Returns `false` if formatting fails or the complete path, including
  the terminating null byte, does not fit in `out`.
- On Linux and macOS, returns `false` if `HOME` is unset or empty.
- On Windows, returns `false` if `LOCALAPPDATA` is missing, empty or
  unavailable, UTF-8 conversion fails or an intermediate buffer is too
  small.
- The contents of `out` are unspecified on failure.

# Ownership

- The caller owns `out`. The service retains no pointer to it.

# See also

- @ref specifications_lexleo_app_resolve_cfg_file_info
- @ref specifications_lexleo_app_platform_ensure_parent_dir_exists
