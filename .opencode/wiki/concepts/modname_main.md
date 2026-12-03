---
title: modname_main Convention
tags: [modname-main, importing, lua-style, codegen]
sourceRefs: [src/codegen_lower.cpp, src/codegen_main.cpp, src/main.cpp]
lastReviewed: 2026-11-30
---

# `<modname>_main` Convention

Every `.at` module compiles its top-level code into a function named `<modname>_main`, where `<modname>` is derived from the input file path (strip directory and extension).

## Rationale

Enables Lua-style module importing: `import 'foo.at'` executes `foo`'s top-level code via `foo_main()`.

## Symbol Names

| Module file | `<modname>_main` symbol |
|-------------|------------------------|
| `tests/io_test.at` | `io_test_main` |
| `std_modules/io/io.at` | `io_main` |
| `std_modules/math/math.at` | `math_main` |

## Execution Flow

### AOT (compile mode) — Current Behavior
1. Main module's `main()` trampoline calls `<modname>_main()` and returns its result.
2. `main()` does **NOT** call imported `<modname>_main` functions (initFuncs loop removed to prevent double initialization).
3. Imported modules initialize **on-demand** via variable declarations that call `<modname>_main()` to obtain the module object.
4. Imported `.o`/`.so` files must export `<modname>_main` — error if missing.
5. Each imported `<modname>_main` uses an **init-once guard** (`<modname>_init_flag` + `<modname>_init_cache`) to prevent re-execution.

### JIT (interpreter mode)
1. `Interpreter::run()` calls `callJitSymbol("main")`.
2. `main()` trampoline calls `<modname>_main` and returns its result.
3. Returns the last value from `<modname>_main`.

## `.at.sigs` Entry

Each module's `.at.sigs` section contains a FUNC decl for `<modname>_main`:
- Name: `<modname>_main`
- Type: `func() -> int`
- Visibility: PUBLIC

Only `<modname>_main` is declared in `.at.sigs`. Individual module functions
are accessed through the module object returned by `<modname>_main` (Lua-style
module table pattern).

## Module Object Pattern

`<modname>_main` returns a pointer to a module struct containing function
pointers. For example, `io_main()` returns `io_module_t*`:

```c
typedef struct {
    void (*println)(const char* s);
    void (*stdout_write)(const char* s);
    void (*stdout_flush)();
} io_module_t;
```

When importing via `io : 'std_modules/io/io.o';`, codegen now calls `io_main()`
and stores its return value (the module object pointer) into the `io` variable,
rather than storing the address of `io_main` itself. This makes `io` hold the
module object, as expected by the Lua-style module table pattern and `.$` syntax.

## Member Access

`.at` code uses dot notation to access module functions:
```at
io : 'std_modules/io/io.o';
io.println("Hello!");
io.stdout.write("Direct\n");
io.stdout.flush();
```

The codegen resolves `io.println(...)` to external symbol `io_println`,
`io.stdout.write(...)` to `io_stdout_write`, etc.

The `.$` syntax desugars `io.$println("hello")` to `io.println(io, "hello")`,
passing the module object as `self`.

## Rules

1. Every imported `.at` module MUST define `<modname>_main`
2. Every imported `.o`/`.so` file MUST export `<modname>_main` (error at link time if not)
3. `.so`/FFI modules are handled by a dedicated FFI module (future work)
4. Circular imports are forbidden

## See Also

- [[entities/codegen_lower]] — Codegen details including init-once guard
- [[entities/main_compiler]] — Main entry point and import scanning
- [[concepts/init_once_guard]] — `<modname>_main` init-once pattern
- [[concepts/module_import]] — Module import system
- [[concepts/linking]] — Build and linking configuration
