@page specifications_stream_destroy stream_destroy() specifications

# Signature

~~~c
void stream_destroy(stream_t **s);
~~~

# Purpose

Destroy a previously created public `stream_t` handle of the `stream` port
and release its owned backend, if any.

# Preconditions

- If `s != NULL`, `s` must point to a writable `stream_t *`.
- If `s != NULL` and `*s != NULL`, `*s` must designate a valid `stream_t`
  owned by the caller.

# Success

- If `s == NULL`, the function does nothing.
- If `s != NULL` and `*s == NULL`, the function does nothing.
- Otherwise:
    - If a backend is bound, delegates backend cleanup to the stream vtable
      `close` callback.
    - Releases the public `stream_t` handle.
    - Stores `NULL` in `*s`.

# Failure

- If the backend `close` callback returns a status other than
  `STREAM_STATUS_OK`, the function calls `lexleo_panic()` before releasing
  the public handle or setting `*s` to `NULL`.
- No failure status is reported to the caller.
- The function does not return on backend cleanup failure.

# Ownership

- Upon successful destruction, the public handle and its bound backend,
  if any, are released.
- No ownership of borrowed dependencies is transferred to this function.

# Notes

- `stream_destroy()` is the matching destructor for handles created by
  `stream_create()` or `stream_create_init()`.
- Backend cleanup failures are treated as fatal errors.
