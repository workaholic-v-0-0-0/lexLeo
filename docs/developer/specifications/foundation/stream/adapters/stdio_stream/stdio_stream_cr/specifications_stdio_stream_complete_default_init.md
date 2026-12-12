@page specifications_stdio_stream_complete_default_init stdio_stream_complete_default_init() specifications

# Signature

~~~c
stdio_stream_status_t stdio_stream_complete_default_init(
    stdio_stream_t *stdio_stream,
    const stdio_stream_cfg_t *cfg,
    const stream_standard_stream_creator_args_t *args);
~~~

# Purpose

Complete the initialization of a `stdio_stream_t` backend by resolving and
attaching its internal borrowed standard stream dependency and preparing
standard input when applicable.

# Preconditions

- `stdio_stream` must designate a valid `stdio_stream_t` previously created by
  `stdio_stream_create()`.
- `cfg` must point to a valid `stdio_stream_cfg_t`.
- `args` must point to a valid `stream_standard_stream_creator_args_t`.
- `stdio_stream` must contain valid external borrowed standard I/O operations.
- The standard I/O operations table must provide valid `get_stdin()`,
  `get_stdout()`, `get_stderr()`, `prepare_input()`, and `restore_input()`
  operations.
- `args->kind` must be one of:
    - `STREAM_STANDARD_STREAM_KIND_STDIN`
    - `STREAM_STANDARD_STREAM_KIND_STDOUT`
    - `STREAM_STANDARD_STREAM_KIND_STDERR`
- If standard input must be prepared, the preconditions of
  @ref specifications_osal_stdio_prepare_input must be satisfied.

# Invalid arguments

- None.

# Success

- Returns `STDIO_STREAM_STATUS_OK`.
- If the wrapped standard stream is already non-`NULL`, leaves it unchanged
  and does not invoke any standard I/O operation.
- Otherwise:
    - Resolves the requested standard stream from `args->kind` through
      the backend's external borrowed standard I/O operations.
    - If `args->kind == STREAM_STANDARD_STREAM_KIND_STDIN`, successfully
      prepares standard input through `prepare_input()`.
    - Attaches the resolved standard stream to the backend as an internal
      borrowed dependency.
- Leaves the backend's external borrowed dependencies unchanged.

# Failure

- If `prepare_input()` returns a status other than `OSAL_STDIO_STATUS_OK`:
    - Returns `STDIO_STREAM_STATUS_IO_ERROR`.
    - Leaves the wrapped standard stream set to `NULL`.
    - Leaves the backend's external borrowed dependencies unchanged.
    - Does not call `restore_input()`.
    - Leaves the backend available for another initialization attempt or
      destruction.

# Ownership

- `stdio_stream` remains owned by the caller.
- `cfg` and `args` are borrowed for the duration of the call.
- The standard stream attached to the backend is borrowed.
- Ownership of `stdin`, `stdout`, or `stderr` is not transferred to the
  `stdio_stream_t`.
- Successful preparation of standard input makes the backend responsible
  for restoring it through `restore_input()` when closed.

# Notes

- This operation completes the backend state not initialized from the external
  borrowed dependencies supplied through `stdio_stream_env_t`.
- If a standard stream has already been injected into the backend, this
  operation preserves it and performs no additional preparation.
- Cleanup following a failed input preparation is the responsibility of
  the underlying OSAL standard I/O backend.
- `cfg` currently carries no effective configuration for this initialization
  step.

# See also

- @ref specifications_osal_stdio_prepare_input
- @ref specifications_osal_stdio_restore_input
- @ref specifications_stdio_stream_close
