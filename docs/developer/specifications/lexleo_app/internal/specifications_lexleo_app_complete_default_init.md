@page specifications_lexleo_app_complete_default_init lexleo_app_complete_default_init() specifications

# Signature

```c
lexleo_app_cr_status_t lexleo_app_complete_default_init(
    lexleo_app_t *app,
    const lexleo_app_cfg_t *cfg
);
```

# Purpose

Complete application initialization using `cfg` and the borrowed runtime
dependencies stored in the handle.

The currently supported action is `LEXLEO_APP_ACTION_CONTROL_VM`.

# Preconditions

- `app` must point to a valid handle created by `lexleo_app_create()`.
- `app->stream_owner_opaque` must designate a valid container allocated
  during handle creation.
- The stream factory and its three stream creators must either all be
  present or all be `NULL`.
- Previously initialized or injected resources must be valid and compatible
  with the requested configuration and their ownership contracts.
- The only permitted aliases between stream fields are `vm_in == in`
  and `vm_out == out`.
- Each distinct stream stored in the handle must be owned by the application.
- An existing VM must borrow the streams, logger, and runtime operations
  associated with this application.
- Each of `app->log_path` and `app->vm_rom_image_path` must contain an
  empty string or a null-terminated path within its buffer.
- The borrowed runtime operations must support the requested initialization.
  Configuration uses `open`, `gets` and `close`. Creating a missing logger
  stream also requires `mkdir`.
- `cfg != NULL`.
- `cfg->action` must be `LEXLEO_APP_ACTION_CONTROL_VM`.
- Each non-NULL input path, dynamic-library path, and output path must
  designate a valid null-terminated string.
- For each of `cfg->in`, `cfg->out`, and `cfg->err`:
    - `kind` must be `LEXLEO_APP_IO_STDIO`, `LEXLEO_APP_IO_FILE`,
      or `LEXLEO_APP_IO_BUFFER`.
    - For `LEXLEO_APP_IO_STDIO` and `LEXLEO_APP_IO_BUFFER`,
      `path` and `mode` must be `NULL`.
    - For `LEXLEO_APP_IO_FILE`, `path` must point to a nonempty,
      null-terminated file path.
        - For `cfg->in`, `mode` must be `"rb"`.
        - For `cfg->out` and `cfg->err`, `mode` must be `"wb"`
          or `"ab"`.

# Success

- Returns `LEXLEO_APP_CR_STATUS_OK`.
- Leaves `app` initialized for the requested action.
- Preserves previously initialized or injected resources.
- Leaves both `app->log_path` and `app->vm_rom_image_path` nonempty and
  null-terminated.

# Initialization order

1. Copy the action, all input path pointers, all dynamic library path
   pointers and the output path pointer from `cfg` into `app`.
2. Initialize missing input, output and error streams, in that order.
   Standard streams select stdin, stdout and stderr, respectively.
3. Determine the configuration file path. Resolve both path settings with
   `lexleo_app_resolve_cfg_file_info()`, even when paths or resources have
   already been injected. A missing file selects platform defaults.
4. Copy the resolved log path into `app->log_path` only if it is empty.
5. If `app->logger_stream` is absent, prepare the parent directories of
   `app->log_path` and create the stream in `"ab"` mode. An existing logger
   stream skips both operations. The application does not create parent
   directories for the configuration file or the ROM image.
6. If the logger is absent, create one that borrows the logger stream.
7. Preserve the stream owner container. If the factory and its three
   creators are absent, create them and store them in that container.
8. Copy the resolved ROM image path into `app->vm_rom_image_path` only
   if it is empty.
9. Set a missing `vm_in` to `in` and a missing `vm_out` to `out`.
   Preserve any existing VM streams.
10. If the VM is absent, pass `app->vm_rom_image_path` to
    `lexleo_vm_default_cfg()` and supply that configuration to
    `lexleo_vm_create_init()`. Preserve an existing VM.

# Failure

Initialization stops at the first failed step and returns the corresponding
status.

- `LEXLEO_APP_CR_STATUS_INPUT_INIT_ERROR` if input stream initialization
  fails.
- `LEXLEO_APP_CR_STATUS_OUTPUT_INIT_ERROR` if output stream initialization
  fails.
- `LEXLEO_APP_CR_STATUS_ERR_INIT_ERROR` if diagnostic stream initialization
  fails.
- `LEXLEO_APP_CR_STATUS_CONFIG_PATH_RESOLUTION_ERROR` if the platform
  cannot determine the configuration file path.
- `LEXLEO_APP_CR_STATUS_CONFIG_RESOLUTION_ERROR` if reading or parsing the
  configuration fails or a required default cannot be resolved. This can
  happen even when a handle path is already set.
- `LEXLEO_APP_CR_STATUS_LOGGER_PARENT_DIR_PREPARATION_ERROR` if preparation
  of the selected log file's parent directories fails.
- `LEXLEO_APP_CR_STATUS_LOGGER_STREAM_INIT_ERROR` if creation of the logger
  stream fails.
- `LEXLEO_APP_CR_STATUS_LOGGER_INIT_ERROR` if initialization of the logger
  or its backend fails.
- `LEXLEO_APP_CR_STATUS_STREAM_OWNER_OPAQUE_INIT_ERROR` if initialization
  of the stream factory or any stream creator fails.
- `LEXLEO_APP_CR_STATUS_VM_INIT_ERROR` if VM initialization fails. The
  application does not retry with a different ROM image.

## Cleanup

- Failure to close the configuration file or the ROM image file invokes
  `lexleo_panic()`. A panic bypasses the normal status return.
- On an error return, the caller still owns the handle and can destroy it.
  Previously injected resources and resources retained by completed steps
  remain attached.
- A failed factory or creator step destroys the factory and creators it
  created and resets their fields to `NULL`.
- The failing step releases other resources it acquired and did not retain
  or transfer to a retained resource.
- Earlier field assignments and filesystem changes may persist. In
  particular, opening a stream in `"wb"` mode can truncate a file before
  configuration resolution begins.

# Ownership

- Ownership of the application handle is not transferred.
- Runtime objects created and retained by this function are owned
  by the application, directly or through its owned resources.
- Previously injected resources retain their established ownership.
- When `vm_in == in` or `vm_out == out`, the corresponding VM stream
  field is a borrowed alias and introduces no additional ownership.
- Otherwise, a non-NULL `vm_in` or `vm_out` designates a distinct stream
  owned by the application.
- The VM borrows its streams, logger, and runtime operations.
- The handle owns both path buffers. VM initialization borrows the ROM
  image path. No ownership of either path passes to the VM.
- The runtime operations stored in the handle remain borrowed.
- The strings designated by `input_paths`, `input_dynamic_libraries`,
  and `output_path` are borrowed and must remain valid throughout
  their use by the application.
- The `cfg` structure itself is not retained.

# Notes

- This function does not replace existing resources to apply a different
  configuration.
- Input paths, dynamic-library paths, and the output path are stored
  but are not used by the current VM control action.
- This function prepares the requested action but does not execute it.
- It does not start the VM.
- It is safe to destroy the application after a failed call.

# See also

- @ref specifications_lexleo_app_platform_resolve_default_config_path
- @ref specifications_lexleo_app_resolve_cfg_file_info
- @ref specifications_lexleo_app_platform_ensure_parent_dir_exists
- @ref specifications_lexleo_app_destroy
