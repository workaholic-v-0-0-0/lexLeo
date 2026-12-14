@page modules_lexleo_vm_ram lexleo_vm_ram

# Purpose

The `lexleo_vm_ram` module simulates the random-access memory (RAM)
of the LexLeo virtual machine and the operations of its controller.

# Public API

- @ref lexleo_vm_ram_api "lexleo_vm_ram API"

# Architectural role

The `lexleo_vm_ram` module is a simulated hardware component.

Its controller responds synchronously to read and write requests
issued through the interconnect. It performs no autonomous operations
and therefore requires no periodic update in the VM execution loop.

Physical address decoding is the responsibility of the interconnect.

# Main concepts

## Memory representation

RAM is represented by a `lexleo_vm_ram_t` instance containing a
fixed-size array of individually addressable bytes.

Its capacity is defined by `LEXLEO_VM_RAM_SIZE` in the shared hardware
specifications.

## Controller operations

The RAM controller exposes two operations:

- `lexleo_vm_ram_read_byte()`
- `lexleo_vm_ram_write_byte()`

Both operations use RAM-relative byte offsets.

## Ownership and lifecycle

RAM storage is provided by the caller. The module does not manage
dynamic allocation or deallocation and requires no separate construction
or destruction operations.

# Related modules

- @ref lexleo_hardware_group "LexLeo hardware"

# See also

- @ref specifications_lexleo_vm_ram "lexleo_vm_ram specifications"
- @ref lexleo_vm_ram_unit_tests "lexleo_vm_ram unit tests"
