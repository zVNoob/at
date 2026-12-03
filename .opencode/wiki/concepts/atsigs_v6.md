---
title: .at.sigs v6 Format (Legacy, now v1)
tags: [atsigs, binary-format, signatures, v6, legacy]
sourceRefs: [src/sig_handler.h, src/sig_handler.cpp, std_modules/at_sigs.h]
lastReviewed: 2026-12-04
---

# `.at.sigs` v6 Format (Legacy, now v1)

⚠️ **Note**: The v6 format has been **renamed to v1**. The binary layout is identical; only the version number in the header changed from 6 to 1. See [[concepts/at_sigs_format]] for the current v1 specification.

Packed binary signature format for storing function/type/class declarations in ELF sections.

## Format Overview

- **Magic**: `ATSG` (4 bytes)
- **Version**: 6 (uint16 LE) — now reported as 1 in current builds
- **Header**: `[magic:4B][version:2B][decl_length:4B][main_type_off:4B][main_name_len:2B][main_name:N]`
- **Decl data**: `[type_off:4B][flags:1B][name_len:2B][name:N]` per entry
- **Type data**: TLV records — PRIM, FUNC, ARRAY, POINTER, CLASS, TEMPLATE_PLACEHOLDER, TEMPLATE, INSTANTIATED_TEMPLATE, CLOSURE, FUTURE
- **CLASS member**: `[type_off:4B][field_off:4B][flags:1B][name_len:2B][name:N]`

## Symbol Naming

- Regular functions: `<name>` (e.g., `io_println`, `at_print_int`)
- Template meta functions: `<name>_meta` (e.g., `add_meta`)
- Module entry point: `<modname>_main` (e.g., `io_main`, `test_main`)

## Header Metadata

The v6/v1 header carries two pieces of metadata used by the importer:
- `main_type_off` — absolute byte offset in the blob of the entry point's type entry (remapped to a type-table index during reading). This FUNC type's return type should be a CLASS type describing the module object.
- `main_name` — the entry point name string (e.g. `io_main`).

## `.at.sigs` Section Emission

During codegen, `CodeGenLower` emits a `.at.sigs` section using `ATSigWriter`:
- All `BinSigDecl` entries from `sigs_`
- Class layout types from `classStructTypes_`
- `<modname>_main` as a FUNC declaration

Standard library modules (io, math, string) use `ATSigRegistry` (consteval) via `emit_atsig_section`, with `decl_len = 0` (empty decl table). Their module-object type info is reachable via `main_type_off` → FUNC → return type → CLASS.

## Reading

`ObjectImporter` reads `.at.sigs` from imported `.o` files. For v6/v1, it converts `decl_table` entries AND uses `main_type_index` to expose CLASS fields as `BinSigDecl` entries.

## See Also

- [[concepts/at_sigs_format]] — Current v1 format specification
- [[entities/sig_handler]] — Reader/writer implementation
- [[entities/object_importer]] — Reading `.at.sigs` from imported modules
- [[entities/codegen_lower]] — Emitting `.at.sigs` during codegen
