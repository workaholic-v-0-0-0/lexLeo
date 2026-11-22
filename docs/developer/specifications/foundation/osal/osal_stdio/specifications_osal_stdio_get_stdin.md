@page specifications_osal_stdio_get_stdin osal_stdio_ops_t::get_stdin specifications

# Signature

```c
OSAL_STDIO *(*get_stdin)(void);
```

# Purpose

Returns the default OSAL handle for the process standard input stream.

# Success

- Returns a non-NULL handle representing the process standard input stream.
- Repeated calls return the same handle, valid for the process lifetime.
- Obtaining the handle does not prepare input. `read()` may be used
  without preparation; `try_read_byte()` requires preparation.

# Failure

- This operation does not report failure.

# Ownership

- Ownership is not transferred. The caller must not destroy or modify the
  handle directly or close the underlying standard stream.
- Use the handle only with compatible operations.
