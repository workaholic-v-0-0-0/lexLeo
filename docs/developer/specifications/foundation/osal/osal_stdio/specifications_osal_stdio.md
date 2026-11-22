@page specifications_osal_stdio osal_stdio specifications

# Purpose

Provides injectable access to the process standard streams, element-based
reads and writes, single-byte input polling, output flushing, and input
preparation and restoration.

# Common contract

- Handles and operations must belong to compatible backends. In particular,
  a fake handle must not be passed to the default backend.
- The default backend supports input through `get_stdin()` and output
  through `get_stdout()` and `get_stderr()`.
- Handles and the default operations table remain owned by the backend.
  The caller must not free them or close their underlying standard streams.
- Preconditions are caller obligations. Assertions may diagnose violations;
  an invalid pointer is not guaranteed to produce a status code.
- `read()` and `write()` accept a NULL status pointer. In that case, the
  operation still runs normally, but its detailed status is discarded.
- Other operations that report a status return it directly.
- Error and EOF information is reported by the operation that encounters it.
  There are no separate `error`, `eof`, or `clear_error` operations.

# Status codes

| Status | Meaning |
| --- | --- |
| `OSAL_STDIO_STATUS_OK` | No failure or end-of-input condition was reported by the operation. |
| `OSAL_STDIO_STATUS_EOF` | A read encountered the end of input. |
| `OSAL_STDIO_STATUS_WOULD_BLOCK` | The operation cannot currently provide the requested result without waiting. |
| `OSAL_STDIO_STATUS_INVALID` | A checked argument or operation state is invalid. |
| `OSAL_STDIO_STATUS_IO_ERROR` | An I/O or backend service failed. |

A read may return complete elements together with EOF or an error. Callers
must consider both the returned count and the reported status. An error does
not roll back data already transferred.

# Concurrency and lifecycle

- The default backend does not support concurrent public operations on the
  same stream. The caller must serialize them.
- Obtain the standard handles before sharing them between threads.
- Prepare and restore input only when no public input operation is running.
- While input is prepared, no other code may read, reposition, reopen, or
  close the underlying standard input stream, or independently change its
  descriptor or input mode. Access through shared descriptor aliases must
  also be coordinated.
- A backend may use an internal worker. This does not make concurrent public
  calls supported.
- After a successful preparation, restore input before ending its use.
- If restoration fails, retain the input state and retry restoration before
  resuming input operations or preparing input again.

# Operations

- @subpage specifications_osal_stdio_default_ops
- @subpage specifications_osal_stdio_get_stdin
- @subpage specifications_osal_stdio_get_stdout
- @subpage specifications_osal_stdio_get_stderr
- @subpage specifications_osal_stdio_read
- @subpage specifications_osal_stdio_try_read_byte
- @subpage specifications_osal_stdio_write
- @subpage specifications_osal_stdio_flush
- @subpage specifications_osal_stdio_prepare_input
- @subpage specifications_osal_stdio_restore_input
