---
title: math_module — std Math Standard Module
tags: [entity, std-module, math]
sourceRefs:
- std_modules/math/math_sigs.cpp
- std_modules/math/math.cpp
lastReviewed: 2026-12-04
---

# math_module — std Math Standard Module

`std_modules/math/math_sigs.cpp` implements the `math` standard module as an `at` CLASS type with a `math_main()` entry point, using `ATSigRegistry` + `emit_atsig_section` (v1 format).

## Module Object

`math_module` CLASS type with math function fields.

## Entry Point

`math_main()` — The only exported symbol. Returns the module object pointer.

## .at.sigs

Emits `math_module` CLASS type + `math_main` decl using v1 packed binary format.

## Related Wiki Pages

- [[entities/at_class]] — AT_CLASS macro
- [[entities/sig_handler]] — `.at.sigs` v1 format
- [[entities/io_module]] — Sibling std module (same pattern)
