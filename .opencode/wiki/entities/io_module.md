---
title: io_module
tags: [stdlib, io, modname-main]
sourceRefs: [std_modules/io/io.cpp, std_modules/io/io.h]
lastReviewed: 2026-11-30
---

# io Module (`std_modules/io/io.cpp`)

Standard I/O module for the `at` language. Exports stream operations and print functions.

## Exported Symbols

- `io_main` — Module entry point (no-op, returns 0). Required by `<modname>_main` import mechanism.
- `io_println(const char* s)` — Print string with newline
- `io_stdout_write(const char* s)` — Write string to stdout
- `io_stdout_flush()` — Flush stdout
- `at_print_int(int64_t)`, `at_print_decimal(double)`, `at_print_str(const char*)` — Runtime print functions
- `at_io_open`, `at_io_stream_vtable_ptr`, `at_io_stdin_stream`, etc. — Stream API

## `.at.sigs` Section

Contains FUNC declarations for all exported functions including `io_main` (returns int, no params).

## See Also

- [[concepts/modname_main]]
- [[concepts/atsigs_v5]]
