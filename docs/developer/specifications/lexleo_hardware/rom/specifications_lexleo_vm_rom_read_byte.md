@page specifications_lexleo_vm_rom_read_byte lexleo_vm_rom_read_byte() specifications

# Signature

```c
uint8_t lexleo_vm_rom_read_byte(
    const lexleo_vm_rom_t *rom,
    size_t off);
```

# Purpose

Read the byte stored in the ROM cell at offset `off`.

# Preconditions

- `rom` must point to a valid `lexleo_vm_rom_t` instance.
- `off` must satisfy `off < LEXLEO_VM_ROM_SIZE`.
- The ROM cell at offset `off` must be initialized.

# Invalid arguments

- None. Violations of the preconditions are programming errors.

# Success

- Returns the value of `rom->cells[off]`.
- Leaves all ROM cells unchanged.

# Failure

- None, provided that the preconditions are satisfied.

# Ownership

- `rom` is borrowed for the duration of the call.
- No ownership transfer occurs.

# Notes

- `off` is a ROM-relative byte offset.
- Physical address decoding and validation are the responsibility of the
  interconnect.
- The VM loads the ROM image during initialization.
- The operation does not allocate or release memory.
