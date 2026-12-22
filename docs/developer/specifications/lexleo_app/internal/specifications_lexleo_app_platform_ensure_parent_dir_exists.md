@page specifications_lexleo_app_platform_ensure_parent_dir_exists lexleo_app_platform_ensure_parent_dir_exists() specifications

# Signature

~~~c
bool lexleo_app_platform_ensure_parent_dir_exists(
    const char *file_path,
    const osal_file_ops_t *file_ops);
~~~

# Purpose

Prepare the parent directories of a file using the active platform's path
conventions. The application uses this service before creating a missing
logger stream.

# Preconditions

- If non-NULL, `file_path` points to a valid null-terminated path string.
- `file_ops` provides a valid `mkdir` operation.

# Success

- Returns `true`. Processes the directory prefixes from left to right.
- For each required prefix, accepts either `OSAL_FILE_STATUS_OK` or
  `OSAL_FILE_STATUS_EXISTS` from `file_ops->mkdir()`.
- A bare filename and a file directly under a supported root require
  no calls to `mkdir`.
- Leaves `file_path` unchanged. Never opens or creates the target file.

# Platform-specific behavior

## Linux and macOS

- Accepts absolute and relative paths. Uses `/` as the separator.
- Skips the leading slash and repeated separators when identifying
  prefixes. Both `lexleo.log` and `/lexleo.log` require no directory
  creation. For `logs/run/lexleo.log` the calls target `logs` and
  `logs/run`, in that order.

## Windows

- Accepts relative, root-relative, drive-letter and UNC paths. Ordinary
  paths accept `\` and `/`. The working copy uses backslashes.
- Accepts extended drive and UNC paths with backslashes, such as
  `\\?\C:\logs\lexleo.log` and `\\?\UNC\server\share\logs\lexleo.log`.
- Skips drive and share roots. For `\\server\share\logs\lexleo.log` the
  only directory passed to `mkdir` is `\\server\share\logs`.
- Skips empty, `.` and `..` components as individual creation targets.

# Failure

- Returns `false` for a null or empty path, a trailing separator, or a
  path that cannot be copied into `LEXLEO_APP_PATH_BUFFER_SIZE` bytes,
  including the terminating null byte.
- On Windows, returns `false` for an incomplete UNC root, a drive prefix
  with no file component, a forward slash in an extended path, or an
  unsupported device namespace.
- Stops at the first failing directory operation and returns `false`.
  Directories created before a failure remain in place.

# Ownership

- The caller retains ownership of `file_path` and `file_ops`.
  Both are borrowed for the duration of the call.

# Notes

- The service accepts `OSAL_FILE_STATUS_EXISTS` without checking the type
  of the existing entry. A subsequent file open can still fail.

# See also

- @ref specifications_lexleo_app_complete_default_init
- @ref specifications_osal_file_mkdir
