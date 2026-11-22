@page specifications_osal_stdio_flush osal_stdio_ops_t::flush specifications

# Signature

```c
osal_stdio_status_t (*flush)(OSAL_STDIO *stdio);
```

# Purpose

Flushes pending output for a standard output stream.

# Preconditions

- `stdio` must be a valid standard output or standard error handle from a
  compatible backend.
- Follow the module's concurrency contract.

# Behavior

- May block.
- Transfers pending buffered output to the underlying destination according
  to the backend behavior.

# Result

- Returns `OSAL_STDIO_STATUS_OK` on success, including when no output needs to
  be transferred.
- Returns the detected failure status otherwise.
- Does not roll back output already transferred.

# Ownership

- Ownership of `stdio` is not transferred. The stream is not closed.

# Notes

- Successful flushing does not guarantee durable storage on a physical device.
