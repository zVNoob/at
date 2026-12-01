---
title: SigHandler
tags: [atsigs, binary-format, reader-writer, v6]
sourceRefs: [src/sig_handler.h, src/sig_handler.cpp]
lastReviewed: 2026-12-01
---

# SigHandler

`ATSigReader` and `ATSigWriter` for the v6 packed binary `.at.sigs` format.

## Format (v6)

- Magic: `ATSG` (4 bytes, little-endian: `0x41 0x54 0x53 0x47`)
- Version: 6 (uint16 LE)
- Header: `[magic:4B][version:2B][decl_length:4B][main_type_off:4B][main_name_len:2B][main_name:N]`
- Decl data: `[type_off:4B][flags:1B][name_len:2B][name:N]` per entry
- Type data: TLV records — PRIM, FUNC, ARRAY, POINTER, CLASS, TEMPLATE_PLACEHOLDER, TEMPLATE, INSTANTIATED_TEMPLATE
- CLASS member: `[type_off:4B][field_off:4B][flags:1B][name_len:2B][name:N]`
- All offsets patched to absolute byte positions in the final blob

## ATSigModule

Retains v6 header metadata after parsing:
- `version` — format version (always 6)
- `main_type_index` — type-table index of the entry point's FUNC type (from `main_type_off`, remapped)
- `main_name` — entry point name string (from `main_name` header field)
- `type_table` — parsed type entries
- `decl_table` — parsed declaration entries

## Template Meta Functions

Emitted as `<name>_meta` ELF symbols; regular functions as `<name>`.

## See Also

- [[concepts/atsigs_v6]]
- [[entities/object_importer]]
- [[entities/codegen_lower]]
