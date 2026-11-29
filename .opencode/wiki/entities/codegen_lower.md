---
title: CodeGenLower
tags: [codegen, lowering, llvm-ir, modname-main]
sourceRefs: [src/codegen_lower.cpp, src/codegen_lower.h]
lastReviewed: 2026-11-30
---

# CodeGenLower

AST-to-LLVM IR lowering class used by both the compiler (CodeGen path) and the interpreter (JIT path).

## Key Responsibilities

- Lowers AST statements to LLVM IR functions
- Emits `<modname>_main` for every module (main and non-main)
- For main module: also emits `main()` trampoline that calls imported module mains, then calls `<modname>_main` and returns its result
- Emits `.at.sigs` section during codegen (v5 packed format)
- `resetModuleState()` at start of `lower()` prevents state leakage between module compilations

## `<modname>_main` Emission

### Non-main module (imported `.at` file)
- Function named `<modname>_main` (e.g., `io_main`, `math_main`)
- Contains all top-level statements
- Returns `__at_last_value` or 0

### Main module
- `<modname>_main` function contains all top-level statements
- `main()` trampoline:
  1. Calls all imported `<modname>_main` functions (from `initFuncs`)
  2. Calls `<modname>_main`
  3. Returns the result of `<modname>_main`

## See Also

- [[concepts/modname_main]]
- [[entities/codegen_main]]
- [[entities/main]]
