---
title: Closure Support — Capture-by-Reference
tags: [concept, closure, codegen]
sourceRefs:
- src/codegen_lower.cpp
- src/types.h
- std_modules/at_sigs.h
lastReviewed: 2026-12-04
---

# Closure Support — Capture-by-Reference

The `at` compiler supports closures with capture-by-reference for cross-module closure support.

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
- Offsets 1..N: captured cell addresses (i64 each — each cell is a separate `at_malloc(8)` allocation)

## Capture-by-Reference with Heap Boxing

Captured variables are **boxed in heap-allocated cells** rather than storing raw stack alloca addresses. This fixes a use-after-return bug: previously, a closure that escaped its enclosing function (e.g., returned from it) held a pointer to stack memory that was no longer valid.

For each captured variable:
1. Allocate a heap cell via `at_malloc(8)`.
2. Store the variable's current value into the cell.
3. Store the cell address in the closure struct at offset i+1.
4. Update `namedValues_[name]` to point to the cell, so the outer scope also reads/writes through the cell (true capture-by-reference).

Inside the closure body, the `capturedVarOffsets_` path loads the cell address from the closure field and dereferences it to read/write the value.

**Known limitation**: Heap cells are currently never freed (no GC or reference counting yet). Escaping closures leak memory. A future release should add cell release logic.

## Reader Fix: Zero-Parameter CLOSURE

The CLOSURE reader in `src/sig_handler.cpp` previously checked `if (p + 10 > type_end)` for the fixed header, but only 6 bytes are needed after the tag (4 for `ret_off` + 2 for `num_user_params`). A zero-param closure at the end of the type table would be incorrectly rejected as truncated. Fixed to `p + 6 > type_end`. The parameter array is checked separately per entry. Covered by `tests/sig_v1_roundtrip_test.cpp` which includes a zero-param CLOSURE at the end of the type table.

## Known Limitations (additional)

- **No release path for closures**: Closure objects and their boxed captured-variable cells are allocated via `at_malloc` but never freed. Every created closure leaks memory. A future release should add reference counting, an `at_free` call path, or a GC.

## Codegen (`emitClosure`)

1. **Inner function**: `(closure_ptr i64, user_params...) -> i64` with ExternalLinkage.
2. **Capture-by-reference via heap cells**: For each captured variable, the inner function loads its cell address from `closure_struct[offset]` (offsets 1-based), dereferences to get the value, and stores results back to the cell.
3. **Closure allocation**: At the call site, allocate `(numCaptured + 1) * 8` bytes via `at_malloc`, store `fn_ptr` at offset 0, captured cell addresses at offsets 1..N.
4. **Return**: Closure pointer as `i64` (`ptrtoint` of the allocated struct).

## Signature Emission Fix: Closure Branch Order

The CLOSURE signature emission branch in `CodeGenLower::lower()` was unreachable. The code had:
```cpp
if (d.kind == BinSigDecl::Fn) {          // catches ALL Fn including closures
    // Emit FUNC
} else if (d.kind == BinSigDecl::Fn && d.isClosure) {  // DEAD CODE
    // Emit CLOSURE
}
```
Fixed by checking `isClosure` FIRST, before the regular Fn check. Closure declarations now correctly emit CLOSURE type entries (preserving the hidden-argument calling convention) instead of ordinary FUNC signatures.

## Test

`tests/closure_test.at`: `c = 42; f = @(x){x+c}; c = 99; f(10)` → exit 109 (verifies capture-by-reference: `c` changed after closure creation, so `f(10)` returns `10 + 99 = 109`).

## Related Wiki Pages

- [[entities/codegen_lower]] — `emitClosure` implementation
- [[entities/types_system]] — `ClosureType` definition
- [[entities/sig_handler]] — CLOSURE type entry in `.at.sigs`
- [[concepts/at_sigs_format]] — CLOSURE type wire format
