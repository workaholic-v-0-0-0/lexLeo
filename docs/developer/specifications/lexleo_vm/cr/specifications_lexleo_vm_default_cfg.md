@page specifications_lexleo_vm_default_cfg lexleo_vm_default_cfg() specifications

# Signature

```c
lexleo_vm_cfg_t lexleo_vm_default_cfg(const char *rom_image_path);
```

# Purpose

Build the default VM configuration using the supplied ROM image path.

# Preconditions

- `rom_image_path` must point to a nonempty, null-terminated string.

# Success

- Returns a `lexleo_vm_cfg_t` value whose `rom_image_path` field holds
  the supplied pointer.
- Performs no memory allocation or file I/O.

# Failure

- This function cannot fail if the preconditions are satisfied.

# Ownership

- The caller owns the returned configuration value.
- The configuration borrows the path string. The caller must keep it
  valid until the last initialization call that uses it returns.
- No destructor is required for `lexleo_vm_cfg_t`.

# Notes

- Pass the configuration to `lexleo_vm_create_init()` or directly to
  `lexleo_vm_complete_default_init()` after `lexleo_vm_create()`.
- `lexleo_vm_complete_default_init()` loads the ROM image. An unreadable
  image causes VM initialization to fail.

# See also

- @ref specifications_lexleo_vm_create_init
- @ref specifications_lexleo_vm_complete_default_init
