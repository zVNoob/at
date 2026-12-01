#pragma once

#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <string_view>

namespace at {

// Base object header — every `at` class instance starts with this.
// External modules must match this layout exactly when declaring classes
// that `at` code will manipulate.
struct at_object {
    int64_t type_id;   // runtime type identifier (hash of class name)
    // vtable_ptr optional — if using vtables, place it here
    // fields declared by the user follow this header
};

// Compute a stable type_id from a class name using FNV-1a 64-bit hash.
// Both `at` compiler and external modules must produce the same value
// for the same class name.
inline uint64_t at_type_id(std::string_view name) noexcept {
    uint64_t hash = 14695981039346656037ULL;
    for (char c : name) {
        hash ^= static_cast<uint64_t>(static_cast<unsigned char>(c));
        hash *= 1099511628211ULL;
    }
    return hash;
}

// Inline memory allocation using libc.
// External modules should use at_malloc/at_free for any memory that `at`
// code will touch (class instances, module objects, strings).
// Modules may use libc malloc/free directly for purely internal scratch space.
inline void* at_malloc(size_t size) noexcept {
    return std::calloc(1, size);  // zero-initialized: header fields start at 0
}

inline void at_free(void* ptr) noexcept {
    std::free(ptr);
}

// Get a pointer to a field at byte offset within an object.
// Useful for manual field access when offsets are known from .at.sigs.
inline void* at_field_ptr(void* obj, size_t offset) noexcept {
    return static_cast<char*>(obj) + offset;
}

// Read an int64_t field at byte offset.
inline int64_t at_field_get_i64(void* obj, size_t offset) noexcept {
    return *static_cast<int64_t*>(at_field_ptr(obj, offset));
}

// Write an int64_t field at byte offset.
inline void at_field_set_i64(void* obj, size_t offset, int64_t val) noexcept {
    *static_cast<int64_t*>(at_field_ptr(obj, offset)) = val;
}

// Macro to declare an `at`-compatible class.
// Usage:
//   AT_CLASS(io_module,
//       int64_t type_id;
//       void (*println)(const char*);
//       void (*write)(const char*);
//       void (*flush)();
//   );
#define AT_CLASS(ClassName, ...)                              \
    struct ClassName : at_object {                            \
        __VA_ARGS__                                           \
    };

} // namespace at
