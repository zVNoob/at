---
title: SemanticAnalyzer
tags: [semantic, types, import, symbols]
sourceRefs: [src/semantic.cpp]
lastReviewed: 2026-11-30
---

# SemanticAnalyzer

Performs semantic analysis on the AST: type resolution, symbol table management, import handling.

## Import Handling

`importModule(path, scope)` — Reads `.o`/`.o` file symbols via `ObjectImporter`, inserts them into the target scope, and parses `.at.sigs` section for template/type lookups.

`lookupTemplate(name)` — Searches imported `.at.sigs` modules for template declarations.

## See Also

- [[entities/object_importer]]
- [[entities/sig_handler]]
- [[concepts/module_import]]
