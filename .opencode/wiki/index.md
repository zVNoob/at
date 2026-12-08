---
title: Wiki Index
tags: [catalog]
sourceRefs: []
lastReviewed: 2026-12-04
---

# Wiki Index — `at` Compiler Project

## Overview Pages

- [[entities/at-compiler]] — Project overview: language design, pipeline, build system
- [[concepts/at_sigs_format]] — `.at.sigs` v1 packed binary format specification (current)

## Entity Pages

### Compiler Core
- [[entities/main_compiler]] — `src/main.cpp` entry point, import scanning, linking
- [[entities/main]] — `src/main.cpp` (legacy page, see main_compiler for current behavior)
- [[entities/semantic_analyzer]] — `src/semantic.cpp` semantic analysis, type checking, .$ desugaring
- [[entities/semantic]] — `src/semantic.cpp` (legacy page)
- [[entities/codegen_lower]] — `src/codegen_lower.cpp` LLVM codegen, closures, .at.sigs emission
- [[entities/CodeGen]] — Code generator overview (legacy page, see codegen_lower for details)
- [[entities/codegen_main]] — `src/codegen_main.cpp` CodeGen driver
- [[entities/at_runtime]] — `src/at_runtime.cpp` runtime support functions
- [[entities/types_system]] — `src/types.h` type system (PrimitiveType, ClosureType, FutureType, etc.)
- [[entities/interpreter]] — `src/interpreter.cpp` tree-walking interpreter
- [[entities/test_files]] — Test file catalog (closure_test.cpp, variant_test.cpp, closure_at_test.cpp, fixture files)
- [[entities/Parser]] — `src/parser.cpp`, `src/syntax.ast.y` Bison grammar
- [[entities/ast]] — `src/ast.h` AST node definitions
- [[entities/elf_reader]] — `src/elf_reader.cpp` ELF section/symbol reading
- [[entities/incremental_builder]] — `src/incremental_builder.cpp` incremental build support
- [[entities/rtti]] — `src/rtti.cpp` RTTI support

### Signature & Import
- [[entities/sig_handler]] — `src/sig_handler.h/.cpp` ATSigReader/ATSigWriter, .at.sigs v1 format
- [[entities/object_importer]] — `src/object_importer.cpp` ELF .o/.so import, CLASS field exposure
- [[entities/sig_bridge]] — `src/sig_bridge.h/.cpp` Type/Symbol ↔ BinSig conversion

### Standard Modules
- [[entities/at_class]] — `std_modules/at_class.h` at_object, AT_CLASS macro, field access helpers
- [[entities/at_closure]] — `std_modules/at_closure.h` closure ABI, coroutine/Future ABI, wire format
- [[entities/io_module]] — `std_modules/io/io.cpp` io_module CLASS type, io_main entry point
- [[entities/math_module]] — `std_modules/math/math_sigs.cpp` math_module CLASS type
- [[entities/string_module]] — `std_modules/string/string_sigs.cpp` string_module CLASS type

## Concept Pages

- [[concepts/at_sigs_format]] — `.at.sigs` v1 packed binary format specification
- [[concepts/atsigs_v6]] — `.at.sigs` v6 format (legacy, now renamed to v1)
- [[concepts/atsigs_v5]] — `.at.sigs` v5 format (legacy)
- [[concepts/closure_support]] — Closure/currying with capture-by-reference
- [[concepts/init_once_guard]] — `<modname>_main` init-once pattern for imported modules
- [[concepts/modname_main]] — `<modname>_main` convention for module entry points
- [[concepts/import_system]] — Module import system (.at, .o, .so)
- [[concepts/module_import]] — Module import details (legacy page)
- [[concepts/template_meta]] — Template meta functions (`*_meta` symbols)
- [[concepts/variant_types]] — Variant types (`%{ ... }`), integer index tag, heap-boxed tagged union ABI
- [[concepts/class_layout]] — CLASS types and module object struct layouts
- [[concepts/dot_self_desugaring]] — `.$` desugaring (`io.$println(x)` → `io.println(io, x)`)
- [[concepts/build_configuration]] — Build flags, PIC, LTO, linking
- [[concepts/linking]] — Linking details (legacy page)

## Source References

- [[sources/worklog]] — WORKLOG.md project history

## Legacy / Misc Pages

- [[findings.md]] — Security/audit findings
- [[overview.md]] — Project overview
- [[concepts/CompilerArchitecture]] — High-level architecture
- [[concepts/LanguageFeatures]] — Language feature list
- [[concepts/memory-safety]] — Memory safety notes
- [[concepts/runtime-sandbox]] — Runtime sandbox notes
- [[concepts/security-audit-scope]] — Security audit scope
- [[concepts/path-traversal-arbitrary-file]] — Path traversal findings
- [[concepts/command-injection]] — Command injection findings
- [[concepts/ffi-object-import]] — FFI object import notes
- [[concepts/StdModuleSigs]] — Std module signatures
- [[sources/AT-language-spec]] — AT language specification
- [[sources/io_test_at]] — io_test.at test summary
