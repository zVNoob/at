---
title: CLASS Type Layouts
tags: [concept, class, layout]
sourceRefs:
- std_modules/at_class.h
- src/codegen_lower.cpp
- std_modules/at_sigs.h
lastReviewed: 2026-12-04
---

# CLASS Type Layouts

CLASS types in `at` represent module objects and user-defined classes with named fields.

## Runtime Representation

`at_object` (from `std_modules/at_class.h`):
```c
struct at_object {
    int64_t type_id;   // FNV-1a hash of class name
    // user fields follow
};
```

`AT_CLASS(ClassName, ...)` macro declares a struct inheriting from `at_object` with user fields.

## .at.sigs CLASS Entry

Wire format: `[tag:1B][ctor_off:4B][parent_count:4B][parents:4B*P][field_count:4B][fields]`

Each field: `[type_off:4B][flags:1B][name_len:2B][name:N]`

`field_off` is the byte offset in the module object struct (for direct field access).

## Compiler-Generated Layouts (Current Limitation)

Compiler-generated class layouts are **placeholders**: type index 0, field offsets zero. This is acceptable while class-layout import is not implemented, but the reader already exposes these fields as layout metadata in `.at.sigs`.

External C/C++ modules must match the `at_object` layout exactly when declaring classes that `at` code manipulates.

## Related Wiki Pages

- [[entities/at_class]] — Runtime class support
- [[entities/codegen_lower]] — `emitClass` implementation
- [[entities/sig_handler]] — CLASS type entries in `.at.sigs`
- [[entities/object_importer]] — CLASS field exposure from imported modules
- [[concepts/at_sigs_format]] — CLASS type wire format
