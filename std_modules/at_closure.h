#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdlib>
#include <cstring>

namespace at {

//==============================================================================
// Closure ABI
//==============================================================================

// Closure call convention (implemented in src/codegen_lower.cpp, emitClosure):
//
//   fn_ptr(closure_ptr, user_args...) -> i64
//
// The closure_ptr is always the first (hidden) argument. User parameters
// follow. All values are i64 (ptrtoint of pointers where needed).
//
// A closure is a heap-allocated struct laid out as:
//
//   offset 0: fn_ptr   (i64, ptrtoint of the inner closure function)
//   offset 1..N: cell_i   (i64 each — address of a heap box for captured var i)
//
// Each captured variable is boxed in its own `at_malloc(8)` cell so the
// closure outlives the enclosing stack frame (capture-by-reference, no
// use-after-return). The outer scope and the closure share the same cell,
// so mutations are visible on both sides.
//
// Cells are currently never freed — see the known limitation in the wiki.
// External modules that receive a closure should treat it as an opaque
// i64 handle and invoke it via at_closure_call().

// Opaque handle to a closure object. The value is a ptrtoint of the
// heap-allocated closure struct.
using at_closure_t = int64_t;

// Function pointer type for the inner closure function.
// Signature: (closure_ptr, user_params...) -> i64.
// The closure_ptr is the first argument; user params follow.
using at_closure_fn = int64_t (*)(int64_t closure_ptr, ...);

// Allocate a closure struct with space for N captured cells.
// Returns ptrtoint of the allocated struct. Caller fills in fn_ptr and
// cell addresses. Layout:
//   [0] = fn_ptr
//   [1..N] = captured cell addresses
inline int64_t at_closure_alloc(uint32_t num_cells) noexcept {
    // struct size = (1 + num_cells) * sizeof(int64_t)
    size_t size = (static_cast<size_t>(num_cells) + 1) * sizeof(int64_t);
    void* ptr = std::malloc(size);
    if (!ptr) return 0;
    return static_cast<int64_t>(reinterpret_cast<intptr_t>(ptr));
}

// Store a function pointer at offset 0 of a closure struct.
inline void at_closure_set_fn(int64_t closure_ptr, int64_t fn_ptr) noexcept {
    auto* p = reinterpret_cast<int64_t*>(static_cast<intptr_t>(closure_ptr));
    p[0] = fn_ptr;
}

// Store a captured cell address at offset (1 + index) of a closure struct.
inline void at_closure_set_cell(int64_t closure_ptr, uint32_t index,
                                int64_t cell_addr) noexcept {
    auto* p = reinterpret_cast<int64_t*>(static_cast<intptr_t>(closure_ptr));
    p[1 + index] = cell_addr;
}

// Read the fn_ptr from a closure struct.
inline int64_t at_closure_get_fn(int64_t closure_ptr) noexcept {
    auto* p = reinterpret_cast<int64_t*>(static_cast<intptr_t>(closure_ptr));
    return p[0];
}

// Read a captured cell address from offset (1 + index).
inline int64_t at_closure_get_cell(int64_t closure_ptr, uint32_t index) noexcept {
    auto* p = reinterpret_cast<int64_t*>(static_cast<intptr_t>(closure_ptr));
    return p[1 + index];
}

// Allocate a heap box for a captured variable (capture-by-reference).
// Returns ptrtoint of the box. The box holds a single int64_t.
inline int64_t at_closure_box(int64_t initial_value) noexcept {
    int64_t* box = static_cast<int64_t*>(std::malloc(sizeof(int64_t)));
    if (!box) return 0;
    *box = initial_value;
    return static_cast<int64_t>(reinterpret_cast<intptr_t>(box));
}

// Read the value from a captured-variable box.
inline int64_t at_closure_box_read(int64_t box_ptr) noexcept {
    auto* box = reinterpret_cast<int64_t*>(static_cast<intptr_t>(box_ptr));
    return *box;
}

// Write a value into a captured-variable box.
inline void at_closure_box_write(int64_t box_ptr, int64_t value) noexcept {
    auto* box = reinterpret_cast<int64_t*>(static_cast<intptr_t>(box_ptr));
    *box = value;
}

// Free a captured-variable box.
inline void at_closure_box_free(int64_t box_ptr) noexcept {
    auto* box = reinterpret_cast<int64_t*>(static_cast<intptr_t>(box_ptr));
    std::free(box);
}

// Call a closure with user arguments. The closure_ptr is passed implicitly
// as the first hidden argument.
// Usage:
//   int64_t result = at_closure_call(closure_ptr, arg1, arg2);
// Note: this is a C variadic helper; the actual argument count/type must
// match the closure's signature as declared in .at.sigs.
inline int64_t at_closure_call(int64_t closure_ptr, ...) noexcept {
    auto* p = reinterpret_cast<int64_t*>(static_cast<intptr_t>(closure_ptr));
    int64_t fn_ptr = p[0];
    auto fn = reinterpret_cast<at_closure_fn>(static_cast<intptr_t>(fn_ptr));
    // closure_ptr is passed as the first hidden argument.
    return fn(closure_ptr);
}

//==============================================================================
// Coroutine / Future ABI
//==============================================================================

// A coroutine (`@& ...`) returns a Future<T>. The Future wraps a value of
// type T that will be produced asynchronously / lazily.
//
// In .at.sigs, Future is encoded as:
//   [tag:1B][elem_type_off:4B]   where tag = ATSigTag::FUTURE (= 6)
//
// In the type system, FutureType wraps an element type:
//   Future<T> := makeFuture(T)
//
// The coroutine's return type annotation is the *underlying* type T; the
// actual return type is Future<T>. See coroReturnType() in src/types.cpp.

// Opaque handle to a future value. The concrete representation is module
// specific; this header only declares the type for documentation purposes.
struct at_future;

// Placeholder — external modules define their own future implementation.
// The compiler treats Future<T> as an opaque boxed value passed by i64
// (ptrtoint), consistent with the closure box representation.
using at_future_t = int64_t;

//==============================================================================
// .at.sigs CLOSURE type entry wire format
//==============================================================================

// CLOSURE type record (ATSigTag::CLOSURE = 5):
//
//   [tag:1B][ret_off:4B][num_user_params:2B][user_param_offs:4B*N]
//
// - tag:        ATSigTag::CLOSURE (5)
// - ret_off:    byte offset in type_data of the return type record
// - num_user_params: number of user parameters (u16)
// - user_param_offs[N]: byte offset of each user parameter type record
//
// The hidden closure_ptr argument is NOT listed in user_param_offs — it is
// implicit and always first.
//
// A zero-parameter closure has only:
//   [tag:1B][ret_off:4B][num_user_params:2B]   (7 bytes total)

// Type tag values (mirrors ATSigTag in std_modules/at_sigs.h):
constexpr uint8_t ATSigTagClosure = 5u;
constexpr uint8_t ATSigTagFuture  = 6u;

// Size of the fixed CLOSURE header after the tag byte.
constexpr size_t ATSigClosureHeaderSize = 6u; // ret_off(4) + num_user_params(2)

// Size of a single user parameter offset entry.
constexpr size_t ATSigClosureParamSize  = 4u;

//==============================================================================
// Example: declaring a closure-compatible module object
//==============================================================================

// External modules that expose closures should declare a module object
// struct whose fields include closure-valued function pointers. The
// module's `<modname>_main` returns a pointer to this struct.
//
// Example:
//   struct my_module : at_object {
//       int64_t type_id;
//       int64_t (*make_adder)(int64_t);   // returns a closure ptr
//       int64_t (*invoke_closure)(int64_t closure, int64_t x);
//   };

} // namespace at
