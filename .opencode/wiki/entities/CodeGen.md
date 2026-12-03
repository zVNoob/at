---
title: Code Generator
tags: [compiler, code-generation, llvm]
sourceRefs: [src/codegen.cpp, src/codegen.h]
lastReviewed: 2026-10-25
---

# Code Generator

The code generator compiles AT language code into LLVM IR (Intermediate Representation) which can then be optimized and compiled to machine code.

## Architecture

The code generator is split across two files:

- **`src/codegen_main.cpp`** — `CodeGen` driver class. Orchestrates compilation: semantic analysis, codegen, object emission, and linking.
- **`src/codegen_lower.cpp`** — `CodeGenLower` class. Lowers AST to LLVM IR, emits `.at.sigs` section, handles closures, classes, and module entry points.

## Purpose

Transforms the AST into executable code using LLVM, enabling:
- High-performance compilation
- Platform-specific optimizations
- Integration with standard toolchains
- Generation of object files for linking

## Compilation Process

1. Parse source code into AST (`src/parser.cpp`, `src/syntax.ast.y`)
2. Perform semantic analysis (`src/semantic.cpp`)
3. Generate LLVM IR from AST (`src/codegen_lower.cpp`)
4. Emit `.at.sigs` section with type signatures (`src/sig_handler.cpp`)
5. Link via `cc` (`src/main.cpp`)

## Key Components

### Type Mapping
`CodeGenLower::llvmTypeForAst(const AstPtr& typeNode)` — Maps AT types to LLVM types.

### Expression Generation
`CodeGenLower::lowerExpr(const AstPtr& node)` — Generates LLVM IR for expressions.

### Statement Generation
`CodeGenLower::lowerStmt(const AstPtr& node)` — Generates IR for statements.

### Closure Support
`CodeGenLower::emitClosure(...)` — Emits closures with capture-by-reference. Call convention: `fn_ptr(closure_ptr, user_args...) -> i64`.

### Module Entry Points
- Main module: emits `<modname>_main` + `main()` trampoline
- Imported modules: emits `<modname>_main` with init-once guard

## Compilation Workflow

```cpp
at::CodeGen cg;
bool success = cg.compile(ast, "output.o");
```

Generates an executable object file that can be linked with other objects and libraries.

## See Also

- [[entities/codegen_lower]] — Detailed codegen documentation
- [[entities/main_compiler]] — Compiler entry point and linking
- [[entities/sig_handler]] — `.at.sigs` format and emission
- [[concepts/closure_support]] — Closure/currying support
- [[concepts/init_once_guard]] — `<modname>_main` init-once pattern