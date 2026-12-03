---
title: at_closure — Closure & Coroutine ABI Header
tags: [entity, std-module, closure, coroutine, abi]
sourceRefs:
- std_modules/at_closure.h
- src/codegen_lower.cpp
- src/types.h
- src/sig_handler.cpp
- src/object_importer.cpp
- std_modules/at_sigs.h
lastReviewed: 2026-12-04
---

# at_closure — Closure & Coroutine ABI Header

`std_modules/at_closure.h` is a C/C++ header that documents the closure and
coroutine ABI used by the `at` compiler. External C/C++ modules that consume
or produce closures should include this header to match the compiler's layout
and calling convention exactly.

## Closure ABI

### Call Convention

```
fn_ptr(closure_ptr, user_args...) -> i64
```

The `closure_ptr` is always the first (hidden) argument. User parameters
follow. All values are `i64` (pointers passed via `ptrtoint`).

### Closure Struct Layout

A closure is a heap-allocated struct (via `at_malloc`) laid out as:

| Offset | Size | Field | Description |
|--------|------|-------|-------------|
| 0 | 8 | `fn_ptr` | `i64`, `ptrtoint` of the inner closure function |
| 1..N | 8 each | `cell_i` | address of heap box for captured variable i |

Each captured variable is boxed in its own `at_malloc(8)` cell so the closure
outlives the enclosing stack frame (capture-by-reference, no use-after-return).
The outer scope and closure share the same cell, so mutations are visible on
both sides.

**Known limitation**: cells are never freed (no release path yet). See the
wiki log for the P2 known-limitation note.

### Key Functions

- `at_closure_alloc(num_cells)` — allocate closure struct, return ptrtoint
- `at_closure_set_fn(closure_ptr, fn_ptr)` — store fn_ptr at offset 0
- `at_closure_set_cell(closure_ptr, index, cell_addr)` — store cell address
- `at_closure_get_fn(closure_ptr)` — read fn_ptr
- `at_closure_get_cell(closure_ptr, index)` — read cell address
- `at_closure_box(initial_value)` — allocate a captured-variable box, return ptrtoint
- `at_closure_box_read(box_ptr)` / `at_closure_box_write(box_ptr, value)` — access box
- `at_closure_box_free(box_ptr)` — free a box
- `at_closure_call(closure_ptr, ...)` — call closure with closure_ptr as hidden first arg

## Coroutine / Future ABI

A coroutine (`@& ...`) returns `Future<T>`. In `.at.sigs`, Future is encoded
as `[tag:1B][elem_type_off:4B]` where `tag = ATSigTag::FUTURE (= 6)`. In the
type system, `FutureType` wraps an element type; `coroReturnType(T)` wraps `T`
in a `Future<T>`. The coroutine's return type annotation is the *underlying*
type `T`; the actual return type is `Future<T>`.

`at_future_t` is declared as `int64_t` (opaque, passed by ptrtoint) —
external modules define their own future representation.

## .at.sigs CLOSURE Type Entry Wire Format

```
[tag:1B][ret_off:4B][num_user_params:2B][user_param_offs:4B*N]
```

- `tag`: `ATSigTag::CLOSURE` (5)
- `ret_off`: byte offset in type_data of the return type record
- `num_user_params`: number of user parameters (u16)
- `user_param_offs[N]`: byte offset of each user parameter type record

The hidden `closure_ptr` argument is implicit and always first — it is NOT
listed in `user_param_offs`. A zero-parameter closure is just 7 bytes:
`[tag][ret_off][num_user_params=0]`.

## Related Wiki Pages

- [[entities/at_class]] — `at_object`, `AT_CLASS` macro (sibling header)
- [[concepts/closure_support]] — closure/currying with capture-by-reference
- [[concepts/at_sigs_format]] — `.at.sigs` v1 wire format
- [[entities/sig_handler]] — ATSigReader/ATSigWriter implementation
