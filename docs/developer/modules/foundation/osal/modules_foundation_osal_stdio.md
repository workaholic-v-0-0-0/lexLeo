@page modules_foundation_osal_stdio osal_stdio

# Purpose

The `osal_stdio` module provides portable low-level standard I/O services
through an injectable `osal_stdio_ops_t` operations table.

It keeps the concrete stream handles and platform-specific implementation
private to the module.

The module is designed to:

- provide injectable access to standard input, output, and error streams;
- support element-based reads and writes, single-byte input polling,
  and output flushing;
- report operation results through portable status codes;
- manage the preparation and restoration required for input polling;
- allow standard I/O dependencies to be replaced by test doubles.

# Public API

- @ref osal_stdio_api "osal_stdio API"

# Architectural role

The `osal_stdio` module belongs to the Operating System Abstraction Layer.

It isolates standard I/O access and platform-specific input mechanisms behind
a common contract. Higher-level modules receive an operations table and use
opaque stream handles without depending on the concrete backend.

# Main concepts

## Default operations table

The entry point of the module is:

- `osal_stdio_default_ops()`

The returned table provides:

- `get_stdin()`
- `get_stdout()`
- `get_stderr()`
- `read()`
- `try_read_byte()`
- `write()`
- `flush()`
- `prepare_input()`
- `restore_input()`

## Opaque standard I/O handles

Standard streams are represented by opaque `OSAL_STDIO` handles.

Callers use these handles through a compatible `osal_stdio_ops_t` table.
The backend retains ownership of its handles and the default operations table.

## Operation statuses

Operations report their outcome using `osal_stdio_status_t`:

- `OSAL_STDIO_STATUS_OK`
- `OSAL_STDIO_STATUS_EOF`
- `OSAL_STDIO_STATUS_WOULD_BLOCK`
- `OSAL_STDIO_STATUS_INVALID`
- `OSAL_STDIO_STATUS_IO_ERROR`

`read()` and `write()` return the number of complete elements transferred
and accept an optional status output parameter. Other operations that report
a status return it directly.

Error and end-of-input conditions are reported by the operation that encounters
them; there are no separate error-state or EOF query operations.

## Input preparation and restoration

Ordinary `read()` calls do not require input preparation.

Before using `try_read_byte()`, the caller must successfully prepare input
with `prepare_input()`. Once prepared, input remains usable through both
`read()` and `try_read_byte()`.

The default backends implement preparation differently:

- POSIX saves the input descriptor flags and enables `O_NONBLOCK`.
- Windows creates a worker that performs input reads on demand and publishes
  their results.

`restore_input()` ends prepared input operation by restoring settings or
stopping the worker and releasing its resources.

## Input polling

`try_read_byte()` attempts to provide one byte without waiting for new input.
It returns `OSAL_STDIO_STATUS_WOULD_BLOCK` when no result can currently be
provided.

This operation does not guarantee bounded execution time. In particular,
the POSIX backend may still wait for I/O when the input source does not
support non-blocking reads, such as a regular file.

## Concurrency

The caller must serialize public operations on the same stream and perform
input preparation and restoration without a public input operation running.

An internal backend worker does not make concurrent public calls supported.
The complete lifecycle and concurrency requirements are defined in the
module specifications.

# Related modules

This module belongs to the OSAL layer and is consumed by higher-level modules
requiring injectable standard I/O services.

See:

- @ref osal_family_group "OSAL family"

# See also

- @ref specifications_osal_stdio "osal_stdio specifications"
- @ref osal_stdio_unit_tests "osal_stdio unit tests"
