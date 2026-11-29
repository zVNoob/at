---
title: ATSigs v5 Format
tags: [atsigs, binary-format, signatures]
sourceRefs: [src/sig_handler.h, src/sig_handler.cpp, std_modules/at_sigs.h]
lastReviewed: 2026-11-30
---

# `.at.sigs` v5 Format

Packed binary signature format for storing function/type/class declarations in ELF sections.

## Format Overview

- **Magic**: `ATSG` (4 bytes)
- **Version**: 5 (uint32, little-endian)
- **Type records**: PRIM, NAMED, FUNC, PTR, REF, ARRAY, TEMPLATE, placeholder
- **Decl records**: Fn, Meta (template), Alias, Class
- **String table**: null-terminated C strings

## Symbol Naming

- Regular functions: `<name>` (e.g., `io_println`, `at_print_int`)
- Template meta functions: `<name>_meta` (e.g., `add_meta`)
- Module entry point: `<modname>_main` (e.g., `io_main`, `test_main`)

## `.at.sigs` Section Emission

During codegen, `CodeGenLower` emits a `.at.sigs` section containing:
- All `BinSigDecl` entries from `sigs_`
- Class layout types from `classStructTypes_`
- `<modname>_main` as a FUNC declaration

## Reading

`ObjectImporter` reads `.at.sigs` from imported `.o` files and converts to `BinSigDecl` for symbol creation and template lookup.

## See Also

- [[entities/sig_handler]]
- [[entities/object_importer]]
- [[entities/codegen_lower]]
