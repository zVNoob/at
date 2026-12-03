---
title: at Compiler — Project Overview
tags: [entity, compiler, overview]
sourceRefs:
- src/main.cpp
- src/codegen_main.cpp
- WORKLOG.md
lastReviewed: 2026-12-04
---

# at Compiler — Project Overview

The `at` language compiler builds from source `.at` files to ELF objects/executables via LLVM 17.

## Language Design

- **No primitive type names**: `int`/`string`/`bool`/`decimal`/`void` are invalid as type annotations. All types come from `typeof(expr)` using backtick syntax: `` `42` ``, `` `"hello"` ``, `` `0` ``, `` `1` ``.
- **bool = int**: Boolean literals are `0`/`1`; truthiness is `!v.isZero()`.
- **Arbitrary-precision integers**: `BigInt` (base-2^32 little-endian magnitude + sign) for all integer values.
- **IDENTIFIER tokens** may contain whitespace/newlines.
- **Templates**: Compiler-inferred template parameters with RTTI pointers in `.rodata.rtti`.
- **Memory model**: Compiler-inferred escape analysis + runtime reference counting fallback.

## Compilation Pipeline

```
parseSource(input) → SemanticAnalyzer → CodeGen → LLVM IR → ELF .o → cc link → executable
```

1. **Lexer** (`src/lexer.cpp`): Hand-written, handles whitespace-in-IDENTIFIER.
2. **Parser** (`src/syntax.ast.y`, Bison): Generates `src/generated/ast_parser.cpp`.
3. **Semantic Analysis** (`src/semantic.cpp`): Two-pass (collect declarations, then check), type checking, `.$` desugaring, import symbol resolution.
4. **Codegen** (`src/codegen_lower.cpp`): LLVM IR emission, `.at.sigs` section, closure support.
5. **Linking** (`src/main.cpp`): `cc -no-pie -flto` for executables, `cc -shared` for shared libraries, links `src/at_runtime.cpp`.

## Build

- `make` — builds the `main` compiler executable
- `make test` — compiles and runs all `tests/*.cpp` against test objects (all 15 tests pass)
- `make clean` — removes `.build/` directory
- LLVM 17 required (`llvm-config-17`), plus `-lelf`

## Key Symbols

- `__at_last_value` — Global `i64` used for interpreter return value compatibility and module object pointer caching.
- `<modname>_main` — The only exported symbol per module in `.at.sigs`; module object struct fields are individual members.
- `at_malloc`/`at_free` — Runtime allocation (see [[entities/at_class]]).

## Related Wiki Pages

- [[entities/semantic_analyzer]] — Semantic analysis details
- [[entities/codegen_lower]] — Codegen details
- [[entities/main_compiler]] — Main entry point details
- [[concepts/import_system]] — Module import system
- [[concepts/at_sigs_format]] — `.at.sigs` binary format
