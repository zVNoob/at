---
title: main.cpp — Compiler Entry Point
tags: [entity, main, driver]
sourceRefs:
- src/main.cpp
lastReviewed: 2026-12-04
---

# main.cpp — Compiler Entry Point

`src/main.cpp` is the `at` compiler driver. It parses, analyzes, codegens, and links `at` source files.

## Modes

- **Interpret mode** (default): Parse → semantic analyze → tree-walking interpreter → print result.
- **Compile mode** (`--compile` / `-c`): Parse → semantic analyze → LLVM codegen → ELF `.o` → `cc` link → executable.
- **Emit object** (`--emit-obj`): Compile to `.o` only, no linking.
- **No main** (`--no-main`): Suppress `main()` trampoline emission (for imported modules).

## Import Scanning

Scans the AST for `import 'file'` statements:
- `.at` files: Compiled in-process to `/tmp/<modname>.o` (or build dir), imported on-demand.
- `.o`/`.so` files: Linked directly; must export `<modname>_main`.
- Circular imports detected and rejected.
- Diamond imports (left→leaf, right→leaf) deduplicated so `.o` files aren't linked twice.

## Linking

**Executables**: `cc -no-pie -flto <imported_objs> <main.o> src/at_runtime.cpp -o <output>`
- `main.o` links `src/at_runtime.cpp` for runtime support.
- Imported modules linked first (their constructors run before main).

**Shared libraries** (`.so`): `cc -shared <obj.o> -o <output.so>` (PIC code model).

## Related Wiki Pages

- [[entities/codegen_lower]] — Codegen details
- [[entities/semantic_analyzer]] — Semantic analysis
- [[concepts/import_system]] — Module import system
- [[concepts/build_configuration]] — Build flags and linking
