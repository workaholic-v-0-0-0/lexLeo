@page specifications_osal_stdio_restore_input osal_stdio_ops_t::restore_input specifications

# Signature

```c
osal_stdio_status_t (*restore_input)(OSAL_STDIO *stdio);
```

# Purpose

Ends prepared input operation and releases or restores the backend resources
and settings used for it.

# Preconditions

- `stdio` must be a valid standard input handle from a compatible backend.
- No public input operation may be running. The caller must serialize this
  operation with preparation and all input operations.
- No external reader may access the underlying input stream during restoration.

# Behavior

- If input is not prepared, returns `OSAL_STDIO_STATUS_OK` without further
  work.
- On POSIX, attempts to restore the descriptor flags saved by preparation.
  If the original mode was non-blocking, it remains non-blocking afterward.
- On Windows, requests worker shutdown, wakes it if necessary, attempts to
  cancel pending synchronous input and waits for worker termination.
- Once worker termination is confirmed, clears the C stream's error and EOF
  indicators and puts back any byte read by the worker but not yet consumed
  by a public input operation. It then closes the worker and event handles.
- May wait for worker termination. It never forcibly terminates a worker or
  frees state that a running worker may still access.

# Success

- Returns `OSAL_STDIO_STATUS_OK` and marks input as not prepared.
- Ordinary `read()` remains available. A new successful preparation is
  required before `try_read_byte()` can be used again.
- Repeated restoration after success returns `OSAL_STDIO_STATUS_OK`.

# Failure

- Reports a failure if descriptor flags cannot be restored, the worker cannot
  be confirmed stopped within the backend's wait budget or an unconsumed
  byte cannot be put back.
- Retains the state and resources needed for another restoration attempt.
  The caller must retry restoration before resuming input or preparing again.
- Once Windows restoration has begun, new input requests are rejected.
- Failure to close Windows handles after the worker has stopped invokes the
  project's panic policy.

# Ownership

- Ownership of `stdio` is not transferred. Restoration does not close standard
  input and does not undo bytes already delivered to the caller.
