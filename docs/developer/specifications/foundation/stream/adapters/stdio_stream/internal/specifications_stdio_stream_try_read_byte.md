@page specifications_stdio_stream_try_read_byte stdio_stream_try_read_byte() specifications

# Signature

```c
static stream_status_t stdio_stream_try_read_byte(
    void *backend,
    uint8_t *out);
```

# Purpose

Attempt to read a single byte from the standard input stream without
waiting for new input.

# Preconditions

- If `backend != NULL`, `backend` must denote a valid, fully initialized
  `stdio_stream_t`.
- If `out != NULL`, `out` must point to a writable `uint8_t` object.
- When the backend wraps the standard input stream, input must have been
  successfully prepared.

# Invalid arguments

- `backend` must not be `NULL`.
- `out` must not be `NULL`.

# Success

For valid arguments and a backend wrapping the standard input stream:

- Delegates the operation to `osal_stdio_ops_t::try_read_byte()`.
- If the underlying operation returns `OSAL_STDIO_STATUS_OK`:
    - Stores the byte read in `*out`.
    - Returns `STREAM_STATUS_OK`.
- If the underlying operation returns `OSAL_STDIO_STATUS_WOULD_BLOCK`:
    - Returns `STREAM_STATUS_WOULD_BLOCK`.
    - `*out` is unchanged.
- If the underlying operation returns `OSAL_STDIO_STATUS_EOF`:
    - Returns `STREAM_STATUS_EOF`.
    - `*out` is unchanged.

# Failure

- For invalid arguments:
    - Returns `STREAM_STATUS_INVALID`.
    - Does not invoke any OSAL operation.
    - If `out != NULL`, `*out` is unchanged.
- If the backend does not wrap the standard input stream:
    - Returns `STREAM_STATUS_IO_ERROR`.
    - Does not invoke `osal_stdio_ops_t::try_read_byte()`.
    - `*out` is unchanged.
- Otherwise, if the underlying operation reports an error:
    - Returns the corresponding `stream_status_t` value.
    - `*out` is unchanged.

# See also

- @ref specifications_stream_try_read_byte
- @ref specifications_osal_stdio_try_read_byte
