---
title: CodeGenLower Statement Lowering
tags: [entity, codegen, llvm, statements]
sourceRefs:
- src/codegen_lower_stmt.cpp
- src/codegen_lower.h
lastReviewed: 2026-12-05
---

# CodeGenLower Statement Lowering

`src/codegen_lower_stmt.cpp` implements `CodeGenLower::lowerStmt(const AstPtr& node)` — lowers `at` AST statement nodes to LLVM IR.

## Node Kinds Handled

| Kind | Description |
|------|-------------|
| `scope`/`start` | Recursively lower child statements |
| `CHAR(123)` (`{`) | Block — save/restore `namedValues_` around child statements |
| `IDENTIFIER` + `declare` | Variable declaration with type-inferred alloca |
| `expr` with `CHAR(58)` | Typed variable declaration (`x : type = value`) |
| `CHAR(61)` (`=`) | Variable assignment (including captured-variable cell writes) |
| `ALIAS_PUBLIC` | Template meta function / class alias |
| `CHAR(63)` (`?`) | If statement (ternary branching) |
| `CHAR(42)` (`*`) | Unwrap pointer-to-variable pattern |
| `RETURN` (`@<`) | Return statement — `CreateRet` with expression value or `i64(0)` |
| `BREAK`/`CONTINUE` | Loop control via break/continue stacks |
| `expr` (bare) | Expression statement — stores result to `__at_last_value` (bitcast double→i64) |

## Variable Declarations

Alloca type is determined from the initializer's LLVM type:
- `INTEGER`/`DECIMAL` literal → alloca matches literal type (`i64` or `double`)
- `STRING`/`IMPORT`/`&expr` → alloca is `i8*` pointer type
- Function literal → alloca stores closure pointer (i64) or template meta Function*

Import declarations bind variables to module descriptor pointers (`i8*` bitcast of descriptor global, ptrtoint to i64 for storage).

## Closure Capture (P1 Fixes)

Two P1 bugs were fixed in closure capture:

1. **Heap-boxed variables readable from enclosing scope**: After closure capture, `namedValues_[name]` was changed to a heap cell pointer. The IDENTIFIER handler's `dyn_cast<AllocaInst>` failed and returned 0. Fix: cell pointers are stored as typed pointers, and `boxedVarTypes_` tracks each boxed variable's LLVM type (needed because LLVM 17 opaque pointers don't carry pointee type info). The IDENTIFIER handler now loads from cell pointers using the tracked type.

2. **Correct type for captured variables**: Capture setup always loaded captured values as `i64` from the alloca, even for double/pointer variables. Fix: load using the alloca's allocated type (`CreateLoad(cellTy, ...)`) and store to the cell using the same type (bitcast cell pointer to `cellTy*`).

## Variable Declarations (Typed)

`x : \`type\` = value` declarations infer the alloca type from the initializer's LLVM type, supporting double, i64, and i8* types.

## Related Wiki Pages

- [[entities/codegen_lower]] — CodeGenLower overview and module structure
- [[concepts/decimal_types]] — Decimal/double type handling
- [[concepts/pointer_types]] — Pointer type (i8*) handling
- [[concepts/closure_support]] — Closure/currying support
