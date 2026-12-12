@page specifications_stream_try_read_byte stream_try_read_byte() specifications

# Signature

```c
stream_status_t stream_try_read_byte(stream_t *s, uint8_t *out);
```

# Purpose

Attempt to read a single byte from the stream `s` into `*out` without waiting
for new input.

# Preconditions

- If `s != NULL`, `s` must denote a valid `stream_t`.
- If `out != NULL`, `out` must point to a writable `uint8_t` object.

# Invalid arguments

- `s` must not be `NULL`.
- `out` must not be `NULL`.

# Success

For valid arguments:

- Delegates the operation to the backend bound to the stream.
- If the backend provides a byte:
    - Stores the byte in `*out`.
    - Returns `STREAM_STATUS_OK`.
- If the backend cannot provide a byte immediately and has not reported
  end of input or an error:
    - Returns `STREAM_STATUS_WOULD_BLOCK`.
    - `*out` is unchanged.
- If the backend reports end of input:
    - Returns `STREAM_STATUS_EOF`.
    - `*out` is unchanged.

# Failure

- For invalid arguments:
    - Returns `STREAM_STATUS_INVALID` without calling the backend.
    - If `out != NULL`, `*out` is unchanged.
- Otherwise, if the backend reports an error:
    - Returns the status produced by the backend.
    - `*out` is unchanged.
