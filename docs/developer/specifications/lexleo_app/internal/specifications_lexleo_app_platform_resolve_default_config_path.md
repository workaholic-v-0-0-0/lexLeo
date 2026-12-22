@page specifications_lexleo_app_platform_resolve_default_config_path lexleo_app_platform_resolve_default_config_path() specifications

# Signature

~~~c
bool lexleo_app_platform_resolve_default_config_path(
    char *out,
    size_t out_size);
~~~

# Purpose

Determine where the application should look for its configuration file.

# Preconditions

- `out` points to a writable buffer of at least `out_size` bytes.
- `out_size` is greater than zero and includes space for the terminating
  null byte.

# Platform defaults

- Linux uses `/etc/lexleo/lexleo.conf`.
- macOS uses `/usr/local/etc/lexleo/lexleo.conf`.
- Windows uses `config\lexleo.ini` under the installation directory.
  The executable is assumed to be in its `bin` subdirectory. The resolver
  derives the installation directory from the running executable and
  returns a UTF-8 path independent of the current working directory.

# Success

- Returns `true` and stores the complete null-terminated path in `out`.
- Performs no configuration file access and creates no directories.
  The file may be absent. Its absence is handled separately by
  `lexleo_app_resolve_cfg_file_info()`.

# Failure

- Returns `false` if formatting fails or the complete path, including
  the terminating null byte, does not fit in `out`.
- On Windows, also returns `false` if the executable path cannot be
  retrieved in full, the installation directory cannot be determined,
  UTF-8 conversion fails or an intermediate buffer is too small.
- The contents of `out` are unspecified on failure.

# Ownership

- The caller owns `out`. The service retains no pointer to it.

# See also

- @ref specifications_lexleo_app_resolve_cfg_file_info
- @ref specifications_lexleo_app_complete_default_init
