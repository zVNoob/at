---
title: CodeGenLower Statement Lowering
tags: [entity, codegen, llvm, statements]
sourceRefs:
- src/codegen_lower_stmt.cpp
- src/codegen_lower.h
lastReviewed: 2026-12-04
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

## Closure Detection

When a declaration's initializer is a function literal (`@(...){...}`):
1. Collect free variable candidates from body scope (excluding params and nested scopes/literals)
2. For each free variable that exists in `namedValues_`: box it in a heap cell (`at_malloc(8)`), store initial value, update `namedValues_[name]` to the cell (capture-by-reference)
3. Emit `emitClosure` with captured names and values
4. Zero-capture closures: call `emitClosure(fname, initNode, {}, {})` (valid zero-param CLOSURE entries)
5. Store closure pointer (i64) in the variable's alloca

## Related Wiki Pages

- [[entities/codegen_lower]] — CodeGenLower overview and module structure
- [[concepts/decimal_types]] — Decimal/double type handling
- [[concepts/pointer_types]] — Pointer type (i8*) handling
- [[concepts/closure_support]] — Closure/currying support
