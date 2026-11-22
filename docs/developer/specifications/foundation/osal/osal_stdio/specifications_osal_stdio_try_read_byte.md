@page specifications_osal_stdio_try_read_byte osal_stdio_ops_t::try_read_byte specifications

# Signature

```c
osal_stdio_status_t (*try_read_byte)(uint8_t *out, OSAL_STDIO *stdio);
```

# Purpose

Attempts to obtain one input byte without waiting for new input to arrive.

# Preconditions

- `stdio` must be a valid standard input handle from a compatible backend.
- Input must have been successfully prepared and restoration must not have
  begun.
- `out` must designate writable storage for one byte.
- Follow the module's concurrency and lifecycle contract.

# Result

- `OSAL_STDIO_STATUS_OK`: stores one consumed input byte in `*out`.
- `OSAL_STDIO_STATUS_WOULD_BLOCK`: no byte can currently be returned; the
  caller may retry.
- `OSAL_STDIO_STATUS_EOF`: the end of input was encountered without returning a
  byte.
- `OSAL_STDIO_STATUS_INVALID` or `OSAL_STDIO_STATUS_IO_ERROR`: the backend
  detected an invalid state or a failure.
- The caller must use `*out` only when the returned status is
  `OSAL_STDIO_STATUS_OK`.

# Behavior and limits

- On Windows, may initiate one worker read. A pending request is retained
  across calls and may also be consumed by `read()`.
- `OSAL_STDIO_STATUS_WOULD_BLOCK` may mean that the worker has not published
  its result yet, even if input is already available in the underlying source.
- On POSIX, uses the input descriptor's non-blocking mode. A source that
  does not support non-blocking reads, such as a regular file, may still cause
  the call to wait for I/O.
- This operation provides no real-time or bounded-latency guarantee.
- It does not change console or terminal line-input behavior.

# Ownership

- Ownership of `out` and `stdio` is not transferred.
