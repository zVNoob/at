---
title: CodeGenLower — LLVM Code Generation
tags: [entity, codegen, llvm]
sourceRefs:
- src/codegen_lower.h
- src/codegen_lower.cpp
lastReviewed: 2026-12-04
---

# CodeGenLower — LLVM Code Generation

`src/codegen_lower.cpp` implements `CodeGenLower`, the LLVM-based code generator that lowers `at` AST to LLVM IR and emits ELF objects.

## Module Entry Points

- **Main module**: Emits `<modname>_main` (contains all top-level statements) and a `main()` trampoline that calls `<modname>_main` and returns. The `main()` trampoline does NOT call imported module mains — imports initialize on-demand.
- **Imported module**: Emits `<modname>_main` with an **init-once guard** (`<modname>_init_flag` i1 + `<modname>_init_cache` i64 globals). First call runs the module body and caches the module object pointer; subsequent calls return the cached pointer. Prevents double initialization in diamond import graphs.

## .at.sigs Emission

Uses `ATSigWriter` to emit a `.at.sigs` ELF section (private linkage, alignment 1) containing:
- All function/meta/class decls from `sigs_`
- Entry-point metadata: `main_name = <modname>_main`, `main_type_index` = its FUNC type index
- CLASS layout types with field info (compiler-generated layouts are placeholders: type index 0, field offsets zero)

## Closure Support (`emitClosure`)

**Call convention**: `fn_ptr(closure_ptr, user_args...) -> i64`, closure_ptr passed as first (hidden) arg.

**Closure struct layout** (allocated via `at_malloc`):
- Offset 0: `fn_ptr` (i64, ptrtoint of inner function)
- Offsets 1..N: captured values (i64 each)

**Capture-by-reference**: Captured variable addresses are stored in the closure struct. The inner function loads each captured address from its closure field offset (1-based) into an alloca, so the body can load/store normally.

## Template Meta Functions

Emitted as `<name>_meta` ELF symbols with ExternalLinkage. Type erasure via `*_meta` + RTTI + `.at.sigs`. Template parameters are index-only in v1 format (names synthesized as `T0`, `T1` in `binSigDeclToSymbol`).

## Related Wiki Pages

- [[concepts/init_once_guard]] — `<modname>_main` init-once pattern
- [[concepts/closure_support]] — Closure/currying support
- [[concepts/template_meta]] — Template meta functions
- [[concepts/class_layout]] — CLASS type layouts
- [[entities/sig_handler]] — `.at.sigs` emission
- [[entities/at_class]] — Runtime class representation
