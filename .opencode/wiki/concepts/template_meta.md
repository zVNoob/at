---
title: Template Meta Functions
tags: [concept, template, codegen]
sourceRefs:
- src/codegen_lower.cpp
- src/sig_handler.cpp
- src/semantic.cpp
lastReviewed: 2026-12-04
---

# Template Meta Functions

Template functions in `at` are emitted as separate ELF symbols with `_meta` suffix, enabling type erasure and cross-module template lookup.

## Symbol Naming

- Template meta functions: `<name>_meta` (ExternalLinkage)
- Regular functions: `<name>` (may be inlined into `main`, not separately linkable)

## Type Erasure

Template meta functions use type erasure via `*_meta` + RTTI + `.at.sigs`. RTTI pointers stored in `.rodata.rtti`.

## Template Parameters

In v1 `.at.sigs` format, template parameters are **index-only** — parameter names are synthesized as `T0`, `T1` in `binSigDeclToSymbol`. The `.at.sigs` stores TEMPLATE_PLACEHOLDER and TEMPLATE type records referencing the function's FUNC type.

## Codegen

1. First pass: Emit classes (from `ALIAS_PUBLIC`/`ALIAS_PRIVATE` with `class` node).
2. Second pass: Emit template meta-functions (from `anonymous_template` node).
3. Each meta function is a separate LLVM function → LTO can devirtualize and inline across calls.

## Related Wiki Pages

- [[entities/codegen_lower]] — `emitTemplateMetaFunc` implementation
- [[entities/sig_handler]] — TEMPLATE/TEMPLATE_PLACEHOLDER type entries
- [[entities/semantic_analyzer]] — `lookupTemplate` for cross-module template lookup
- [[concepts/at_sigs_format]] — TEMPLATE type wire format
