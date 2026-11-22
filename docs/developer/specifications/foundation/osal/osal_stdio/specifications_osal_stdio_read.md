@page specifications_osal_stdio_read osal_stdio_ops_t::read specifications

# Signature

```c
size_t (*read)(
    void *ptr,
    size_t size,
    size_t nmemb,
    OSAL_STDIO *stdio,
    osal_stdio_status_t *st);
```

# Purpose

Reads up to `nmemb` elements of `size` bytes from standard input.

# Preconditions

- `stdio` must be a valid standard input handle from a compatible backend.
- `st` may be NULL; otherwise it must designate writable status storage.
- For a nonzero request, `ptr` must be non-NULL and, for a representable
  request size, designate at least `size * nmemb` writable bytes.
- Follow the module's concurrency and lifecycle contract.

# Behavior

- May wait for input. Preparation is not required for this operation.
- If `size == 0` or `nmemb == 0`, returns `0`, reports `OSAL_STDIO_STATUS_OK`
  when `st` is non-NULL, and performs no input operation. `ptr` may then be
  NULL.
- Rejects a nonzero request for which `size * nmemb` exceeds `SIZE_MAX`:
  returns `0` and reports `OSAL_STDIO_STATUS_INVALID`, without consuming input.
- Reports the status of this operation, rather than a previous stream error.
- On POSIX, temporarily disables `O_NONBLOCK` if necessary and attempts to
  restore the previous descriptor flags before returning, even after EOF or
  a read error. This also applies when input has not been prepared.
- On Windows, reads directly from the C stream when input is not prepared.
  When input is prepared, consumes results from the input worker, including
  any request already pending from `try_read_byte()`.

# Result

- Returns the number of complete elements read, between `0` and `nmemb`.
- Stores the bytes read in `ptr` and consumes them from the input stream.
- When `st` is non-NULL, reports `OSAL_STDIO_STATUS_OK`,
  `OSAL_STDIO_STATUS_EOF` or the detected failure status.
- EOF or a failure may accompany a nonzero return value.
- An incomplete final element may have been consumed and partially stored
  without being included in the return value. Use `size == 1` for byte counts.
- A failure to restore the previous POSIX descriptor flags reports
  `OSAL_STDIO_STATUS_IO_ERROR`, preserving the number of elements already read.

# Ownership

- Ownership of the handle, buffer, and optional status storage is not
  transferred.
