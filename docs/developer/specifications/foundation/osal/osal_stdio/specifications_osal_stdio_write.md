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

Writes data from a caller-provided buffer to an OSAL standard I/O stream and
reports the status of this operation.

# Preconditions

- `ptr != NULL`, including for a zero-length request.
- `stdio` must designate a valid standard I/O handle supporting output.
- `st != NULL` and must point to writable status storage.
- For a nonzero request, `ptr` must designate a readable buffer large
  enough to supply `nmemb` elements of `size` bytes each.

# Behavior

- Clears the underlying stream's previous error and end-of-file indicators
  before attempting the write.
- Reports errors encountered during this operation through `*st`.
- May block.

# Success

- Sets `*st` to `OSAL_STDIO_STATUS_OK`.
- Returns the number of complete elements written.
- Writes at most `nmemb` elements of `size` bytes each.
- Reads the bytes to write from `ptr`.
- If `size == 0` or `nmemb == 0`, writes nothing and returns `0`.

# Failure

- Sets `*st` to the status corresponding to the detected error.
- Returns the number of complete elements written, which may be zero.

# Ownership

- Ownership of `ptr` is not transferred.
- Ownership of `stdio` is not transferred.
