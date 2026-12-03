---
title: main
tags: [compiler-entry, linking, import, modname-main]
sourceRefs: [src/main.cpp]
lastReviewed: 2026-11-30
---

# main (src/main.cpp)

Compiler entry point. Handles argument parsing, import scanning, compilation, and linking.

## Import Scanning (`scanImports`)

Two import patterns are handled:

### Bare import: `'file.o'` or `'file.so'`
- AST: `stmt > expr > IMPORT ['path']`
- Derives modname from filename (strip directory and extension)
- Verifies the `.o`/`.so` exports `<modname>_main` via `ElfReader::symbols()`
- Errors if `<modname>_main` is not found
- Imports symbols into semantic scope via `importModule()`
- Adds `<modname>_main` to `importedObjFiles` for linking

### Variable import: `IDENTIFIER : import 'file.at'` or `IDENTIFIER = import 'file.at'`
- Compiles `.at` to `.o` in `/tmp/` (or build dir with `-B`)
- Emits `<modname>_main` as the entry point
- Imports initialize **on-demand**: variable declarations call `<modname>_main()` to obtain the module object
- Adds `<modname>_main` to `importedObjFiles` for linking
- Circular imports detected and rejected
- Diamond imports deduplicated by object path

## Linking (`linkExecutable`)

Links all imported `.o` files + main `.o` + `src/at_runtime.cpp` via `cc -no-pie -flto`.

**Important**: The `main()` trampoline does **NOT** call all imported `<modname>_main` functions (the initFuncs loop was removed). Imported modules initialize on-demand when their variable declarations execute `<modname>_main()`.

## Main Module Compilation

Passes `baseName` (derived from input file path) as `moduleName` to `CodeGen::compile()`, producing `<baseName>_main`.

## See Also

- [[concepts/modname_main]] — `<modname>_main` convention
- [[concepts/init_once_guard]] — Init-once pattern for imported modules
- [[concepts/import_system]] — Module import system overview
- [[entities/codegen_lower]] — Codegen details
- [[entities/object_importer]] — ELF object import
- [[concepts/build_configuration]] — Build flags and linking
