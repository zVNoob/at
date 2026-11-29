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

### AOT (compile mode)
1. Main module's `main()` trampoline calls all imported `<modname>_main` functions
2. Then calls `<basename>_main()` and returns its result
3. Imported `.o`/`.so` files must export `<modname>_main` — error if missing

### JIT (interpreter mode)
1. `Interpreter::run()` calls `callJitSymbol("main")`
2. `main()` trampoline calls imported mains, then `<modname>_main`
3. Returns the last value from `<modname>_main`

## `.at.sigs` Entry

Each module's `.at.sigs` section contains a FUNC decl for `<modname>_main`:
- Name: `<modname>_main`
- Type: `func() -> int`
- Visibility: PUBLIC

## Rules

1. Every imported `.at` module MUST define `<modname>_main`
2. Every imported `.o`/`.so` file MUST export `<modname>_main` (error at link time if not)
3. `.so`/FFI modules are handled by a dedicated FFI module (future work)
4. Circular imports are forbidden

## See Also

- [[entities/codegen_lower]]
- [[entities/main]]
- [[concepts/module_import]]
- [[concepts/linking]]
