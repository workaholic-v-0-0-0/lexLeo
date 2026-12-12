@page specifications_fs_stream_try_read_byte fs_stream_try_read_byte() specifications

# Signature

~~~c
static stream_status_t fs_stream_try_read_byte(
    void *backend,
    uint8_t *out);
~~~

# Purpose

Attempt to read a single byte from the regular file wrapped by the
`fs_stream_t` designated by `backend`, without waiting for new input.

# Preconditions

- If `backend != NULL`, `backend` must designate a valid, fully initialized
  `fs_stream_t`.
- If `out != NULL`, `out` must point to a writable `uint8_t` object.
- The backend must contain valid borrowed OSAL file operations and own a
  valid open regular file.

# Invalid arguments

- `backend` must not be `NULL`.
- `out` must not be `NULL`.

# Success

For valid arguments:

- Delegates the read operation to `fs_stream_read()` with a requested
  byte count of `1`.
- If the delegated operation returns `1` and reports `STREAM_STATUS_OK`:
    - Stores the byte read in `*out`.
    - Returns `STREAM_STATUS_OK`.
- If the delegated operation reports `STREAM_STATUS_EOF`:
    - Returns `STREAM_STATUS_EOF`.
    - `*out` is unchanged.

# Failure

- For invalid arguments:
    - Returns `STREAM_STATUS_INVALID`.
    - Does not invoke `fs_stream_read()`.
    - If `out != NULL`, `*out` is unchanged.
- If the delegated operation reports a status other than
  `STREAM_STATUS_OK` or `STREAM_STATUS_EOF`:
    - Returns the status reported by the delegated operation.
    - `*out` is unchanged.
- If the delegated operation reports `STREAM_STATUS_OK` but returns a
  value other than `1`:
    - Returns `STREAM_STATUS_IO_ERROR`.
    - `*out` is unchanged.

# Ownership

- The `fs_stream_t` designated by `backend` is borrowed.
- `out` is borrowed for the duration of the call.
- No ownership is transferred.

# Notes

- This operation shares the current file position with `fs_stream_read()`.
- Reaching the end of a regular file produces `STREAM_STATUS_EOF` rather
  than `STREAM_STATUS_WOULD_BLOCK`.
- This operation does not wait for additional data to be appended to the
  file. However, the underlying synchronous file read may incur storage
  I/O latency.

# See also

- @ref specifications_stream_try_read_byte
- @ref specifications_fs_stream_read
- @ref specifications_osal_file_read
