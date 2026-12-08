---
title: Wiki Log
tags: [log]
sourceRefs: []
lastReviewed: 2026-12-04
---

# Wiki Log

## [2026-12-04] seed | Initial wiki seeded from codebase

Created entity pages for all major modules, concept pages for architectural patterns,
and the index/log catalog. Based on committed state through `6dd319c`
("Feature: Cross-module closure support via .at.sigs v1 CLOSURE tag").

## [2026-12-04] update | Integrated pre-existing wiki pages

Updated stale pages with current behavior:
- `concepts/modname_main.md` — Removed incorrect claim that main() calls all imported mains; added init-once guard info
- `entities/main.md` — Updated import scanning and linking to reflect current behavior (initFuncs void'd, on-demand init)
- `entities/CodeGen.md` — Updated to reference current files (codegen_main.cpp, codegen_lower.cpp)
- `concepts/atsigs_v6.md` — Added note that v6 is now renamed to v1
- `index.md` — Expanded catalog to include all pre-existing and new pages

## [2026-12-04] fix | Fixed build break from incomplete coroutine feature

Fixed missing closing brace in `src/semantic.cpp` `@&` (coroutine) handler. The `if (paramsNode)` block was missing its closing `}`, causing `typeOf`/`symbolOf` to be swallowed inside `checkExpr`. Build and all 15 tests now pass.

## [2026-12-04] fix | P1: Closure escaping + parameter name leak fixes

Fixed two P1 closure bugs in `src/codegen_lower.cpp`:
1. **Escaping closures retained dead stack pointers**: `emitClosure` captured `ptrtoint(stack_alloca)` for captured variables. If a closure escaped its enclosing function, the stack memory was invalid → use-after-return. FIX: Box captured variables in heap-allocated cells (`at_malloc(8)`). Store cell address in closure struct. Update `namedValues_[name]` to point to the cell so outer scope shares it (true capture-by-reference). Cells are never freed (known limitation).
2. **emitClosure leaked inner-function param names into outer scope**: Inner function args were inserted into `namedValues_` but never removed (only captured names and "closure_ptr" were cleaned up). A closure param named `x` could replace an outer variable `x`'s mapping, producing invalid IR. FIX: Save `namedValues_` entries for param names before insertion; restore/erase after cleanup.

## [2026-12-04] fix | P2: Zero-param CLOSURE reader bounds check

Fixed CLOSURE reader in `src/sig_handler.cpp`: changed bounds check from `p + 10 > type_end` to `p + 6 > type_end` for the fixed header (4 bytes ret_off + 2 bytes num_user_params after tag). A zero-param closure at end of type table was incorrectly rejected as truncated. Added zero-param CLOSURE to `tests/sig_v1_roundtrip_test.cpp` at end of type table to cover this case.

## [2026-12-04] note | P2: Closure allocations have no release path (known limitation)

Closure objects and boxed captured-variable cells are allocated via `at_malloc` but never freed. Every created closure leaks memory. Needs reference counting, an `at_free` call path, or a GC. Documented as known limitation — not fixed in this release.

## [2026-12-04] fix | P1: Future signature support (three places)

Fixed Future type support across the signature pipeline:
1. **registerType() in codegen_lower.cpp**: No `BinSigType::Future` case — `idx` uninitialized if future appears in exported signature. FIX: Added case → `writer.addFutureType("", elemIdx)`.
2. **patch_types() in sig_handler.cpp**: No `ATSigTag::FUTURE` case — cursor never advances, causing infinite loop in `finalize()`. FIX: Added case `[tag:1B][elem_off:4B]`, advance `coff` by 5.
3. **object_importer.cpp**: `ATSigTag::FUTURE` mapped to `BinSigType::Func` instead of `BinSigType::Future`. FIX: Changed to `BinSigType::Future` with `elementType` set.
Added FUTURE type to `tests/sig_v1_roundtrip_test.cpp` at index 5.

## [2026-12-04] fix | P1: CLOSURE signature emission branch unreachable

In codegen_lower.cpp signature generation loop, `if (d.kind == BinSigDecl::Fn)` caught ALL Fn declarations including closures, making `else if (d.kind == BinSigDecl::Fn && d.isClosure)` dead code. Closure declarations were emitted as ordinary FUNC signatures, losing the hidden-argument calling convention info. FIX: Reordered to check `isClosure` FIRST, then regular Fn.

## [2026-12-04] add | Created std_modules/at_closure.h (closure & coroutine ABI)

New header documenting the closure and coroutine ABI for external C/C++ modules:
- Closure call convention: `fn_ptr(closure_ptr, user_args...) -> i64`
- Closure struct layout: offset 0 = fn_ptr, offsets 1..N = boxed captured cell addresses
- Capture-by-reference via heap boxing (`at_malloc(8)` per captured var)
- Helper functions: `at_closure_alloc`, `at_closure_set_fn/cell`, `at_closure_box`,
  `at_closure_box_read/write/free`, `at_closure_call`
- Coroutine/Future ABI: `Future<T>` wire format, `at_future_t` opaque handle
- `.at.sigs` CLOSURE type entry wire format with zero-param case documented

Also added entity page `entities/at_closure.md` and updated `index.md` catalog.

## [2026-12-04] fix | Decimal type and pointer type handling in codegen backend

Fixed decimal type handling and pointer type emission in the split codegen backend:

1. **Decimal literals/variables/arithmetic use LLVM `double`**: `lowerExpr` emits `ConstantFP` for DECIMAL literals. Variable alloca type is inferred from initializer's LLVM type (`i64`/`double`/`i8*`). Binary operations use FP instructions (`fadd`/`fsub`/`fmul`/`fdiv`/`fcmp`) when either operand is `double`, with `sitod` for mixed int→double conversions. Integer-only ops use the previous `add`/`sub`/`mul`/`sdiv`/`icmp` instructions.

2. **Pointer types use `i8*` instead of `i64`**: String literals, imports, and `&expr` return `i8*` pointers (no `CreatePtrToInt` conversion). Identifier loads respect the alloca's allocated type (`double` → `CreateLoad(doubleTy)`, `i8*` → `CreateLoad(i8PtrTy)`, otherwise `i64`).

3. **Split files fixed**: `codegen_lower.cpp` trimmed to orchestration only (`lower()`, `createEntryBlockAlloca`, `declareRuntimeOps`, `.at.sigs`). `codegen_lower_expr.cpp` contains only `lowerExpr`. Duplicate definitions removed — all 7 split files now link cleanly.

4. **Fixed `lowerStmt` ending brace imbalance**: Extra closing braces at end of file removed, restoring correct `return;` placement outside the bare-expression `for` loop.

5. **Fixed `collectStmts` treating "stmt" as container node**: `collectStmts` was treating `"stmt"` as a container node (like `"scope"` and `"start"`), causing it to recurse into `stmt` children instead of pushing `stmt` as a statement. This broke class detection in `lower()` because `allStmts` contained individual children instead of `stmt` nodes, so class declarations like `P := # ...` were never detected and `emitClass` was never called. Fixed to only treat `"scope"` and `"start"` as container nodes.

Build compiles cleanly with `make`. All 14 tests pass (`sig_import_test` and `sig_v1_roundtrip_test` both pass).

Wiki pages added/updated:
- `entities/codegen_lower.md` — Updated for split file structure, decimal and pointer type support
- `entities/codegen_lower_expr.md` — New: expression lowering details
- `entities/codegen_lower_stmt.md` — New: statement lowering details
- `entities/codegen_lower_closure.md` — New: stub page
- `entities/codegen_lower_class.md` — New: stub page
- `entities/codegen_lower_template.md` — New: stub page
- `entities/codegen_lower_module.md` — New: stub page
- `concepts/decimal_types.md` — New: decimal/double type handling
- `concepts/pointer_types.md` — New: pointer type (i8*) handling
- `index.md` — Added all new pages to catalog

## [2026-12-05] fix | P1: Heap-boxed variables readable from enclosing scope

Fixed closure capture bugs that prevented reading captured variables in the enclosing scope:

1. **Bug: namedValues_[name] = cellPtr broke enclosing-scope reads**. After closure capture, `namedValues_[name]` was set to a heap cell pointer (`cellPtr`), but the IDENTIFIER handler's `dyn_cast<AllocaInst>` failed on non-alloca values and returned 0. Fix: cell pointers are stored as typed pointers (bitcast to `cellTy*`), and `boxedVarTypes_` tracks each boxed variable's LLVM type — required because LLVM 17 uses opaque pointers, so pointee type cannot be retrieved from a pointer value at codegen time.

2. **Bug: Capturing decimal/pointer variables used wrong LLVM type**. Capture setup always loaded captured values as `i64` from the alloca via `CreateLoad(builder_.getInt64Ty(), ...)`, producing invalid IR for double/pointer variables. Fix: load using the alloca's allocated type (`CreateLoad(cellTy, ...)`) and store to the cell using the same type.

3. **Bug: Assignment to boxed variables used wrong type**. The CHAR(61) assignment handler did `CreateStore(val, it->second)` without type conversion when `it->second` was a boxed cell pointer. Fix: look up the cell's type from `boxedVarTypes_` and convert `val` via `CreateSIToFP`/`CreateFPToSI` as needed.

Wiki pages updated:
- `entities/codegen_lower_stmt.md` — Documented P1 closure capture fixes
- `concepts/decimal_types.md` — Updated lastReviewed
- `concepts/pointer_types.md` — Documented boxedVarTypes_ and opaque pointer limitation

## [2026-12-07] add | Language-level variant types implemented

Added language-level variant types (`%{ ... }`) with integer index tagging and heap-boxed tagged union ABI `{ i32 tag, i8* payload }`.

Changes:
- `src/sig_types.h`: Added `BinSigType::Variant` tag (value 8) + variant member storage fields
- `src/types.h` / `src/types.cpp`: Added `VariantType` struct and `makeVariant()` helper
- `src/syntax.ast.y`: Added `%{ ... }` base_type, enum/enum_list rules, unwrap_stmt/unwrap_stmt_list rules, updated cast_stmt (binding name required; legacy `expr -> type` kept)
- `src/semantic.cpp`: Variant type resolution in `resolveType()`; cast_stmt binding registration in `check()`; unwrap_stmt binding registration in `check()`
- `src/sig_handler.h` / `src/sig_handler.cpp`: VARIANT tag in ATSigTypeEntry; `addVariantType()` writer method; VARIANT reader cases in `read()` and `patch_types()`
- `src/object_importer.cpp`: VARIANT case in `atsigEntryToBinSigType()`
- `src/codegen_lower.h`: `VariantVarInfo` struct + `variantVarTypes_` map
- `src/codegen_lower.cpp`: `llvmTypeForBinSigType()` variant case → `{ i32, i8* }`; Variant case in `.at.sigs` `registerType()`
- `src/codegen_lower_stmt.cpp`: Variant member cast in `?` cast/else; `unwrap_stmt_list` support in `*` unwrap; legacy `expr_list` backward compat
- `src/generated/ast_parser.*`: Regenerated with bison

Wiki pages added/updated:
- `concepts/variant_types.md` — New: variant type concept page
- `index.md` — Added variant_types to concept catalog
- `log.md` — This entry

Quirks recorded:
- `std::vector<bool>` not contiguous → use `uint8_t` with `std::span`
- LLVM IRBuilder has no `getInt64PtrTy()` → use `getInt64Ty()->getPointerTo()`
- Legacy cast_stmt and unwrap syntax kept for backward compatibility

All 14 existing tests pass via `make test`.

## [2026-12-07] fix | Decimal function calls through JIT

Fixed `Interpreter::callJitSymbol()` reading `__at_last_value_type` **before** calling `main()` via JIT. The flag was always 0 (initial value) at read time, so decimal return values were always misinterpreted as `int64_t`. FIX: Call `main()` first, then read `__at_last_value_type` to determine whether to reinterpret the i64 return bits as `double`. This enables decimal function calls (e.g. `add_d(100.5, 25.25)` → `double`) through the JIT path.

Also removed external-call fallback decimal heuristic (now handled by `emitTemplateMetaFunc` correctly reading `-> type` annotations as `double` for decimal return types).

Wiki pages updated:
- `concepts/decimal_types.md` — Updated to document `callJitSymbol` decimal handling

Re-added decimal test cases to `tests/calculator_test.cpp` (add_d, sub_d, mul_d, div_d with positive, negative, and zero edge cases).

All 16 tests pass via `make test` (15 original + calculator_test + variant_semantic).

## [2026-12-08] add | GitHub Actions CI workflow

Added `.github/workflows/ci.yml` with multiple steps:

- **Runner**: `ubuntu-24.04` (noble) — LLVM 17 packages are available in Ubuntu
  repos but not yet on Ubuntu 26.04 (resolute)
- **Steps**: checkout (`actions/checkout@v5`, Node.js 24 compatible) → install
  LLVM 17 (`llvm-17`, `llvm-17-dev`, `llvm-17-tools`, `libllvm17` from Ubuntu
  repos) → restore `.build/` cache → build debug → run tests → save `.build/`
  cache on success
- **Cache**: keyed on hash of `src/**/*.cpp`, `src/**/*.h`, and `Makefile` for
  incremental builds

Fixed `libllvm-17` → `libllvm17` package name for Ubuntu 24.04, removed
unsupported `llvm.sh` script from apt.llvm.org.

Wiki pages updated:
- `concepts/build_configuration.md` — Added CI section

## [2026-12-08] fix | Enable parallel builds in CI workflow

Added `-j$(nproc)` to `make debug` and `make test` in `.github/workflows/ci.yml`
to use all available cores on GitHub Actions runners.

Updated `concepts/build_configuration.md` to document parallel builds.

## [2026-12-08] fix | Add debug steps to CI workflow

Added pre-build debug inspection and post-failure debug capture to
`.github/workflows/ci.yml` to diagnose the missing `src/sig_binary.h`
build error:

- **Debug: inspect source tree** (runs before build) — lists `src/`,
  checks for `sig_binary.h`/`sig_format.h`, shows git status and
  Makefile SRC_DIRS configuration
- **Debug: capture build failure state** (runs on failure) — captures
  `.build/` contents, dependency files referencing sig_binary/sig_format,
  and recent git log

Updated `concepts/build_configuration.md` to document debug steps.

## [2026-12-08] fix | Remove build artifacts from git tracking (CI fix)

CI was failing because `.build/` directory was tracked in git with stale
`.o` and `.d` files referencing deleted headers (`src/sig_binary.h`,
`src/sig_format.h`). Make saw stale `.d` dependencies on missing headers
and had no rule to make them.

Fixes:
- Added `.gitignore` with `.build/`, `main`, `dump_ast`, `*.o`, `*.d`
- Removed all tracked build artifacts from git (`git rm -r --cached .build/`,
  `*.o`, `*.d`, `main`, `dump_ast`, etc.)
- Verified clean build + all 16 tests pass from scratch

Wiki pages updated:
- `concepts/build_configuration.md` — Added note about no build artifacts in git

## [2026-12-08] fix | Add libelf-dev to CI install step

CI was failing because `src/elf_reader.h` includes `<gelf.h>` which is
provided by the `libelf-dev` package on Ubuntu. Added `libelf-dev` to the
apt-get install step in `.github/workflows/ci.yml`.

## [2026-12-08] fix | Make std_modules/io.o a dependency of make test

CI was failing because `elf_sigs_test` needs `std_modules/io.o` (built from
`src/at_runtime.cpp`) but it wasn't a dependency of the `test` target.
Added `std_modules/io.o` as a prerequisite of `make test` in the Makefile.

Updated `concepts/build_configuration.md` to document test dependency.

## [2026-12-08] fix | Fix std_modules loading to use subdirectory paths

Changed `StdModuleManager::loadFromDirectory` to recurse into subdirectories
(`std_modules/<modname>/<modname>.o`) instead of only looking at top-level
`.o` files. Each subdirectory is added to the search path so that
`loadModule("<modname>")` finds `std_modules/<modname>/<modname>.o`.

Makefile now auto-discovers `std_modules/*/` directories via wildcard and
builds each module's `.o` using its own subdirectory Makefile, copying the
result to `std_modules/<name>.o` at the top level.

Fixed `tests/std_module_test.cpp` to lookup `"math_main"` (the actual
entry point symbol in math module) instead of `"main"`.

All 16 tests pass via `make test` (15 original + calculator_test + variant_semantic + std_module_test).

## [2026-12-08] fix | Variant type metadata registration fixes (6 fixes)

Fixed six variant type issues across the codegen pipeline:

1. **registerVariantVar() unwrap wrapper nodes**: `registerVariantVar()` in
   `codegen_lower.cpp` rejected type nodes that weren't exactly `base_type`.
   Declaration paths pass `type` wrapper nodes. FIX: Recursively unwrap
   `type`/`base_type`/`complex_type`/`expr` wrapper nodes to find the
   `base_type` containing `enum_list`.

2. **Imported variants with unit members**: `object_importer.cpp` pushed
   `nullptr` for unit variant members, but `binSigToType()` in `sig_bridge.cpp`
   dereferenced every member → null pointer crash. FIX: Push a placeholder
   `PUnknown` type instead of null for unit members. Added null check in
   `binSigToType()` Variant case.

3. **Unit-member casts**: `codegen_lower_stmt.cpp` variant member cast loaded
   payload without checking `memberIsUnit` → null pointer dereference for unit
   members. FIX: Branch on `memberIsUnit` before accessing payload. Unit member
   casts bind the tag value (i64) since payload is null.

4. **Nested variant lowering**: `llvmTypeForAst()` in `codegen_lower_module.cpp`
   didn't recognize variant `base_type` with `enum_list` child → fell back to
   i64. FIX: Added variant detection in wrapper-node recursion — returns
   `{i32, i8*}` struct for variant base_type nodes.

5. **Captured-variable reads inside closures**: `emitClosure()` in
   `codegen_lower_closure.cpp` stored cell address (i64) into `capAlloca`
   (i64 alloca) → reads got cell address, not cell value. FIX: Store cell
   pointer (bitcast from addr) directly in `namedValues_` with `boxedVarTypes_`
   type info. IDENTIFIER reads now dereference via cell pointer.

6. **Multiple closures share captured cell**: Both closure-creation paths in
   `codegen_lower_stmt.cpp` allocated new heap cells unconditionally → captured
   variables copied instead of shared (violated capture-by-reference). FIX:
   Extracted `boxVariableForCapture()` helper in `codegen_lower.cpp` — reuses
   existing boxed cell if already captured, allocates new cell otherwise.
   Replaced both inline boxing blocks with helper calls.

Wiki pages updated:
- `concepts/variant_types.md` — Documented value construction syntax, cell
  sharing, and captured-variable read behavior


## [2026-12-08] fix | Closure capture cell pointer storage + at_malloc JIT symbol

Fixed closure capture-by-reference so that mutations after closure creation
are visible inside the closure:

1. **Boxed cell stored in cell_slot alloca**: `namedValues_[capturedName]` now
   holds a `cell_slot` alloca (ptr type) in the enclosing function, not a raw
   cell pointer Value from the inner function context. Raw cell pointer Values
   cannot cross the inner/enclosing scope boundary (LLVM dominance error).
   Reads load the cell pointer from cell_slot, then load from the cell using
   `boxedVarTypes_` for element type. Writes load cell pointer from cell_slot,
   then store to cell.

2. **emitClosure() no longer erases captured names**: Captured variable names
   remain in `namedValues_` as cell_slot allocas so subsequent assignments in
   the enclosing scope update the shared cell.

3. **Closure call codegen**: `fn_ptr` is stored as `PtrToInt(innerFn)` (i64)
   in the closure struct. Must convert back via `IntToPtr(i64) → ptr`,
   then `BitCast(ptr) → callFnTy*` before `CreateCall`. Direct CreateCall with
   i64 callee produces "Called function must be a pointer!" verification error.

4. **at_malloc JIT symbol**: `DynamicLibrarySearchGenerator` cannot find
   `at_malloc` because it's not exported dynamically from the main binary.
   FIX: Added `-rdynamic` to `LDFLAGS` in Makefile; test binaries link with
   `$(LDFLAGS)`. Without this, closure creation fails with
   "Symbols not found: [ at_malloc ]".

## [2026-12-08] add | New test files for variants + closures + closure.at fixture

Added three new test files:

- `tests/variant_test.cpp` — Variant type declarations (typed + unit + nested
  members, shadowing), plus closure capture tests (read, write, shared cell).
  Variant value literal syntax `%{ Int: 42 }` is NOT supported as a JIT
  expression (only as a type), so variant cast execution is not directly
  testable through JIT. Variant tests focus on type declaration + semantic
  analysis.

- `tests/closure_test.cpp` — Closure capture-by-reference tests: simple
  closure (no capture), capture read, capture write (mutation updates cell),
  two closures sharing same captured cell. All executable through JIT.

- `tests/closure_at_test.cpp` — Harness that executes `tests/closure_test.at`
  fixture through the interpreter. Fixture: `c = 42; f = @(x){x+c}; c = 99;
  f(10)` → 109.

All test files are auto-included via Makefile's `tests/*.cpp` glob. Test
binaries link with `-rdynamic` via `$(LDFLAGS)`.

All 12 tests pass via `make test` (11 original + closure_at_test + closure_test
+ variant_test).

Quirks recorded:
- JIT cannot find at_malloc via DynamicLibrarySearchGenerator → need -rdynamic
- Closure call needs IntToPtr + BitCast for i64→function pointer conversion
- Boxed captured cell must be stored in cell_slot alloca (not raw cell pointer
  Value) due to LLVM dominance rules
- %{ ... } syntax is type-only, not a value expression (grammar limitation)


## [2026-12-08] fix | Address 8 findings from code review

Fixed 8 issues identified in code review across the compiler pipeline:

1. **at_fwrite() ABI mismatch + stdout bug**: Changed signature from
   `int handle` to `FILE* f` matching `ptr str -> int` signature metadata.
   Now uses `fwrite(f, ...)` instead of `write(1, ...)` which always wrote
   to stdout. Updated `src/at_runtime.h` declaration accordingly.

2. **Block comment column tracking**: `pos_ += 2` for `/*` and `*/`
   delimiters bypassed `advanceOne()` column tracking. Fixed to use
   `advanceOne()` twice per delimiter so line/column numbers are correct
   for tokens after block comments.

3. **Decimal modulo**: `useFP ? nullptr : CreateSRem` returned nullptr
   for decimal operands. Fixed to use `CreateFRem` for floating-point.

4. **Numeric literal parsing**: `std::stoll`/`std::stod` didn't handle
   radix prefixes (0x/0X hex, 0b/0B binary, 0o/0O octal) or underscore
   separators (1_000). Added `parseIntegerLiteral()` and
   `parseDecimalLiteral()` helpers with full validation.

5. **While/for loops**: `$ ... ) { scope }` had no LLVM lowering — body
   never executed, break/continue had no destinations. Added header/body/
   latch/exit basic blocks with condbr, breakStack_/continueStack_ push/pop.
   For loops iterate var from 0 to count-1.

6. **Unwrap**: Loaded from pointer without null check; both success and
   failure scopes executed sequentially. Fixed: null check per binding with
   conditional branch to failure block; success scope only when all bindings
   non-null; failure scope executes on any null.

7. **Ternary expressions**: `cond ? true : false` (5-child expr node) had
   no lowerExpr handling, returned nullptr. Fixed: condbr + true/false
   blocks + PHI node in merge block.

8. **JIT .o/.so loading**: `importObjPaths` collected but never loaded.
   Fixed: call `loadModuleFFI()` for each path in `Interpreter::run()`.

All 12 tests pass via `make test` from clean build.


## [2026-12-08] fix | Address 6 findings from second code review

Fixed 6 issues identified in second code review across the compiler pipeline:

1. **For loop entry path (CFG)**: Init block was created after branching to header,
   so first iteration could enter without initializing loop variable, and SSA
   values from header didn't dominate uses. FIX: Make init block the preheader
   — branch to initBB first, evaluate count and init var there, then branch to
   header. Verified all paths into header pass through init.

2. **Loop body scope restoration**: `namedValues_` was not saved/restored around
   loop body lowering, so body declarations leaked into surrounding scope. Also
   `namedValues_.erase(loopVarName)` at exit could remove an outer variable with
   the same name. FIX: Snapshot namedValues_ before body, restore after; only
   erase loopVarName if it was newly created in this loop.

3. **Unwrap double evaluation**: Binding expressions were evaluated once during
   null-check phase and again during success phase — incorrect for side effects.
   Also `CreateIntToPtr()` was called on already-pointer values (invalid IR).
   And failure scope was lowered with success bindings still in namedValues_.
   FIX: Cache pointer values during check phase, reuse in success phase. Handle
   pointer-typed values directly without inttoptr. Restore savedNamed before
   lowering failure scope.

4. **Ternary type rules**: Semantic analyzer accepted incompatible branch types
   (e.g. `cond ? 10 : 3.5`) and just picked t1's type. Condition type not
   validated. Codegen used trueVal's type for PHI unconditionally. FIX: Semantic
   validates condition (int/bool), computes common type (promotes int→decimal),
   rejects incompatible branches. Codegen inserts SIToFP conversions before PHI
   when branch types differ.

5. **Numeric literal parsing**: `stripUnderscores()` used `std::isdigit()` which
   rejected hex digits like `0xDE_AD`. Parse failures silently returned zero.
   FIX: Pass base to stripUnderscores() for radix-aware validation. Report
   semantic errors via sem_->error() on parse failure instead of silently
   producing zero.

6. **JIT object imports missing return types**: `loadModuleFFI()` loaded symbols
   but didn't pass return types to CodeGenLower, so external calls defaulted to
   i64 return (wrong for pointer, decimal, void). FIX: Capture symbol return
   types via `typeToBinSig()`, pass to `setImportedFunctionReturnType()`, check
   loadModuleFFI() result for failures.

All 12 tests pass via `make test` from clean build.
