---
title: Test Files
tags: [test, testing]
sourceRefs:
- tests/closure_test.cpp
- tests/variant_test.cpp
- tests/closure_at_test.cpp
- tests/closure_test.at
- Makefile
lastReviewed: 2026-12-08
---

# Test Files

## C++ Test Files (auto-discovered via `tests/*.cpp` glob in Makefile)

| File | What it tests |
|------|-------------|
| [[tests/calculator_test]] | Integer and decimal arithmetic operations |
| [[tests/closure_test]] | Closure capture-by-reference: read, write, shared cell, simple closure |
| [[tests/closure_at_test]] | Executes `tests/closure_test.at` fixture through interpreter |
| [[tests/variant_test]] | Variant type declarations (typed + unit + nested + shadowing), closure capture tests |
| [[tests/compile_test]] | Compilation pipeline |
| [[tests/elf_sigs_test]] | ELF signature reading (19 signatures) |
| [[tests/incremental_test]] | Incremental build support |
| [[tests/sig_import_test]] | Signature import |
| [[tests/sig_v1_roundtrip_test]] | `.at.sigs` v1 round-trip encoding/decoding |
| [[tests/std_module_test]] | Standard module loading |
| [[tests/while_codegen_test]] | While loop codegen |
| [[tests/while_interp_test]] | While loop interpretation |

## Fixture Files

### `tests/closure_test.at`

Tests closure capture-by-reference:

```
c = 42;
f = @ (x) { @< x + c; };
c = 99;
result1 = f(10);
result1;
```

Expected: `109` (`10 + 99`, since `c` changed after closure creation and the closure reads the current cell value). Executed via `tests/closure_at_test.cpp`.

## Test Target

The Makefile `test` target compiles every `tests/*.cpp` file, links it against all library objects (except `main.o`), and runs it. New test files are automatically included — no Makefile changes needed.

Test binaries are linked with `-rdynamic` (via `$(LDFLAGS)`) so that JIT-compiled code can resolve `at_malloc` from the main binary for closure cell allocation.

## Related Wiki Pages

- [[concepts/closure_support]] — Closure capture-by-reference semantics
- [[concepts/variant_types]] — Variant types (`%{ ... }`)
- [[entities/interpreter]] — Interpreter JIT path and at_malloc symbol registration
- [[entities/codegen_lower]] — LLVM codegen including closures and variants
