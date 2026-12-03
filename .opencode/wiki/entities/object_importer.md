---
title: ObjectImporter — ELF .o/.so Import
tags: [entity, import, elf]
sourceRefs:
- src/object_importer.h
- src/object_importer.cpp
- src/elf_reader.h
- src/elf_reader.cpp
lastReviewed: 2026-12-04
---

# ObjectImporter — ELF .o/.so Import

`src/object_importer.cpp` implements `ObjectImporter`, a `SymbolTable` subclass that imports symbols and signatures from ELF object files (`.o` or `.so`) via their `.at.sigs` section.

## Responsibilities

1. **Open ELF file** via `ElfReader`, read the `.at.sigs` section.
2. **Parse `.at.sigs`** using `ATSigReader` (v1 format) — supports v4/v5/v6 legacy formats as well.
3. **Convert ATSig entries to `BinSigDecl`** for the semantic analyzer and codegen.
4. **Expose CLASS fields** as `BinSigDecl` entries (`<modName>_<fieldName>`).
5. **Handle CLOSURE type entries** in imported signatures.
6. **Import all symbols** into a `SymbolTable` for semantic analysis.

## Key Functions

- `importObjectFile(path)` — Import symbols from an ELF object file. Returns count of symbols imported.
- `signatures()` — Returns `vector<BinSigDecl>` decoded from `.at.sigs`.
- `allSymbols()` — All imported symbols for feeding a semantic analyzer.
- `importedFunctions()` / `importedObjects()` / `isImported(name)` — Symbol query helpers.

## CLASS Field Exposure

CLASS types in `.at.sigs` are exposed as individual `BinSigDecl` entries named `<modName>_<fieldName>`, allowing imported modules to access fields of module object structs directly.

## Related Wiki Pages

- [[entities/sig_handler]] — `.at.sigs` reader/writer
- [[entities/semantic_analyzer]] — Uses imported symbols for type checking
- [[entities/codegen_lower]] — Emits module descriptors for imported modules
- [[concepts/import_system]] — Module import system overview
- [[entities/elf_reader]] — ELF section/symbol reading
