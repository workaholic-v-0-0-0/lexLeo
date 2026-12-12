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
- If the backend wraps the standard input stream, input must have been
  successfully prepared.

# Invalid arguments

- `backend` must not be `NULL`.
- `out` must not be `NULL`.

# Success

For valid arguments, let `s = (stdio_stream_t *)backend`.

If `s->stdio == s->stdio_ops->get_stdin()`:

- Calls `s->stdio_ops->try_read_byte(out, s->stdio)` exactly once.
- If the underlying operation returns `OSAL_STDIO_STATUS_OK`:
    - Returns `STREAM_STATUS_OK`.
    - `*out` contains the byte read.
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
- Otherwise, if `s->stdio != s->stdio_ops->get_stdin()`:
    - Returns `STREAM_STATUS_IO_ERROR`.
    - Does not invoke `s->stdio_ops->try_read_byte()`.
    - `*out` is unchanged.
- Otherwise, if the underlying operation returns any other status:
    - Returns the corresponding status produced by
      `stream_map_osal_stdio_status()`.
    - `*out` is unchanged.

# See also

- @ref specifications_stream_try_read_byte
- @ref specifications_osal_stdio_try_read_byte
