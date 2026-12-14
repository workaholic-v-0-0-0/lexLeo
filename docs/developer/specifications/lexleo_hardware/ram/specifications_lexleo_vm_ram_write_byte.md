@page specifications_lexleo_vm_ram_write_byte lexleo_vm_ram_write_byte() specifications

# Signature

```c
void lexleo_vm_ram_write_byte(
    lexleo_vm_ram_t *ram,
    size_t off,
    uint8_t val);
```

# Purpose

Write the byte `val` to the RAM cell at offset `off`.

# Preconditions

- `ram` must point to a valid, writable `lexleo_vm_ram_t` instance.
- `off` must satisfy `off < LEXLEO_VM_RAM_SIZE`.

# Invalid arguments

- None. Violations of the preconditions are programming errors.

# Success

- Sets `ram->cells[off]` to `val`.
- Leaves all other RAM cells unchanged.

# Failure

- None, provided that the preconditions are satisfied.

# Ownership

- `ram` is borrowed for the duration of the call.
- No ownership transfer occurs.

# Notes

- `off` is a RAM-relative byte offset, not a physical address.
- Physical address decoding and validation are the responsibility of the
  interconnect.
- The operation does not allocate or release memory.
