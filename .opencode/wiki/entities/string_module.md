---
title: string_module — std String Standard Module
tags: [entity, std-module, string]
sourceRefs:
- std_modules/string/string_sigs.cpp
lastReviewed: 2026-12-04
---

# string_module — std String Standard Module

`std_modules/string/string_sigs.cpp` implements the `string` standard module as an `at` CLASS type with a `string_main()` entry point, using `ATSigRegistry` + `emit_atsig_section` (v1 format).

## Module Object

`string_module` CLASS type with string function fields.

## Entry Point

`string_main()` — The only exported symbol. Returns the module object pointer.

## .at.sigs

Emits `string_module` CLASS type + `string_main` decl using v1 packed binary format.

## Related Wiki Pages

- [[entities/at_class]] — AT_CLASS macro
- [[entities/sig_handler]] — `.at.sigs` v1 format
- [[entities/io_module]] — Sibling std module (same pattern)
