@page specifications_osal_stdio_get_stdout osal_stdio_ops_t::get_stdout specifications

# Signature

```c
OSAL_STDIO *(*get_stdout)(void);
```

# Purpose

Returns the default OSAL handle for the process standard output stream.

# Success

- Returns a non-NULL handle representing the process standard output stream.
- Repeated calls return the same handle, valid for the process lifetime.
- The handle supports `write()` and `flush()`.

# Failure

- This operation does not report failure.

# Ownership

- Ownership is not transferred. The caller must not destroy or modify the
  handle directly or close the underlying standard stream.
- Use the handle only with compatible operations.
