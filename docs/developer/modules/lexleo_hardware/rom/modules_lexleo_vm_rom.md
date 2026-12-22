@page modules_lexleo_vm_rom lexleo_vm_rom

# Purpose

The `lexleo_vm_rom` module simulates the read-only memory (ROM) of the
LexLeo virtual machine and provides byte-level access through its
controller.

# Public API

- @ref lexleo_vm_rom_api "lexleo_vm_rom API"

# Architectural role

The interconnect decodes physical addresses and passes ROM-relative
byte offsets to the ROM controller.

The controller handles read requests synchronously. It performs no
autonomous operations and requires no periodic update in the VM
execution loop.

# Main concepts

## Memory representation

A `lexleo_vm_rom_t` instance stores the ROM contents in `cells`, a
fixed-size array of individually addressable bytes.

The constant `LEXLEO_VM_ROM_SIZE` in the shared hardware specifications
defines the ROM capacity in bytes.

## Controller operations

The ROM controller exposes only `lexleo_vm_rom_read_byte()`. Given a
ROM-relative byte offset `off`, this function returns `rom->cells[off]`.

## Ownership and lifecycle

The caller provides storage for the ROM. The module requires no
separate allocation, construction, or destruction.

The LexLeo VM embeds a `lexleo_vm_rom_t` instance in its handle.
During initialization, the VM loads the ROM image directly into
`cells` before the first read.

# Related modules

- @ref lexleo_hardware_group "LexLeo hardware"

# See also

- @ref specifications_lexleo_vm_rom "lexleo_vm_rom specifications"
- @ref lexleo_vm_rom_unit_tests "lexleo_vm_rom unit tests"
