---
title: at_class — Runtime Class Support
tags: [entity, runtime, class]
sourceRefs:
- std_modules/at_class.h
lastReviewed: 2026-12-04
---

# at_class — Runtime Class Support

`std_modules/at_class.h` provides the runtime foundation for `at` classes and module objects. External C/C++ modules must match this layout exactly when declaring classes that `at` code will manipulate.

## at_object

```c
struct at_object {
    int64_t type_id;   // runtime type identifier (FNV-1a hash of class name)
    // vtable_ptr optional — if using vtables, place it here
    // user fields follow this header
};
```

Every `at` class instance starts with `at_object`. The `type_id` is a stable FNV-1a 64-bit hash computed by `at_type_id(name)`.

## Key Functions

- `at_type_id(name)` — FNV-1a 64-bit hash of a class name. Both compiler and external modules must produce the same value for the same class name.
- `at_malloc(size)` — `calloc(1, size)` (zero-initialized; header fields start at 0).
- `at_free(ptr)` — `std::free(ptr)`.
- `at_field_ptr(obj, offset)` — `char*` arithmetic for field access.
- `at_field_get_i64(obj, offset)` / `at_field_set_i64(obj, offset, val)` — Read/write int64 fields.

## AT_CLASS Macro

```c
#define AT_CLASS(ClassName, ...)                              \
    struct ClassName : at_object {                            \
        __VA_ARGS__                                           \
    }
```

Usage:
```c
AT_CLASS(io_module,
    int64_t type_id;
    void (*println)(const char*);
    void (*write)(const char*);
    void (*flush)();
);
```

## Related Wiki Pages

- [[entities/codegen_lower]] — CLASS type codegen
- [[entities/sig_handler]] — CLASS type entries in `.at.sigs`
- [[entities/io_module]] — Example module using AT_CLASS
- [[entities/at_closure]] — Closure & coroutine ABI header (sibling header)
- [[concepts/class_layout]] — CLASS type layouts
