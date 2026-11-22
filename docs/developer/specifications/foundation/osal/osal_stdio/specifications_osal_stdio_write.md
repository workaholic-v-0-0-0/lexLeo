@page specifications_osal_stdio_write osal_stdio_ops_t::write specifications

# Signature

```c
size_t (*write)(
    const void *ptr,
    size_t size,
    size_t nmemb,
    OSAL_STDIO *stdio,
    osal_stdio_status_t *st);
```

# Purpose

Writes up to `nmemb` elements of `size` bytes to a standard output stream.

# Preconditions

- `stdio` must be a valid standard output or standard error handle from a
  compatible backend.
- `ptr` must be non-NULL, including for a zero-length request.
- For a nonzero request, `size * nmemb` must be representable as `size_t`,
  and `ptr` must designate at least that many readable bytes.
- `st` may be NULL; otherwise it must designate writable status storage.
- Follow the module's concurrency contract.

# Behavior

- May block.
- Clears the underlying stream's previous error and EOF indicators before
  attempting the write and reports the status of this operation.
- If `size == 0` or `nmemb == 0`, writes nothing, returns `0`, and reports
  `OSAL_STDIO_STATUS_OK` when `st` is non-NULL.
- Output may remain buffered until a later flush.

# Result

- Returns the number of complete elements written, between `0` and `nmemb`.
- When `st` is non-NULL, reports `OK` or the detected failure status.
- On failure, preserves the count of complete elements already written.
  Output already transferred is not rolled back.
- The return value counts elements, not bytes, unless `size == 1`.

# Ownership

- Ownership of the handle, buffer, and optional status storage is not
  transferred.
