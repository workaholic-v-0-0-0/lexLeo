@page specifications_lexleo_vm_ram_read_byte lexleo_vm_ram_read_byte() specifications

# Signature

```c
uint8_t lexleo_vm_ram_read_byte(
    const lexleo_vm_ram_t *ram,
    size_t off);
```

# Purpose

Read the byte stored in the RAM cell at offset `off`.

# Preconditions

- `ram` must point to a valid `lexleo_vm_ram_t` instance.
- `off` must satisfy `off < LEXLEO_VM_RAM_SIZE`.
- The RAM cell at offset `off` must be initialized.

# Invalid arguments

- None. Violations of the preconditions are programming errors.

# Success

- Returns the value of `ram->cells[off]`.
- Leaves all RAM cells unchanged.

# Failure

- None, provided that the preconditions are satisfied.

# Ownership

- `ram` is borrowed for the duration of the call.
- No ownership transfer occurs.

# Notes

- `off` is a RAM-relative byte offset, not a physical address.
- Physical address decoding and validation are the responsibility of
  the interconnect.
- The operation does not allocate or release memory.
