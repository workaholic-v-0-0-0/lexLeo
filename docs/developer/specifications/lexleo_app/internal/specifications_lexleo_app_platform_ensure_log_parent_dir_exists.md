@page specifications_lexleo_app_platform_ensure_log_parent_dir_exists lexleo_app_platform_ensure_log_parent_dir_exists() specifications

# Signature

~~~c
bool lexleo_app_platform_ensure_log_parent_dir_exists(
    const char *log_path,
    const osal_file_ops_t *file_ops);
~~~

# Purpose

Prepare the parent directory hierarchy of the target application log file
according to the active platform's path conventions.

# Preconditions

- If `log_path != NULL`, `log_path` must designate a valid null-terminated
  string.
- `file_ops` must point to a valid file operations table providing a valid
  `mkdir` operation.

# Invalid arguments

- `log_path` must not be `NULL`.
- `log_path` must not be an empty string.

# Success

- Returns `true`.
- Processes the parent-directory components in hierarchical order.
- Attempts to create each required directory through `file_ops->mkdir()`.
- Accepts both `OSAL_FILE_STATUS_OK` and `OSAL_FILE_STATUS_EXISTS` as
  successful outcomes.
- Leaves `log_path` unchanged.
- Does not open or create the log file itself.

# Failure

- Returns `false` for invalid arguments.
- Returns `false` if `log_path` cannot be copied into the internal path
  buffer without truncation.
- Returns `false` if a parent-directory path cannot be extracted.
- Returns `false` if the path form is unsupported by the active
  platform-specific implementation.
- Returns `false` if any `mkdir` operation returns a status other than
  `OSAL_FILE_STATUS_OK` or `OSAL_FILE_STATUS_EXISTS`.
- Parent directories created before a failure are not removed.

# Platform-specific behavior

## Linux and macOS

- Uses `/` as the directory separator.
- Supports absolute and relative paths containing a parent-directory
  component.
- Rejects paths without a directory separator and paths whose only
  directory separator is the leading `/`.

## Windows

- Uses `\` as the directory separator.
- Supports drive-letter absolute paths containing a parent-directory
  component below the drive root.
- Rejects relative paths and UNC paths.

# Ownership

- `log_path` and `file_ops` are borrowed for the duration of the call.
- No ownership of the supplied dependencies is transferred.

# Notes

- The current implementation uses an internal path buffer of 1024 bytes,
  including the terminating null character.
- An `OSAL_FILE_STATUS_EXISTS` status is accepted without independently
  verifying that the existing filesystem entry is a directory.
- Successful completion does not guarantee that the target log file can
  subsequently be opened or created.

# See also

- @ref specifications_lexleo_app_resolve_log_path
- @ref specifications_osal_file_mkdir
