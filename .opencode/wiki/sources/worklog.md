---
title: WORKLOG.md — Project History
tags: [source, history]
sourceRefs:
- WORKLOG.md
lastReviewed: 2026-12-04
---

# WORKLOG.md — Project History

External source: `WORKLOG.md` in the project root. Contains the session-by-session development history of the `at` compiler project.

## Key Sessions

- **Session 12 (2026-11-03)**: Function-as-object codegen + LTO. Functions as separate ELF symbols with ExternalLinkage; `-flto` support.
- **Session 9**: Self-referencing `@$`/`#$` + semantic improvements.
- **Session 8**: Unwrap with derived-name binding.
- **Session 7**: Grammar coverage gap analysis; semantic pass to cover all grammar features.
- **Session 6**: Opaque-handle ABI + IR-level prefixing.
- **Session 5**: io std module as standalone C/C++ folder.
- **Session 4**: Bare `@<;` (void return).
- **Session 3**: Return type inference for functions.
- **Session 2**: Signatures wired end-to-end (`.at.sigs` pipeline, `sig_bridge`, `ObjectImporter`).
- **Session 1**: BigInt, sig_binary, sig_format, type system.

## Major Features (in order added)

1. Lexer, parser, BigInt, typeof, bool=int, interpreter
2. `.at.sigs` binary format + `ObjectImporter` + `sig_bridge`
3. Return type inference, `@<;` void return
4. Opaque-handle ABI, IR prefixing, io std module
5. Function-as-object codegen, LTO
6. `.at.sigs` v1 format, CLOSURE type, `FutureType`
7. Closure/currying with capture-by-reference
8. Import-as-variable, `.$` desugaring, init-once guards

## Related Wiki Pages

- [[entities/at-compiler]] — Project overview
