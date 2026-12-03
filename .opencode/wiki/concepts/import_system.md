---
title: Module Import System
tags: [concept, import]
sourceRefs:
- src/main.cpp
- src/object_importer.cpp
- src/semantic.cpp
lastReviewed: 2026-12-04
---

# Module Import System

The `at` import system supports importing `.at` source files, `.o` object files, and `.so` shared libraries.

## Import Forms

### `import 'file.at'` (source import)
1. Compiled in-process to `/tmp/<modname>.o` (or build dir).
2. Imported module's `<modname>_main` is linked into the final executable.
3. Imported on-demand: variable declarations call `<modname>_main()` to get the module object.
4. Supports transitive imports (scans imported AST for nested imports).

### `import 'file.o'` / `import 'file.so'` (object import)
1. Linked directly via `cc`.
2. Must export `<modname>_main` symbol.
3. `.at.sigs` section parsed via `ObjectImporter` → `ATSigReader`.
4. Signatures fed to semantic analyzer for type checking.

## Import-as-Variable

```at
io : import 'io.at'
```

Binds `io` to the address of `io_main` (ptrtoint). Member access `io.$println(x)` desugars to `io.println(io, x)` (module object passed as first/hidden `self` arg).

## Circular Import Detection

Tracked via a `compilingModules` set during AST scanning. Circular imports are detected and rejected with an error.

## Diamond Import Deduplication

Imported object files and init functions are deduplicated by object path so diamond imports (left→leaf, right→leaf) don't pass `leaf.o` to the linker twice, avoiding multiple-definition errors.

## Related Wiki Pages

- [[entities/object_importer]] — ELF object import implementation
- [[entities/main_compiler]] — Import scanning in main.cpp
- [[entities/semantic_analyzer]] — Import symbol resolution
- [[concepts/init_once_guard]] — `<modname>_main` init-once pattern
- [[concepts/dot_self_desugaring]] — `.$` desugaring for module member access
