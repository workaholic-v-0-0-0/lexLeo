@page testing_lexleo_vm_ram_unit lexleo_vm_ram.c unit tests

---

@anchor testing_lexleo_vm_ram_unit_write_byte

# lexleo_vm_ram_write_byte() unit tests

See @ref specifications_lexleo_vm_ram_write_byte "lexleo_vm_ram_write_byte() specifications".

## Functions under test

```c
void lexleo_vm_ram_write_byte(
    lexleo_vm_ram_t *ram,
    size_t off,
    uint8_t val);
```

## Test doubles

- None.

## Tested scenarios

| WHEN | EXPECT |
| ---- | ------ |
| `lexleo_vm_ram_write_byte()` is called on a zero-initialized RAM instance with `off == 100` and `val == 0x07` | `ram->cells[100] == 0x07`. |

## Scope

The test directly inspects the underlying RAM cell to verify the write
operation independently of `lexleo_vm_ram_read_byte()`.

---

@anchor testing_lexleo_vm_ram_unit_read_byte

# lexleo_vm_ram_read_byte() unit tests

See @ref specifications_lexleo_vm_ram_read_byte "lexleo_vm_ram_read_byte() specifications".

## Functions under test

```c
uint8_t lexleo_vm_ram_read_byte(
    const lexleo_vm_ram_t *ram,
    size_t off);
```

## Test doubles

- None.

## Tested scenarios

| WHEN | EXPECT |
| ---- | ------ |
| The last RAM cell is initialized to `0x07` and `lexleo_vm_ram_read_byte()` is called with `off == LEXLEO_VM_RAM_SIZE - 1` | Returns `0x07`. |

## Scope

The test directly initializes the underlying RAM cell to verify the read
operation independently of `lexleo_vm_ram_write_byte()`.

The selected offset exercises the upper boundary of the valid RAM
offset range.
