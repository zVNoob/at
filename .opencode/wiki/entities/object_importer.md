---
title: ObjectImporter
tags: [import, atsigs, elf]
sourceRefs: [src/object_importer.cpp]
lastReviewed: 2026-11-30
---

# ObjectImporter

Reads `.at.sigs` from imported `.o`/`.so` files and converts `ATSigModule` entries to `BinSigDecl` for symbol creation.

## Key Function

`importModule(path, scope)` — Opens an ELF object file, imports all symbols into the target scope, and parses the `.at.sigs` section for template/type lookups.

## See Also

- [[entities/sig_handler]]
- [[entities/semantic]]
- [[concepts/atsigs_v5]]
