---
title: io_module
tags: [stdlib, io, modname-main, lua-style]
sourceRefs: [std_modules/io/io.cpp, std_modules/io/io.h]
lastReviewed: 2026-11-30
---

# io Module (`std_modules/io/io.cpp`)

Standard I/O module for the `at` language. Follows Lua-style module pattern:
`io_main()` returns a pointer to an `io_module_t` struct containing function
pointers. Individual functions are not exported as separate `.at.sigs`
declarations — only `io_main` is exported.

## Exported Symbols

- **`io_main`** — Module entry point. Returns `int64_t` (pointer to `io_module_t`).
  Importers call `io_main()` to get the module object, then access functions
  through its fields (Lua module table pattern).
- `at_print_int(int64_t)`, `at_print_decimal(double)`, `at_print_str(const char*)` — Runtime print functions (ELF symbols, not in `.at.sigs`)
- `at_io_open`, `at_io_stream_vtable_ptr`, `at_io_stdin_stream`, etc. — Stream API (ELF symbols)

## Module Object (`io_module_t`)

```c
typedef struct {
    void (*println)(const char* s);
    void (*stdout_write)(const char* s);
    void (*stdout_flush)();
} io_module_t;
```

## `.at.sigs` Section

Contains only one FUNC decl:
- `io_main` — `func() -> int`, PUBLIC

Individual functions (`io_println`, `io_stdout_write`, `io_stdout_flush`) are
still present as ELF symbols for direct calls but are not declared in `.at.sigs`.

## Usage in `.at` Code

```at
io : 'std_modules/io/io.o';
io.println("Hello from io module!");
io.stdout.write("Direct stdout write\n");
io.stdout.flush();
io.println("Done");
```

## See Also

- [[concepts/modname_main]]
- [[concepts/atsigs_v5]]
