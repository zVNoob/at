---
title: CodeGenLower Expression Lowering
tags: [entity, codegen, llvm, expressions]
sourceRefs:
- src/codegen_lower_expr.cpp
- src/codegen_lower.h
lastReviewed: 2026-12-04
---

# CodeGenLower Expression Lowering

`src/codegen_lower_expr.cpp` implements `CodeGenLower::lowerExpr(const AstPtr& node)` — lowers `at` AST expression nodes to LLVM `Value*`.

## Node Kinds Handled

| Kind | Description | LLVM Type |
|------|-------------|-----------|
| `INTEGER` | Integer literal | `i64` (`getInt64`) |
| `DECIMAL` | Decimal literal (`\`3.14\``) | `double` (`ConstantFP`) |
| `STRING` | String literal | `i8*` (bitcast of `GlobalVariable`) |
| `TRUE`/`FALSE` | Boolean literal | `i64` (1 or 0) |
| `IDENTIFIER` | Variable or module reference | Load from alloca; type depends on alloca's allocated type (`i64`/`double`/`i8*`) |
| `ADDR_OF` | Address-of (`&expr`) | `i8*` (bitcast of alloca or named value) |
| `UNARY_MINUS` | Negation (`-expr`) | `fneg` or `neg` based on type |
| `expr` with `(` | Function call (`f(10, 3)`) | `CreateCall` — resolves via `module_->getFunction`, `namedValues_` (template meta funcs), closure call convention, or external declaration |
| `expr` with binary operator | Arithmetic/comparison (`a + b`) | FP instructions when either operand is `double`, otherwise integer instructions |
| `NEW` | Class instantiation | `CreateCall` to constructor |
| `DOT` | Member access | Returns `i64(0)` (stub) |
| `IF` | Ternary | Returns `i64(0)` (stub) |
| `BLOCK` | Block expression | Returns value of last expr child |

## Decimal Arithmetic

Binary operations check `l->getType()->isDoubleTy() \|\| r->getType()->isDoubleTy()` to decide FP vs integer:
- FP: `fadd`/`fsub`/`fmul`/`fdiv`/`fcmp` + `sitod` for mixed int operands
- Integer: `add`/`sub`/`mul`/`sdiv`/`srem`/`icmp` (previous behavior)
- `%` with double operands returns `nullptr` (modulo not supported on doubles)

## Pointer Types

String literals, imports, and `&expr` return `i8*` instead of `i64`. No `CreatePtrToInt` conversions are performed at the expression layer — pointers stay as `i8*` LLVM values.

## Related Wiki Pages

- [[entities/codegen_lower]] — CodeGenLower overview and module structure
- [[concepts/decimal_types]] — Decimal/double type handling
- [[concepts/pointer_types]] — Pointer type (i8*) handling
