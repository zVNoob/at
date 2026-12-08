---
title: Interpreter
tags: [interpreter, jit, tree-walking]
sourceRefs: [src/interpreter.cpp, src/interpreter.h]
lastReviewed: 2026-12-08
---

# Interpreter

Tree-walking interpreter with LLVM ORC JIT support.

## JIT Path

`Interpreter::run()` compiles the AST to LLVM IR via `CodeGenLower::lower()` with `isMainModule=true`, adds it to the JIT, then calls `callJitSymbol("main")` to execute.

The `main()` symbol is now a trampoline that calls `<modname>_main` and returns its result — this ensures the interpreter gets the correct last value.

## Import Handling

Imported `.at` modules are compiled to IR and added to the JIT. Imported `.o`/`.so` files are loaded via FFI (`loadModuleFFI`).

## JIT Symbol Registration: at_malloc

Closure creation allocates boxed capture cells via `at_malloc`. `DynamicLibrarySearchGenerator` cannot find `at_malloc` because it's not exported dynamically from the main binary. Fix:

- `Makefile` adds `-rdynamic` to `LDFLAGS` (exports all symbols from the main binary).
- Test binaries link with `$(LDFLAGS)` so JIT-compiled code can resolve `at_malloc`.
- Without this, closure creation fails with "Symbols not found: [ at_malloc ]".

## See Also

- [[entities/codegen_lower]]
- [[concepts/modname_main]]
- [[concepts/closure_support]]
