---
title: sig_handler — .at.sigs v1 Reader/Writer
tags: [entity, sigs, binary-format]
sourceRefs:
- src/sig_handler.h
- src/sig_handler.cpp
- std_modules/at_sigs.h
lastReviewed: 2026-12-04
---

# sig_handler — .at.sigs v1 Reader/Writer

`src/sig_handler.h` and `src/sig_handler.cpp` implement `ATSigReader` and `ATSigWriter` for the packed `.at.sigs` v1 binary format.

## Binary Format (v1)

**Header**: `[magic:4B][version:2B][decl_length:4B][main_type_off:4B][main_name_len:2B][main_name:N]`
- Magic: `0x47535441` ("ATSG", little-endian)
- Version: `1`
- `decl_length`: byte length of the decl_data section
- `main_type_off`: byte offset in type_data of the entry point's type record
- `main_name_len`/`main_name`: entry point symbol name (e.g. `io_main`)

**Decl data**: sequence of `[type_off:4B][flags:1B][name_len:2B][name:N]`

**Type data**: sequence of type records, each tagged by `ATSigTag`:

| Tag | Format | Meaning |
|-----|--------|---------|
| PRIM_VOID (0) | `[tag:1B]` | void |
| PRIM_INT (1) | `[tag:1B]` | int |
| PRIM_DECIMAL (2) | `[tag:1B]` | decimal |
| PRIM_STRING (3) | `[tag:1B]` | string |
| FUNC (4) | `[tag:1B][ret_off:4B][param_count:4B][param_offs:4B*N]` | function type |
| CLOSURE (5) | `[tag:1B][ret_off:4B][num_user_params:2B][user_param_offs:4B*N]` | closure type (capture-by-ref) |
| FUTURE (6) | `[tag:1B][elem_off:4B]` | Future<T> wrapper |
| ARRAY (7) | `[tag:1B][elem_off:4B]` | array type |
| POINTER (8) | `[tag:1B][elem_off:4B]` | pointer/ref type |
| CLASS (9) | `[tag:1B][ctor_off:4B][parent_count:4B][parents][field_count:4B][fields]` | class type |
| TEMPLATE_PLACEHOLDER (10) | `[tag:1B][constraint_count:4B][constraints]` | template type param |
| TEMPLATE (11) | `[tag:1B][target_off:4B][param_count:4B][param_offs]` | template declaration |
| INSTANTIATED_TEMPLATE (12) | `[tag:1B][template_off:4B][arg_count:4B][arg_offs]` | template instantiation |

Type indices stored during construction are patched to byte offsets in `finalize()`.

## Classes

### ATSigReader
- `static bool read(data, out)` — Parse a `.at.sigs` binary blob into `ATSigModule`. Bounds-checked; returns false on malformed data.

### ATSigWriter
- `addPrimType(name, tag)` — Register primitive type.
- `addFuncType(name, retIdx, paramIdxs)` — Register function type.
- `addClosureType(name, retIdx, paramIdxs)` — Register closure type.
- `addArrayType(name, elemIdx)`, `addPointerType(name, elemIdx)`, `addFutureType(name, elemIdx)` — Register composite types.
- `addClassType(name, ctorIdx, parents, fields)` — Register class type.
- `addPlaceholderType(name, constraints)`, `addTemplateType(name, targetIdx, params, fields)`, `addInstantiatedTemplateType(name, templateIdx, args)` — Template types.
- `add_decl(name, flag, typeIdx)` — Register a declaration.
- `finalize(main_name, main_type_index)` — Patch offsets and assemble `[header][decl_data][type_data]`.

### ATSigModule (parsed result)
- `version`, `main_type_index`, `main_name`, `type_table`, `decl_table`
- `findDeclTypeIndex(name)`, `getType(index)`

## Related Wiki Pages

- [[concepts/at_sigs_format]] — Format specification
- [[entities/object_importer]] — Reading `.at.sigs` from imported modules
- [[entities/codegen_lower]] — Emitting `.at.sigs` during codegen
- [[entities/at_class]] — CLASS type runtime representation
