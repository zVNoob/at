---
title: ObjectImporter
tags: [import, atsigs, elf, v6]
sourceRefs: [src/object_importer.cpp]
lastReviewed: 2026-12-01
---

# ObjectImporter

Reads `.at.sigs` from imported `.o`/`.so` files and converts `ATSigModule` entries to `BinSigDecl` for symbol creation.

## Supported Versions

- **v4** — Old TLV format (sig_binary)
- **v6** — Packed format (ATSigRegistry / emit_atsig_section / ATSigWriter)

## v6 Import Flow

1. Parse `.at.sigs` via `ATSigReader::read()` → `ATSigModule`
2. Convert `module.decl_table` entries to `BinSigDecl` (may be empty for standard modules)
3. **NEW**: Follow `module.main_type_index` → FUNC type → return type → CLASS type
4. Expose each CLASS field as a `BinSigDecl` named `<modName>_<fieldName>` (e.g. `io_println`) with the field's FUNC signature
5. Match ELF symbols against `BinSigDecl` entries via `elfSymbolNameFor()`
6. Symbols with no `.at.sigs` entry are still imported as untyped

## Key Function

`importObjectFile(path)` — Opens an ELF object file, imports all symbols into the symbol table, and parses the `.at.sigs` section for template/type lookups.

## See Also

- [[entities/sig_handler]]
- [[entities/semantic]]
- [[concepts/atsigs_v6]]
- [[concepts/modname_main]]
