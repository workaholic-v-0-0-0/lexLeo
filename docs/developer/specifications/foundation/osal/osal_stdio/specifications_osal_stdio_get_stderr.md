@page specifications_osal_stdio_get_stderr osal_stdio_ops_t::get_stderr specifications

# Signature

```c
OSAL_STDIO *(*get_stderr)(void);
```

# Purpose

Returns the default OSAL handle for the process standard error stream.

# Success

- Returns a non-NULL handle representing the process standard error stream.
- Repeated calls return the same handle, valid for the process lifetime.
- The handle supports `write()` and `flush()`.

# Failure

- This operation does not report failure.

# Ownership

- Ownership is not transferred. The caller must not destroy or modify the
  handle directly or close the underlying standard stream.
- Use the handle only with compatible operations.
