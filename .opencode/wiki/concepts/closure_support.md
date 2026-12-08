---
title: Closure Support — Capture-by-Reference
tags: [concept, closure, codegen]
sourceRefs:
- src/codegen_lower.cpp
- src/codegen_lower_stmt.cpp
- src/codegen_lower_expr.cpp
- src/codegen_lower_closure.cpp
- src/interpreter.cpp
- types.h
lastReviewed: 2026-12-08
---

# Closure Support — Capture-by-Reference

The `at` compiler supports closures with capture-by-reference via heap-boxed cells. Captured variables are boxed in heap-allocated cells (`at_malloc(8)`) so that closures can escape their enclosing scope without use-after-return.

## Closure Type

**`ClosureType`** (in `src/types.h`):
- `capturedTypes: vector<TypePtr>` — Types of captured variables (all i64 for now)
- `capturedNames: vector<string>` — Names of captured variables (for codegen)
- `fnType: TypePtr` — Underlying function type: `(closure_ptr, user_params...) -> i64`

**`BinSigTag::CLOSURE`** (= 5) in `.at.sigs`:
- Format: `[tag:1B][ret_off:4B][num_user_params:2B][user_param_offs:4B*N]`

## Call Convention

`fn_ptr(closure_ptr, user_args...) -> i64`

The `closure_ptr` is always the first (hidden) argument. User parameters follow.

## Closure Struct Layout

Allocated via `at_malloc` (zero-initialized):
- Offset 0: `fn_ptr` (i64, `ptrtoint` of the inner function)
- Offsets 1..N: captured cell addresses (i64 each)

## Capture-by-Reference with Heap Boxing

For each captured variable:
1. `boxVariableForCapture(name)` allocates a heap cell via `at_malloc(8)` if not already boxed, stores the current value into it, and returns `PtrToInt(cellPtr)` as i64.
2. `emitClosure()` stores the cell addresses in the closure struct at offsets 1..N.
3. **`namedValues_[name]` holds a `cell_slot` alloca** (in the enclosing function) that stores the cell pointer as `ptr`. This alloca is created after `emitClosure()` returns because raw cell pointer Values from the inner function context cannot be used in the enclosing scope (LLVM dominance error).
4. Reads: load cell pointer from `cell_slot` alloca, then load value from cell using `boxedVarTypes_[name]` for the element type.
5. Writes: load cell pointer from `cell_slot` alloca, then store value to cell.

**`emitClosure()` does NOT erase captured variable names from `namedValues_`** — they remain as cell_slot allocas so subsequent assignments in the enclosing scope update the shared cell (true capture-by-reference).

## Closure Call Codegen

The closure call path in `codegen_lower_expr.cpp`:
1. Loads `closure_ptr` from `namedValues_[calleeName]` (cell_slot alloca → cell pointer).
2. Loads `fn_ptr` from `closure_struct[0]` as i64.
3. Converts `fn_ptr` back to a function pointer: `IntToPtr(i64) → ptr`, then `BitCast(ptr) → callFnTy*`.
4. Indirect call: `CreateCall(callFnTy, fnPtrCast, {closurePtr, user_args...})`.

Direct `CreateCall` with an i64 callee produces "Called function must be a pointer!" verification error.

## JIT Symbol Registration: at_malloc

`at_malloc` is defined in `src/at_runtime.cpp` but is not found by `DynamicLibrarySearchGenerator` because it's not exported dynamically from the main binary. Fix:
- Add `-rdynamic` to `LDFLAGS` in Makefile (exports all symbols from the main binary).
- Link test binaries with `$(LDFLAGS)` so JIT-compiled code can resolve `at_malloc`.

Without this, closure creation fails with "Symbols not found: [ at_malloc ]".

## Reader Fix: Zero-Parameter CLOSURE

The CLOSURE reader in `src/sig_handler.cpp` previously checked `if (p + 10 > type_end)` for the fixed header, but only 6 bytes are needed after the tag (4 for `ret_off` + 2 for `num_user_params`). Fixed to `p + 6 > type_end`.

## Known Limitations

- **No release path for closures**: Closure objects and their boxed captured-variable cells are allocated via `at_malloc` but never freed. Every created closure leaks memory.
- `capturedVarOffsets_` entries are erased after `emitClosure()` (the cell_slot alloca approach replaces them).

## Tests

- `tests/closure_test.at` (executed via `tests/closure_at_test.cpp`): `c = 42; f = @(x){x+c}; c = 99; f(10)` → 109
- `tests/closure_test.cpp`: C++ closure capture tests (read, write, shared cell, simple closure)
- `tests/variant_test.cpp`: Also includes closure capture tests alongside variant type tests

## Related Wiki Pages

- [[entities/codegen_lower]] — `emitClosure` implementation
- [[entities/types_system]] — `ClosureType` definition
- [[entities/sig_handler]] — CLOSURE type entry in `.at.sigs`
- [[concepts/at_sigs_format]] — CLOSURE type wire format
