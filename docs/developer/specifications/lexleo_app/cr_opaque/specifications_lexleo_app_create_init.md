@page specifications_lexleo_app_create_init lexleo_app_create_init() specifications

# Signature

```c
bool lexleo_app_create_init(
    lexleo_app_t **out,
    const lexleo_app_cfg_t *cfg
);
```

# Purpose

Act as the LexLeo application Composition Root by creating and fully
initializing the application using `cfg` and the default runtime
environment.

The currently supported action is `LEXLEO_APP_ACTION_CONTROL_VM`.

# Preconditions

- `out != NULL`.
- `*out` does not need to be initialized before the call.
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

- Returns `true`.
- Stores a valid, fully initialized `lexleo_app_t` handle in `*out`.
- Uses the default memory, standard I/O, file, string, and time operations.
- Copies the requested action and the pointers in `input_paths`,
  `input_dynamic_libraries` and `output_path`. The strings remain borrowed.
- Creates the input, output and error streams according to `cfg`.
  Standard streams select stdin, stdout and stderr, respectively.
- Determines the configuration file path and resolves the log file and
  VM ROM image paths. Each missing or empty setting uses its own platform
  default. A missing file selects both defaults.
- Stores both resolved paths in the application handle.
- Prepares the log file's parent directories and opens the log stream in
  `"ab"` mode. The logger borrows this stream.
- Creates the stream owner container, stream factory and stream creators.
- Sets `vm_in` to `in` and `vm_out` to `out` as borrowed aliases.
- Supplies the selected ROM image path to VM initialization. The VM borrows
  the streams, logger and runtime operations.
- Satisfies the success guarantees of
  `lexleo_app_complete_default_init()`.

# Failure

- Returns `false` if allocation or initialization fails. This includes
  failure to determine the configuration file path, resolve the settings,
  prepare the log directory, initialize the logger or initialize the VM.
- On a `false` return, releases the resources acquired for the application,
  leaves `*out` unchanged and transfers no partially initialized handle.
- If closing the configuration file or the ROM image file fails,
  `lexleo_panic()` is invoked. A stream backend close failure during
  cleanup also triggers `lexleo_panic()`.

# Ownership

- The created application handle is owned by the caller.
- The handle must later be destroyed by `lexleo_app_destroy()`.
- Runtime objects created for the application are owned by the application,
  directly or through its owned resources.
- The `vm_in` and `vm_out` aliases introduce no additional ownership.
- The default runtime operations are borrowed.
- The strings designated by `input_paths`, `input_dynamic_libraries`,
  and `output_path` are borrowed and must remain valid throughout
  their use by the application.
- The handle owns the storage for `log_path` and `vm_rom_image_path`.
  VM initialization borrows the ROM image path.
- Ownership of `cfg` is not transferred.
- The `cfg` structure itself is not retained.

# Notes

- Combines application creation and default initialization in one call.
- Detailed internal status codes are not exposed through this function.
- Input paths, dynamic-library paths, and the output path are stored
  but are not used by the current VM control action.
- This function does not execute the requested action or start the VM.
- Cleanup leaves earlier file creation, truncation and directory creation
  in effect. Output streams may have opened before configuration failed.

# See also

- @ref specifications_lexleo_app_complete_default_init
- @ref specifications_lexleo_app_resolve_cfg_file_info
- @ref specifications_lexleo_app_destroy
