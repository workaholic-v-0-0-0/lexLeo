@page specifications_stdio_stream_close stdio_stream_close() specifications

# Signature

~~~c
static stream_status_t stdio_stream_close(void *backend);
~~~

# Purpose

Restore standard input when applicable and release the `stdio_stream_t`
backend without closing the underlying standard stream.

# Preconditions

- If `backend != NULL`, `backend` must designate a valid `stdio_stream_t`,
  possibly partially initialized.
- The backend must contain valid external borrowed memory and standard I/O
  operations.
- If the wrapped standard stream is standard input, the preconditions of
  @ref specifications_osal_stdio_restore_input must be satisfied.

# Invalid arguments

- `backend` must not be `NULL`.

# Success

- Returns `STREAM_STATUS_OK`.
- If the wrapped standard stream is non-`NULL` and corresponds to standard
  input, successfully restores it through `restore_input()`.
- Otherwise, does not invoke `restore_input()`.
- Releases the backend handle through its external borrowed memory operations.

# Failure

- For invalid arguments:
    - Returns `STREAM_STATUS_INVALID`.
- If `restore_input()` returns a status other than `OSAL_STDIO_STATUS_OK`:
    - Returns `STREAM_STATUS_IO_ERROR`.
    - Does not release the backend handle.

# Ownership

- On success, the backend handle is destroyed and must no longer be accessed.
- The underlying standard stream remains owned by the standard I/O backend.
- External borrowed dependencies are neither destroyed nor released.

# Notes

- This operation supports cleanup following an incomplete initialization.
- This operation never closes `stdin`, `stdout`, or `stderr`.
- The caller is responsible for handling closure failures according to the
  project's panic policy.

# See also

- @ref specifications_stdio_stream_complete_default_init
- @ref specifications_osal_stdio_restore_input
- @ref specifications_stream_destroy
