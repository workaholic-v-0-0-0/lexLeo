@page specifications_lexleo_app_resolve_cfg_file_info lexleo_app_resolve_cfg_file_info() specifications

# Signature

~~~c
bool lexleo_app_resolve_cfg_file_info(
    lexleo_app_cfg_file_info_t *cfg_file_info,
    const char *cfg_file_path,
    const osal_mem_ops_t *mem_ops,
    const osal_file_ops_t *file_ops);
~~~

# Purpose

Read the optional application configuration file at `cfg_file_path` and
resolve the effective log file and VM ROM image paths together.

# Preconditions

- `cfg_file_info` points to a writable `lexleo_app_cfg_file_info_t`.
  Its prior contents need no initialization.
- `cfg_file_path` points to a valid null-terminated path.
- `mem_ops` provides valid memory operations for the file backend.
- `file_ops` provides valid `open`, `gets` and `close` operations.

# Resolution

1. Start with two empty paths. Open `cfg_file_path` in `"rb"` mode.
2. If `open` returns `OSAL_FILE_STATUS_NOENT`, proceed with both paths
   empty. Otherwise a successful open is required.
3. For an opened file, parse the entire file unless a read or parsing error
   occurs. Close the file exactly once, including on error.
4. After a successful read or an absent file, resolve the default log path
   if `log_path` is empty. Then resolve the default ROM image path if
   `vm_rom_image_path` is empty. A supplied value skips its own default.
5. Assign the complete result to `*cfg_file_info` only after both paths
   have been resolved.

# Configuration syntax

The following example selects a log file and the default ROM image.

~~~ini
[logger]
log_path=logs/lexleo.log

[vm]
rom_image_path=
~~~

- Each text line may contain at most `LEXLEO_APP_MAX_LINE_SIZE` bytes.
  This count includes any line ending and is checked before trimming.
  A final newline is optional.
- Trim leading and trailing whitespace. Skip empty lines and lines whose
  first remaining character is `#` or `;`.
- A line beginning with `[` starts a section. The first `]` must end the
  trimmed line and the brackets must enclose at least one character.
  Section names and keys are case-sensitive.
- Split other lines at the first `=`. Trim the key and value separately.
  The key must be nonempty. The value may be empty.
- Map `log_path` in `[logger]` to `cfg_file_info->log_path`.
  Map `rom_image_path` in `[vm]` to `cfg_file_info->vm_rom_image_path`.
- Ignore unrecognized keys and sections after checking line syntax.
  This also applies to assignments before the first section.
- A recognized value must fit in `LEXLEO_APP_PATH_BUFFER_SIZE` bytes,
  including its terminating null byte. Every occurrence must fit.
- The last occurrence of a recognized setting wins. An empty final value
  selects that setting's default.
- Quotes, backslashes, internal spaces, additional `=` characters and
  inline comment markers are literal parts of a value. Configured paths
  are stored as given after trimming. Relative paths remain relative.

# Success

- Returns `true` and stores two nonempty, null-terminated paths in
  `cfg_file_info->log_path` and `cfg_file_info->vm_rom_image_path`.
- Leaves both target files unopened and creates no directories.
  The resolver does not check the existence or contents of the ROM image.

# Failure

- Returns `false` if opening fails with any status other than
  `OSAL_FILE_STATUS_NOENT`, if reading fails, if a line violates the
  syntax or size rules, or if a required default cannot be resolved.
- A malformed or oversized line is an error even after both settings have
  been read. The resolver does not substitute defaults for a read or
  parsing error.
- On a `false` return, `*cfg_file_info` remains unchanged.
- If closing an opened file fails, `lexleo_panic()` is invoked even when
  an earlier error occurred. No default resolution follows.

# Ownership

- The caller owns the output structure and its two embedded arrays.
- The file path and operation tables are borrowed for this call.
- The resolver owns the open file handle until the close operation.

# See also

- @ref specifications_lexleo_app_platform_resolve_default_config_path
- @ref specifications_lexleo_app_platform_resolve_default_log_path
- @ref specifications_lexleo_app_platform_resolve_default_vm_rom_image_path
- @ref specifications_lexleo_app_complete_default_init
