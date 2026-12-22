@page specifications_lexleo_vm_complete_default_init lexleo_vm_complete_default_init() specifications

# Signature

```c
lexleo_vm_status_t lexleo_vm_complete_default_init(
    lexleo_vm_t *vm,
    const lexleo_vm_cfg_t *cfg);
```

# Purpose

Complete the default initialization of a LexLeo VM handle by loading the
ROM image and creating the runtime resources owned by the VM.

# Preconditions

- `vm` must point to a valid handle created by `lexleo_vm_create()`.
- Each owned resource pointer that this call will initialize must be `NULL`.
- The VM must have valid memory and file operations tables. The file
  operations table must provide `open`, `read`, and `close`.
- `cfg` must point to a valid `lexleo_vm_cfg_t` instance.
- `cfg->rom_image_path` must point to a nonempty, null-terminated string.

# ROM initialization

The VM opens `cfg->rom_image_path` in binary read mode and reads the first
`LEXLEO_VM_ROM_SIZE` bytes directly into `vm->rom.cells`. It ignores any
trailing bytes. The VM uses only the supplied path.

Once the file is open, the VM attempts to close it even if the read fails.

# Success

- Returns `LEXLEO_VM_STATUS_OK`.
- Each ROM cell contains the image byte at the corresponding offset.
- Initializes the default runtime resources owned by the VM.
- Leaves the borrowed dependencies stored by `lexleo_vm_create()` unchanged.

# Failure

- Returns an error status if the image cannot be opened, the read reports
  an error, or fewer than `LEXLEO_VM_ROM_SIZE` bytes are read.
- Returns `LEXLEO_VM_STATUS_STREAM_FACTORY_INIT_OOM` if the default stream
  factory cannot be created.
- Returns `LEXLEO_VM_STATUS_STREAM_IO_CREATOR_INIT_OOM` if the default stdio
  stream creator cannot be created.
- Returns `LEXLEO_VM_STATUS_STREAM_FILE_CREATOR_INIT_OOM` if the default file
  stream creator cannot be created.
- Returns `LEXLEO_VM_STATUS_STREAM_BUFFER_CREATOR_INIT_OOM` if the default
  buffer stream creator cannot be created.
- If closing the ROM image file fails, the VM invokes `lexleo_panic()`
  even if the read also failed. No status is returned in this case.
- After an error return, the VM may be partially initialized. A failed
  read may have modified some ROM cells.

# Ownership

- The VM borrows `cfg` and `cfg->rom_image_path` for the duration of the
  call and retains neither pointer.
- ROM storage is part of the VM handle and requires no separate release.
- The VM owns each runtime resource successfully created by this function.
- The caller retains ownership of the handle and must call
  `lexleo_vm_destroy()` to release it, even if initialization failed.

# Notes

- Initialization must succeed before the caller runs the VM.
- Resources injected by white-box tests remain owned by the test.
  Before calling `lexleo_vm_destroy()`, the test must destroy each injected
  resource with its matching idempotent destructor and ensure that the
  corresponding field is reset to `NULL`.

# See also

- @ref specifications_lexleo_vm_default_cfg
- @ref specifications_lexleo_vm_create_init
- @ref specifications_lexleo_vm_destroy
- @ref specifications_lexleo_vm_rom
