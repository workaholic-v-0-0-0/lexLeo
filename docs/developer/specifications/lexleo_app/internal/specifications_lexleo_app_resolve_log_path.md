@page specifications_lexleo_app_resolve_log_path lexleo_app_resolve_log_path() specifications

# Signature

~~~c
bool lexleo_app_resolve_log_path(
    char *out,
    size_t out_size,
    const osal_mem_ops_t *mem_ops,
    const osal_file_ops_t *file_ops);
~~~

# Purpose

Resolve the effective application log-file path and prepare its parent
directory hierarchy.

The configured log-file path takes precedence over the platform-default
log-file path.

# Preconditions

- If `out != NULL` and `out_size > 0`, `out` must designate a writable
  buffer of at least `out_size` bytes.
- `mem_ops` must point to a valid memory operations table.
- `file_ops` must point to a valid file operations table providing the
  required `open`, `gets`, `close`, and `mkdir` operations.

# Invalid arguments

- `out` must not be `NULL`.
- `out_size` must be greater than zero.

# Success

- Returns `true`.
- Stores the resolved log-file path in `out` as a null-terminated string.
- Successfully prepares the parent directory hierarchy of the resolved
  log-file path.
- Does not open or create the log file itself.

# Resolution strategy

1. Obtains the platform-default application configuration file path.
2. Attempts to read the `log_path` entry from the `[logger]` section of
   the application configuration file.
3. If the configured path cannot be obtained, falls back to the
   platform-default log-file path.
4. Delegates parent-directory preparation to
   `lexleo_app_platform_ensure_log_parent_dir_exists()`.

# Failure

- Returns `false` for invalid arguments.
- Returns `false` if neither the configured log-file path nor the
  platform-default log-file path can be obtained.
- Returns `false` if parent-directory preparation fails.
- The contents of `out` are unspecified on failure.
- Parent directories created before a failure are not removed.
- If closing the application configuration file fails, `lexleo_panic()` is
  invoked and no fallback is attempted.

# Ownership

- `out` remains owned by the caller.
- `mem_ops` and `file_ops` are borrowed for the duration of the call.
- No ownership of the supplied dependencies is transferred.

# Notes

- Failure to read the application configuration file does not prevent
  successful resolution through the platform-default log-file path.
- Failure to prepare the parent directory of a successfully resolved
  configured path does not trigger fallback to the platform-default path.
- Configuration-file parsing is limited to the information required for
  log-file path resolution.
- Configuration-file lines are limited to
  `LEXLEO_APP_MAX_LINE_SIZE` bytes, including any line-ending
  characters.
- Encountering an oversized line before obtaining the configured
  log-file path causes fallback to the platform-default log-file path.

# See also

- @ref specifications_lexleo_app_platform_ensure_log_parent_dir_exists
