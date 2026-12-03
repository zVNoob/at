---
title: .at.sigs v1 Binary Format
tags: [concept, sigs, binary-format]
sourceRefs:
- std_modules/at_sigs.h
- src/sig_handler.h
- src/sig_handler.cpp
lastReviewed: 2026-12-04
---

# .at.sigs v1 Binary Format

The `.at.sigs` section is a packed binary format stored in ELF objects (`.o`/`.so`) for cross-module type signature exchange. Version 1 (renamed from v6). Stripped from final binaries; debugger doesn't need it.

## Header

| Offset | Size | Field | Description |
|--------|------|-------|-------------|
| 0 | 4 | magic | `0x47535441` ("ATSG", little-endian) |
| 4 | 2 | version | `1` |
| 6 | 4 | decl_length | Byte length of decl_data section |
| 10 | 4 | main_type_off | Byte offset in type_data of entry point's type record |
| 14 | 2 | main_name_len | Length of entry point name |
| 16 | N | main_name | Entry point symbol name (e.g. `io_main`) |

## Decl Data

Sequence of entries, each: `[type_off:4B][flags:1B][name_len:2B][name:N]`

- `type_off`: Byte offset in type_data of this declaration's type record
- `flags`: `ATSigFlag` (PUBLIC=0, CONST=1, PROTECTED=2, PRIVATE=4, ALIAS=8)
- `name_len`/`name`: Declaration symbol name

## Type Data

Sequence of type records, each starting with a 1-byte `ATSigTag`:

| Tag | Format | Notes |
|-----|--------|-------|
| PRIM_VOID (0) | `[tag]` | |
| PRIM_INT (1) | `[tag]` | |
| PRIM_DECIMAL (2) | `[tag]` | |
| PRIM_STRING (3) | `[tag]` | |
| FUNC (4) | `[tag][ret_off:4B][param_count:4B][param_offs:4B*N]` | |
| CLOSURE (5) | `[tag][ret_off:4B][num_user_params:2B][user_param_offs:4B*N]` | Closure/currying |
| FUTURE (6) | `[tag][elem_off:4B]` | Future<T> wrapper |
| ARRAY (7) | `[tag][elem_off:4B]` | |
| POINTER (8) | `[tag][elem_off:4B]` | Refs also encoded as POINTER |
| CLASS (9) | `[tag][ctor_off:4B][parent_count:4B][parents:4B*P][field_count:4B][fields]` | Each field: `[type_off:4B][flags:1B][name_len:2B][name:N]` |
| TEMPLATE_PLACEHOLDER (10) | `[tag][constraint_count:4B][constraints]` | Template type param |
| TEMPLATE (11) | `[tag][target_off:4B][param_count:4B][param_offs:4B*M][field_count:4B][fields]` | Template declaration |
| INSTANTIATED_TEMPLATE (12) | `[tag][template_off:4B][arg_count:4B][arg_offs:4B*M]` | Template instantiation |

Type indices stored during construction are patched to absolute byte offsets in `finalize()`.

## Symbol Naming

- Template meta functions: `<name>_meta` ELF symbols
- Regular functions: `<name>` ELF symbols
- Module entry point: `<modname>_main` (the only symbol exported in `.at.sigs`)
- Individual functions are fields of the module object struct, not separate symbols

## Version History

- v4/v5/v6: Legacy formats supported by `ATSigReader` for backward compatibility.
- v1: Current format. Header includes explicit `main_type_off` and `main_name` for entry-point metadata at non-zero index.

## Related Wiki Pages

- [[entities/sig_handler]] — Reader/writer implementation
- [[entities/object_importer]] — Reading from imported modules
- [[entities/codegen_lower]] — Emitting during codegen
- [[entities/at_class]] — CLASS type runtime representation
