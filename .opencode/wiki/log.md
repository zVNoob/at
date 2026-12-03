# Wiki Log

## [2026-11-30] seed | Initial wiki structure
Created index.md with entity, concept, and source pages.

## [2026-11-30] ingest | modname_main implementation
Documented `<modname>_main` symbol convention for Lua-style module importing across codegen_lower, codegen_main, main, and io_module.

## [2026-11-30] seed | Wiki structure created
Created index.md, log.md, 8 entity pages, 4 concept pages, and 1 source page covering the `<modname>_main` implementation.

## [2026-11-30] ingest | Lua-style module access
Updated io_module entity and modname_main concept to document Lua-style module
object pattern: io_main() returns io_module_t struct with function pointers.
Member access (io.println, io.stdout.write, io.stdout.flush) resolved to
external symbols io_println, io_stdout_write, io_stdout_flush.

## [2026-12-01] fix | P1: Import now calls <modname>_main() instead of taking its address
In `codegen_lower.cpp` lowerStmt(), the `IDENTIFIER : import 'file.o'` path now
calls `<modname>_main()` and stores its return value (the module object pointer)
into the variable's alloca, instead of storing `ptrtoint(@<modname>_main, i64)`
(the function's own address). This makes the imported variable contain the
module object, as expected by the Lua-style module table pattern and `.$` syntax.

## [2026-12-01] fix | P1: v6 module type metadata retained and exposed on import
- `ATSigModule` gained `main_type_index` and `main_name` fields to retain
  v6 header values previously discarded by `ATSigReader::read()`.
- `ObjectImporter` v6 branch now follows `main_type_index` → FUNC type → return
  type → CLASS type, and exposes each CLASS field as a `BinSigDecl` (named
  `<modName>_<fieldName>`, e.g. `io_println`) with proper function signature.
- Removed leftover `DEBUG READER` stderr output from `sig_handler.cpp`.
- All 14 tests pass via `make test`; `io_test.at` end-to-end works.

## [2026-12-01] fix | v6 reader bounds-check main_name before reading
`ATSigReader::read()` checked that at least `sizeof(ATSigHeader<0>)` bytes
were present (covering magic through `main_name_len`), but did not verify
that `main_name_len` bytes remained before constructing
`std::string(p, main_name_len)`. A blob with a valid fixed-size header but
a `main_name_len` extending past the input caused an out-of-bounds read.

Add an explicit bounds check before reading `main_name`, returning false
with a diagnostic if the name is truncated.

## [2026-12-01] fix | P1: v6 entry-point metadata passed explicitly to finalize()
`ATSigWriter::finalize()` now takes explicit `main_name` and
`main_type_index` parameters instead of inferring them from insertion
order (first decl name / first type offset). `CodeGenLower` passes
`<modname>_main` as `main_name` and registers/captures its FUNC type
index. If `<modname>_main` is not in `sigs_`, a default `func() -> int`
type is registered. This ensures the v6 header entry-point metadata
correctly describes the module entry point, which the importer relies
on (`main_type_index` → FUNC → return type → CLASS).

## [2026-12-01] fix | P1: JIT import path passes <modname>_main as initFuncName
`Interpreter::run()` now passes `modName + "_main"` as `initFuncName`
to `lower_->lower()` when compiling imported `.at` modules for JIT.
Previously the default empty string was used, so the entry-point
function was named `""` and did not match what the main module expects
to call (`<modname>_main`).

## [2026-12-01] fix | P1: ThreadSafeModule uses interpreter's LLVM context
`Interpreter` created `ThreadSafeModule` with a fresh
`std::make_unique<llvm::LLVMContext>()` instead of its own
`jitContext_`. Since `CodeGenLower` builds modules using `jitContext_`,
the module's context and `ThreadSafeModule`'s context didn't match — a
lifetime/ownership problem.

Fix:
- Changed `jitContext_` from `unique_ptr<LLVMContext>` to
  `unique_ptr<orc::ThreadSafeContext>`, wrapping a single
  `LLVMContext` shared between `CodeGenLower` and all
  `ThreadSafeModule` wrappers.
- `CodeGenLower` now receives `*jitContext_->getContext()`.
- All three `ThreadSafeModule` creation sites (`jitModule`, `run()`
  import loop, `run()` main module) now use `*jitContext_` instead of
  creating a new context.

## [2026-12-02] fix | P1: Semantic type-checking for imported module calls using .at.sigs data
The semantic analyzer now uses `.at.sigs` data to type-check calls to
imported module functions, closing a gap where all imported module calls
passed without type validation.

Changes:
- Added `moduleVarToModName_` map to track variable→module name mapping
  during declaration of `io : 'std_modules/io/io.o';`
- Added `resolveImportedModuleMember()` which follows v6 header metadata
  (`main_type_index` → FUNC → return type → CLASS) to find a module
  member's function type from .at.sigs CLASS data
- Added `binSigTypeToAstType()` helper to convert ATSigTypeEntry to AST
  TypePtr recursively
- Dot member access: when base type is "module" (imported), resolves the
  member from .at.sigs and returns its function type
- `.$` desugaring: doesn't add self as first arg (the .at.sigs function
  type doesn't include self)

Now catches type errors:
- `io.println(42)` → argument 1: expected 'string', got 'int'
- `io.println()` → function expects 1 argument(s), got 0
- `io.println("a","b")` → function expects 1 argument(s), got 2
- `math.add("hello", 42)` → argument 1: expected 'int', got 'string'

All 14 tests pass via `make test`; `io_test.at` end-to-end works.

## [2026-12-02] fix | P2: ATSigWriter::finalize() translates type index to byte offset
`ATSigWriter::finalize()` was writing the type-table INDEX directly into
the v6 header `main_type_off` field, but that field is an absolute byte
offset. The reader's `resolveAbsOffset()` maps byte offsets back to type
table indices, so a nonzero index (e.g. 2) wouldn't match any entry and
fell back to type index zero — silently breaking entry-point metadata
whenever the entry-point type wasn't first in the type table.

Fix: In `finalize()`, translate `main_type_index_arg` through
`type_entry_offsets_[main_type_index_arg]` (which `correct_offsets()` has
already converted to absolute byte offsets) before writing to the header.

Add `tests/sig_v6_roundtrip_test.cpp`: builds a `.at.sigs` blob where the
entry-point type is deliberately at index 2 (not 0), reads it back, and
verifies `main_type_index` correctly resolves to index 2.

All 15 tests pass via `make test`.

## [2026-12-02] fix | P1: AOT module initializers execute twice
The `main()` trampoline called every imported `<modname>_main` function
(discarding return values), AND each imported variable declaration also
called `<modname>_main()` to obtain the module object. Both paths
executed the module's top-level statements, causing double initialization
of imported modules (and repeated initialization for transitive imports).

Fix: Removed the `initFuncs` calling loop from the `main()` trampoline in
`codegen_lower.cpp` `lower()`. Imported modules now initialize exactly
once, on-demand when their variable declaration executes
`<modname>_main()` to get the module object.

All 15 tests pass via `make test`; `io_test.at` end-to-end works.

## [2026-12-02] fix | P1: Diamond imports link the same object file twice
When `left.at` and `right.at` both import `leaf.at`, `scanImports()` in
`main.cpp` pushed `leaf.o` to `importedObjFiles` (and `leaf_main` to
`importedInitFuncs`) twice — once when first discovered, once as a cache
hit from the second importer. The linker then received `leaf.o` twice,
producing `multiple definition of 'import_dia_leaf_main'` errors for
leaf's exported symbols.

Fix: After `scanImports()` completes, dedupe `importedObjFiles` and
`importedInitFuncs` in parallel by obj path (same path always maps to the
same modName/init func), preserving order and alignment. Both vectors
feed codegen (`cg.compile`) and linking (`linkExecutable`), so deduping
once covers both.

Verified: fresh compile of `import_dia_main.at` (left→leaf, right→leaf)
fails before fix with `multiple definition of import_dia_leaf_main`,
succeeds after fix.

All 15 tests pass via `make test`.

## [2026-12-02] fix | P1 B: <modname>_main made init-once to prevent double runtime initialization
Even with link-time dedup (Fix A), `leaf_main()` could still run twice at
runtime: once from `left_main()`'s import declaration and once from
`right_main()`'s import declaration in a diamond import graph.

Fix: In `codegen_lower.cpp` `lower()`, the non-main module path now wraps
`<modname>_main` with an init-once guard. Two internal globals are emitted
(`<modname>_init_flag` i1, `<modname>_init_cache` i64) plus entry/init/cached
basic blocks. The first call runs the module body, caches the module object
pointer, and sets the flag; subsequent calls return the cached pointer
without re-executing top-level statements. No call-site changes needed —
import declarations in `lowerStmt()` already call `<modname>_main()`.

Verified: `nm` shows `<modname>_main_init_flag` and `<modname>_main_init_cache`
globals in compiled modules. All 15 tests pass via `make test`.

## [2026-12-03] feature | Closure support with capture-by-reference
Function literals that reference variables from enclosing scopes are now
compiled as heap-allocated closure structs `{ fn_ptr, captured_addr_0, ...,
captured_addr_N }` returned as an i64 pointer. Closure calls use the convention
`fn_ptr(closure_ptr, user_args...) -> i64`, passing the closure struct
pointer as the first (hidden) argument. The inner function extracts captured
variable addresses from `closure_ptr` via GEP at offset 1..N, then loads/stores
from those addresses. Changes to captured variables after closure creation are
visible inside the closure, and vice versa.

Changes:
- `src/codegen_lower.h`: Added `capturedVarOffsets_` map (var name → closure
  field offset); cleared on `resetModuleState()`.
- `src/codegen_lower.cpp`: Capture sites store `ptrtoint(alloca_addr)` instead
  of loaded values. `emitClosure()` stores addresses at closure offsets,
  records offsets in `capturedVarOffsets_`, and sets up the inner function to
  extract addresses from `closure_ptr`. `lowerExpr()` IDENTIFIER checks
  `capturedVarOffsets_` first for closure-based loads; `lowerStmt()` CHAR(61)
  checks it first for closure-based stores. Both `emitClosure` call sites
  save/restore `namedValues_` for captured vars so the outer scope can still
  reference them after `emitClosure` returns.
- `src/codegen_lower.cpp` `resetModuleState()`: clears `capturedVarOffsets_`.

No changes to `src/types.h` or `src/semantic.cpp` — closure type detection
remains the same; only codegen changed (address vs. value storage).

Verified: `tests/closure_test.at` —
`c = 42; f = @(x) { @< x + c; }; c = 99; f(10);` exits with code 109
(= 10 + 99), confirming capture-by-reference. `c = 42; f = @(x) { @< x + c; };
f(10);` exits with code 52 (= 10 + 42) when no reassignment occurs. All 14
tests pass via `make test`; `io_test.at` end-to-end works.
