@page specifications_osal_stdio_flush osal_stdio_ops_t::flush specifications

# Signature

```c
osal_stdio_status_t (*flush)(OSAL_STDIO *stdio);
```

# Purpose

Flushes pending output for an OSAL standard I/O stream and reports
the status of this operation.

# Preconditions

- `stdio` must designate a valid standard I/O handle supporting output.

# Behavior

- May block.

# Success

- Returns `OSAL_STDIO_STATUS_OK`.
- Transfers pending buffered output to the underlying destination
  according to the backend behavior.
- Succeeds if no output is pending.

# Failure

- Returns the status corresponding to the detected error.
- Does not roll back output already transferred.

# Ownership

- Ownership of `stdio` is not transferred.

# Notes

- Successful flushing does not guarantee durable storage on a physical device.
- This operation does not close the stream.
