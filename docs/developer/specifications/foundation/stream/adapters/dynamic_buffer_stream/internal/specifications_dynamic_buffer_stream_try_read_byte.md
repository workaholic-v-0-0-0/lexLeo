@page specifications_dynamic_buffer_stream_try_read_byte dynamic_buffer_stream_try_read_byte() specifications

# Signature

~~~c
static stream_status_t dynamic_buffer_stream_try_read_byte(
    void *backend,
    uint8_t *out);
~~~

# Purpose

Attempt to read a single byte from the dynamic buffer wrapped by the
`dynamic_buffer_stream_t` designated by `backend`, without waiting for
new input.

# Preconditions

- If `backend != NULL`, `backend` must designate a valid, fully initialized
  `dynamic_buffer_stream_t`.
- If `out != NULL`, `out` must point to a writable `uint8_t` object.

# Invalid arguments

- `backend` must not be `NULL`.
- `out` must not be `NULL`.

# Success

For valid arguments:

- Delegates the read operation to `dynamic_buffer_stream_read()` with a
  requested byte count of `1`.
- If a byte is available:
    - Stores the byte read in `*out`.
    - Advances the read position by one byte.
    - Returns `STREAM_STATUS_OK`.
- If the read position has reached the end of the buffer:
    - Returns `STREAM_STATUS_EOF`.
    - `*out` is unchanged.
    - The read position is unchanged.

# Failure

- For invalid arguments:
    - Returns `STREAM_STATUS_INVALID`.
    - Does not invoke `dynamic_buffer_stream_read()`.
    - If `out != NULL`, `*out` is unchanged.

# Ownership

- The `dynamic_buffer_stream_t` designated by `backend` is borrowed.
- `out` is borrowed for the duration of the call.
- No ownership is transferred.

# Notes

- This operation shares the current read position with
  `dynamic_buffer_stream_read()`.
- Reaching the end of the buffer produces `STREAM_STATUS_EOF` rather
  than `STREAM_STATUS_WOULD_BLOCK`.
- Additional bytes appended to the buffer after reaching the end of
  input may be read by subsequent calls.
- This operation does not allocate memory or perform external I/O.

# See also

- @ref specifications_stream_try_read_byte
- @ref specifications_dynamic_buffer_stream_read
