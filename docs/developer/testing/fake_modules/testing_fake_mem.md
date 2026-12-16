@page testing_fake_mem fake_mem

# Purpose

`fake_mem` is a fake backend for memory-dependent unit tests.

It allows tests to allocate memory from a deterministic arena, inject allocation
failures, reset fake state, and observe memory errors such as leaks, invalid
frees, and double frees.

# Usage

`fake_mem` is intended to be used by test fake providers that need
deterministic memory operations, for example an `osal_mem_ops_t` provider used
by tests.

# Reference

See @ref test_support_fake_mem "fake_mem reference".
