---
title: io_module — std I/O Standard Module
tags: [entity, std-module, io]
sourceRefs:
- std_modules/io/io.cpp
- std_modules/io/io.h
lastReviewed: 2026-12-04
---

# io_module — std I/O Standard Module

`std_modules/io/io.cpp` implements the `io` standard module as an `at` CLASS type with an `io_main()` entry point.

## Module Object

The `io_module` class (declared via `AT_CLASS`) wraps:
- `type_id` — FNV-1a hash of "io_module"
- Function pointers for `println`, `write`, `flush`

## Entry Point

`io_main()` — The only exported symbol in `io.o`'s `.at.sigs` section. Returns the module object pointer (cached via init-once guard).

## Functions

- `io_println`, `io_stdout_write`, `io_stdout_flush` — Take `void* self` as first arg (the module object pointer).
- `at_io_stream` — Opaque handle type for file streams.
- `at_io_stream_vtable` — Vtable with destroy/name/read/write/close/flush.
- `at_io_open(path, mode)` — Opens a file stream.
- `at_io_stdin_stream()` / `at_io_stdout_stream()` / `at_io_stderr_stream()` — Standard stream handles.

## .at.sigs

Emits `io_module` CLASS type + `io_main` decl using `ATSigRegistry` + `emit_atsig_section` (v1 format).

## Related Wiki Pages

- [[entities/at_class]] — AT_CLASS macro and at_object
- [[entities/sig_handler]] — `.at.sigs` emission
- [[entities/codegen_lower]] — Module descriptor creation for imported modules
- [[tests/io_test.at]] — End-to-end test using `.$` syntax
