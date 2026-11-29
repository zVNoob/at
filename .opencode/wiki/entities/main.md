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
- Adds `<modname>_main` to `importedInitFuncs` for linking
- Imports symbols into semantic scope via `importModule()`

### Variable import: `IDENTIFIER = import 'file.at'`
- Compiles `.at` to `.o` in `/tmp/` or build dir
- Emits `<modname>_main` (was `{modName}_init`)
- Adds `<modname>_main` to `importedInitFuncs`

## Linking (`linkExecutable`)

Links all imported `.o` files + main `.o` + `src/at_runtime.cpp` via `cc -no-pie`.

## Main Module Compilation

Passes `baseName` (derived from input file path) as `moduleName` to `CodeGen::compile()`, producing `<baseName>_main`.

## See Also

- [[concepts/modname_main]]
- [[concepts/module_import]]
- [[entities/codegen_lower]]
- [[entities/object_importer]]
