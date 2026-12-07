---
title: Build Configuration — Flags and Linking
tags: [concept, build, linking]
sourceRefs:
- Makefile
- src/main.cpp
lastReviewed: 2026-12-08
---

# Build Configuration — Flags and Linking

## Compiler Flags

- `CXX = g++`, `LLVM_CONFIG = llvm-config-17`
- `CXXFLAGS = -MMD -I src -I src/generated $(LLVM_CXXFLAGS) -std=c++20 -fexceptions`
- Debug: adds `-g`
- Release: adds `-O2 -flto=auto`
- `LDLIBS = $(LLVM_LIBS) -lelf`

## Linking Modes

### Executables (`cc -no-pie -flto`)

```
cc -no-pie <imported_objs> <main.o> src/at_runtime.cpp -o <output>
```

- `-no-pie`: Position-dependent executable
- `-flto`: Link-time optimization
- `src/at_runtime.cpp` linked for runtime support
- Imported modules linked first (constructors run before main)

### Shared Libraries (`cc -shared`)

```
cc -shared <obj.o> -o <output.so>
```

- PIC code model
- Actual FFI is out of scope; a dedicated FFI module will be introduced later

## Build Targets

- `make` / `make debug` — Build `main` compiler with debug info
- `make release` — Build with `-O2 -flto=auto`
- `make test` — Compile and run all `tests/*.cpp` (15 tests, all pass)
- `make clean` — Remove `.build/`
- `make dump` — Build `dump_ast` tool

## GitHub Actions CI

`.github/workflows/ci.yml` runs on push and pull requests to `main`:

- **Runner**: `ubuntu-24.04` (noble) — LLVM 17 packages are available in Ubuntu
  repos but not yet on Ubuntu 26.04 (resolute)
- **Steps**: checkout (`actions/checkout@v5`, Node.js 24 compatible) → install
  LLVM 17 (`llvm-17`, `llvm-17-dev`, `llvm-17-tools`, `libllvm17`,
  `libelf-dev` from Ubuntu repos) → restore `.build/` cache → **debug inspect** (source tree, missing
  headers, git status) → build debug (`-j$(nproc)`) → **debug failure state**
  (on build failure) → run tests → save `.build/` cache on success
- **Cache key**: hash of `src/**/*.cpp`, `src/**/*.h`, and `Makefile` for
  incremental caching
- **Parallel builds**: `make debug -j$(nproc)` uses all available cores
- **No build artifacts in git**: `.build/`, `main`, `dump_ast`, `*.o`, `*.d`
  are in `.gitignore` and removed from tracking. This prevents stale
  dependency files (`.d`) referencing deleted source headers from breaking
  CI builds.
- **Std modules**: `make test` depends on `$(STD_MODULE_OBJS)` which are
  auto-discovered from `std_modules/*/` subdirectories via Makefile wildcard.
  Each subdirectory has its own Makefile; the top-level Makefile invokes it
  and copies the resulting `<name>.o` to `std_modules/<name>.o`.
  `StdModuleManager::loadFromDirectory("std_modules")` recurses into
  subdirectories to find `std_modules/<name>/<name>.o`.

## Related Wiki Pages

- [[entities/main_compiler]] — Linking in main.cpp
- [[entities/codegen_lower]] — PIC code model for .so output
- [[entities/interpreter]] — Interpreter with ORC JIT, callJitSymbol decimal handling
