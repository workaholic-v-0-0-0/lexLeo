@page specifications_osal_stdio_prepare_input osal_stdio_ops_t::prepare_input specifications

# Signature

```c
osal_stdio_status_t (*prepare_input)(OSAL_STDIO *stdio);
```

# Purpose

Prepares standard input for `try_read_byte()` while retaining support for
blocking `read()` calls.

# Preconditions

- `stdio` must be a valid standard input handle from a compatible backend.
- Input must not already be prepared. Repeated preparation without a
  successful restoration is a contract violation.
- No public input operation may be running. The caller must serialize
  preparation, restoration, and input operations.

# Behavior

- On POSIX, records the descriptor and its initial status flags, then enables
  `O_NONBLOCK` if necessary.
- On Windows, creates the events and worker needed for input requests. While
  prepared, both input operations obtain results through this worker.
- Does not change terminal or console line mode, or the C stream's text mode.
- Does not itself consume an input byte.

# Success

- Returns `OSAL_STDIO_STATUS_OK` and marks input as prepared.
- `try_read_byte()` may then be called; `read()` remains available.
- The caller must subsequently call `restore_input()`.

# Failure

- Returns a failure status without marking input as prepared.
- Resources acquired by an unsuccessful preparation are cleaned up before
  returning. The caller need not restore input after such a returned failure.
- If the Windows backend cannot release these partially created resources,
  it invokes the project's panic policy instead of returning normally.

# Ownership

- Ownership of `stdio` is not transferred. Backend resources are owned and
  managed by the backend.
