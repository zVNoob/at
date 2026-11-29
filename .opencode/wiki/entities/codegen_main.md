---
title: CodeGen
tags: [codegen, compiler, object-file]
sourceRefs: [src/codegen_main.cpp, src/codegen.h]
lastReviewed: 2026-11-30
---

# CodeGen

High-level code generation entry point. Wraps CodeGenLower and handles LLVM target machine setup and object file emission.

## Key Change

`compile()` now accepts a `moduleName` parameter (default `"at_module"`) which is passed to `CodeGenLower` via `LowerConfig.moduleName`. This determines the `<modname>_main` symbol name.

When `lower_` already exists (reused across compilations), `resetModuleState()` is called before lowering to prevent state leakage.

## See Also

- [[entities/codegen_lower]]
- [[entities/main]]
