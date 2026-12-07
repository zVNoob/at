---
title: Decimal Type Handling
tags: [concept, codegen, llvm, decimal, double]
sourceRefs:
- src/codegen_lower_expr.cpp
- src/codegen_lower_stmt.cpp
lastReviewed: 2026-12-07
---

# Decimal Type Handling

`at` uses LLVM `double` type for decimal values. The compiler emits proper FP instructions instead of treating decimals as opaque i64 integers.

## Literals

`\`3.14\`` (DECIMAL token) → `llvm::ConstantFP::get(context, APFloat(3.14))` — a `double` constant.

## Variable Allocation

When declaring `x : \`0\` = 3.14;`, the initializer's LLVM type (`double`) determines the alloca type. Subsequent identifier loads use `CreateLoad(doubleTy, ...)` instead of always `CreateLoad(i64Ty, ...)`.

## Binary Operations

`lowerExpr` checks whether either operand is `double`:

```
useFP = l->getType()->isDoubleTy() || r->getType()->isDoubleTy()
```

If `useFP`:
- Non-double operands are converted via `CreateSIToFP(int, doubleTy, "sitod")`
- `+` → `CreateFAdd`, `-` → `CreateFSub`, `*` → `CreateFMul`, `/` → `CreateFDiv`
- `==`/`!=`/`<`/`<=`/`>`/`>=` → `CreateFCmpOEQ/ONE/OLT/OLE/OGT/OGE`
- `%` → `nullptr` (modulo unsupported on doubles)

If not `useFP`:
- Previous integer behavior: `CreateAdd/Sub/Mul/SDiv/SRem`, `CreateICmpEQ/NE/SLT/SLE/SGT/SGE`

## Unary Minus

`-expr` → `CreateFNeg` for double, `CreateNeg` for i64.

## Interpreter Compatibility

Bare expression statements store results to `__at_last_value` (i64 global). Double values are bitcast to i64 via `CreateBitCast(double, i64Ty, "d2i")` before storing. `main()` loads `__at_last_value` as i64 and returns it.

The interpreter sets `__at_last_value_type` (0=unset, 1=int, 2=decimal) based on the expression's LLVM type during lowering. `Interpreter::callJitSymbol()` calls `main()` via JIT first, then reads `__at_last_value_type` to determine whether to interpret the return value as `int64_t` or `double`. This enables decimal function calls (e.g. `add_d(100.5, 25.25)` → `double`) to work through the JIT path.

## Example

```
x : \`3.14\` = 3.14;     // alloca double, store ConstantFP(3.14)
y : \`2.0\` = 2.0;        // alloca double, store ConstantFP(2.0)
z = x + y;                // fadd(double, double) → double result
```

## Related Wiki Pages

- [[entities/codegen_lower_expr]] — Expression lowering implementation
- [[entities/codegen_lower_stmt]] — Statement lowering implementation
- [[entities/interpreter]] — Interpreter with ORC JIT, callJitSymbol decimal handling
- [[concepts/pointer_types]] — Pointer type (i8*) handling
