---
title: Interpreter
tags: [interpreter, jit, tree-walking]
sourceRefs: [src/interpreter.cpp, src/interpreter.h]
lastReviewed: 2026-11-30
---

# Interpreter

Tree-walking interpreter with LLVM ORC JIT support.

## JIT Path

`Interpreter::run()` compiles the AST to LLVM IR via `CodeGenLower::lower()` with `isMainModule=true`, adds it to the JIT, then calls `callJitSymbol("main")` to execute.

The `main()` symbol is now a trampoline that calls `<modname>_main` and returns its result — this ensures the interpreter gets the correct last value.

## Import Handling

Imported `.at` modules are compiled to IR and added to the JIT. Imported `.o`/`.so` files are loaded via FFI (`loadModuleFFI`).

## See Also

- [[entities/codegen_lower]]
- [[concepts/modname_main]]
