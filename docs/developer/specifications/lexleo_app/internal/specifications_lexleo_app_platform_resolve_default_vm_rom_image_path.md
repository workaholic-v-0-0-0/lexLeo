@page specifications_lexleo_app_platform_resolve_default_vm_rom_image_path lexleo_app_platform_resolve_default_vm_rom_image_path() specifications

# Signature

~~~c
bool lexleo_app_platform_resolve_default_vm_rom_image_path(
    char *out,
    size_t out_size);
~~~

# Purpose

Build the default VM ROM image path for a missing or empty
`rom_image_path` setting in the `[vm]` section.

# Preconditions

- `out` points to a writable buffer of at least `out_size` bytes.
- `out_size` is greater than zero and includes space for the terminating
  null byte.

# Platform defaults

- Linux uses `/usr/share/lexleo/rom/rom_image.lexleo_rom_img`.
- macOS uses `/usr/local/share/lexleo/rom/rom_image.lexleo_rom_img`.
- Windows uses `share\lexleo\rom\rom_image.lexleo_rom_img` under the
  installation directory. The resolver removes the executable name and
  its parent directory (assumed to be `bin`) from the executable path.
  It returns the resulting image path in UTF-8.

# Success

- Returns `true` and stores the complete null-terminated path in `out`.
- Performs no file or directory operations on the target. Resolution can
  succeed even when the image is missing. The application passes the
  selected path to VM initialization.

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
