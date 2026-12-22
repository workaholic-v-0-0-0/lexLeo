@page testing_lexleo_vm_rom_unit lexleo_vm_rom.c unit tests

---

@anchor testing_lexleo_vm_rom_unit_read_byte

# lexleo_vm_rom_read_byte() unit tests

See @ref specifications_lexleo_vm_rom_read_byte "lexleo_vm_rom_read_byte() specifications".

## Functions under test

```c
uint8_t lexleo_vm_rom_read_byte(
    const lexleo_vm_rom_t *rom,
    size_t off);
```

## Test doubles

- None.

## Tested scenarios

| WHEN | EXPECT |
| ---- | ------ |
| The last ROM cell is initialized to `0x07` and `lexleo_vm_rom_read_byte()` is called with `off == LEXLEO_VM_ROM_SIZE - 1` | Returns `0x07`. |

## Scope

The test initializes the last ROM cell directly and reads it through
`lexleo_vm_rom_read_byte()`. This exercises the highest valid ROM-relative
byte offset without requiring a ROM image file or VM initialization.
