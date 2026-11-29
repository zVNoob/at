---
title: Module Import Semantics
tags: [import, linking, modname-main, atsigs]
sourceRefs: [src/main.cpp, src/codegen_lower.cpp]
lastReviewed: 2026-11-30
---

# Module Import Semantics

## Import Patterns

### 1. Bare object import: `'file.o'` or `'file.so'`

```
'std_modules/io/io.o';
```

- Links the `.o`/`.so` file into the final executable
- Requires `<modname>_main` export (verified via ElfReader)
- Symbols from the `.o` file are imported into the semantic scope
- No top-level code execution beyond `<modname>_main` call

### 2. Source import: `mod = import 'file.at'`

```
io = import 'std_modules/io/io.at';
```

- Compiles `.at` to `.o` in `/tmp/` or build directory
- Emits `<modname>_main` in the generated `.o`
- Added to link command
- Module object available for tree-walking interpreter (JIT can't return module objects)

### 3. Variable declaration via import: `IDENTIFIER = import 'file.o'`

```
m = import 'std_modules/io/io.o';
```

- Same as bare object import but assigns to a variable
- Symbol type is `String` ("module")

## Linking Order

1. Imported `.o` files (their constructors / `<modname>_main` run via `main()` trampoline)
2. Main module `.o`
3. `src/at_runtime.cpp` (at_malloc, at_free, at_print_int, etc.)

## Circular Imports

Forbidden — detected during `scanImports()` and aborts compilation.

## See Also

- [[concepts/modname_main]]
- [[concepts/linking]]
- [[entities/main]]
