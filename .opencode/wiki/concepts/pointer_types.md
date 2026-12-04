---
title: Pointer Type Handling
tags: [concept, codegen, llvm, pointer, i8]
sourceRefs:
- src/codegen_lower_expr.cpp
- src/codegen_lower_stmt.cpp
lastReviewed: 2026-12-05
---

# Pointer Type Handling (i8*)

Pointer-typed values in `at` use LLVM `i8*` instead of `i64` integers. This applies to string literals, module imports, and address-of expressions.

## String Literals

String literals (`"hello"`) are emitted as:
1. A `GlobalVariable` with `ConstantDataArray` contents, section `"at.strings"`, alignment 1
2. Bitcast to `i8*` via `CreateBitCast(strGV, i8PtrTy, "str")`
3. Returned directly as `i8*` (no `CreatePtrToInt` conversion)

Previously, strings were ptrtoint'd to `i64`. Now they stay as `i8*`.

## Imports

`import "path.at"` expressions:
1. Get or create module descriptor `GlobalVariable` for the module name
2. Bitcast descriptor to `i8*` via `CreateBitCast(descGV, i8PtrTy, "importdesc")`
3. Returned directly as `i8*` (no `CreatePtrToInt` conversion)

In variable declarations, the descriptor pointer is ptrtoint'd to `i64` for storage in the variable's alloca (which is `i64` type for imports).

## Address-of (`&expr`)

`&expr` returns `i8*`:
- If operand is an IDENTIFIER with a named value: `CreateBitCast(it->second, i8PtrTy, "addr")`
- Otherwise: create a temporary alloca of the value's type, store the value, bitcast alloca to `i8*`

Previously returned `ptrtoint(addr, i64)`. Now returns `i8*` directly.

## Identifier Loads/Stores

`namedValues_` lookups check the alloca's allocated type:
- `allocaTy->isDoubleTy()` → `CreateLoad(doubleTy, ...)`
- `allocaTy->isPointerTy()` → `CreateLoad(i8PtrTy, ...)`
- Otherwise → `CreateLoad(i64Ty, ...)`

For boxed (heap-captured) variables, `namedValues_[name]` holds a typed cell pointer. The cell's element type is tracked in `boxedVarTypes_` (needed because LLVM 17 uses opaque pointers — pointee type cannot be retrieved from a pointer value).

## Example

```
s = "hello";        // s's alloca is i8*, stores bitcast of string GV
m = import "io.at"; // m's alloca is i64, stores ptrtoint(desc, i64)
p = &x;             // p's alloca is i8*, stores bitcast of x's alloca
```

## Related Wiki Pages

- [[entities/codegen_lower_expr]] — Expression lowering implementation
- [[entities/codegen_lower_stmt]] — Statement lowering implementation
- [[concepts/decimal_types]] — Decimal/double type handling
