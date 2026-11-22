@page specifications_osal_stdio_default_ops osal_stdio_default_ops() specifications

# Signature

```c
const osal_stdio_ops_t *osal_stdio_default_ops(void);
```

# Purpose

Returns the default injectable OSAL standard I/O operations table.

# Success

- Returns a non-NULL pointer to a table with non-NULL function pointers for
  `get_stdin`, `get_stdout`, `get_stderr`, `read`, `try_read_byte`, `write`,
  `flush`, `prepare_input`, and `restore_input`.
- The table has static storage duration and remains valid for the process
  lifetime. Repeated calls return the same table.
- Obtaining this table does not prepare input.

# Failure

- This operation does not report failure.

# Ownership

- Ownership is not transferred. The caller must not destroy or modify the
  returned table.
