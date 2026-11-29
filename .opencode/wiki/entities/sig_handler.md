---
title: SigHandler
tags: [atsigs, binary-format, reader-writer]
sourceRefs: [src/sig_handler.h, src/sig_handler.cpp]
lastReviewed: 2026-11-30
---

# SigHandler

`ATSigReader` and `ATSigWriter` for the v5 packed binary `.at.sigs` format.

## Format

- Magic: `ATSG` (4 bytes)
- Version: 5 (uint32)
- Little-endian encoding
- TLV records for types and declarations
- Template meta functions emitted as `<name>_meta` symbols; regular functions as `<name>`

## See Also

- [[concepts/atsigs_v5]]
- [[entities/object_importer]]
- [[entities/codegen_lower]]
