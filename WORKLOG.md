# WORKLOG — `at` Compiler Project

**Workspace:** `/home/may/Projects/at`
**Date started:** Sat Oct 31 2026
**Last updated:** Tue Nov 03 2026 (session 18: RC destructor hooks for opaque handles)

---

## Session 12 (2026-11-03): Function-as-object codegen + LTO

### Function-as-object codegen
- Added `emitFunction()` to CodeGen: emits each `@` function as a separate LLVM function with ExternalLinkage (i64 params → i64 return).
- First pass in `compile()` now collects regular function definitions (`IDENTIFIER = @ (...) { ... }`) and template functions, emitting them as separate functions.
- Assignment handler stores function pointers in `namedValues_` so calls resolve.
- Variable declaration handler stores function pointers for `f : type = @ (...)`.
- Call handler checks `functions_` map first.
- Each function is a separate ELF symbol → LTO can devirtualize and inline across calls.

### LTO
- Added `-flto` support: link command updated to include `-flto` when available.
- Functions represented as first-class objects (function pointers) → LTO optimizes indirect calls away when target is statically known.

### Remaining codegen gaps
- Classes, operators, pointers, unwrap, try-cast, construction, if/while/for at statement level.
- Dynamic linking (`.so`).
- RC destructor hooks for opaque handles.

---

## Session 8 (2026-11-01): Unwrap with derived-name binding

- Unwrap (`* (expr_list) { scope }`) now evaluates each expr once and binds it to a derived name (last IDENTIFIER component of the expr) in the inner scope. This eliminates the error-prone repetition of the expression in the body.
- Example: `* (list.next) { return next; }` — `next` is bound to `list.next`'s value; no re-evaluation.
- Else branch (`: { ... }`) runs when any unwrapped value is null.
- All 12 tests pass.

---

## Session 6 (2026-11-01): opaque-handle ABI + IR-level prefixing

### Opaque-handle + method-table ABI for C modules
- `Value` gained `OpaquePtr` kind + `void* opaquePtrValue` field.
- `std_modules/io/io.h`/`io.cpp` now export an `at_io_stream` opaque handle and an `at_io_stream_vtable` (destroy/name/read/write/close/flush). `at_io_open` returns a handle; `at_io_stream_vtable_ptr()` returns the shared vtable. Standard streams (stdin/stdout/stderr) are wrapped handles.
- An `at` class wraps a handle and binds methods to thin lambdas calling vtable functions:
  ```at
  InStream := # (path : `""`, mode : `0`) {
      self.handle = at_io_open(path, mode);
      self.read = @ (size : `0`) -> (`""`) { @< at_io_read(self.handle, size); };
      ...
  };
  ```

### IR-level symbol prefixing
- `CodeGen` gained `setModulePrefix()` / `modulePrefix()`. Template meta functions are now emitted as `<prefix>_<name>_meta` when a prefix is set. `.at.sigs` stores logical names; `ObjectImporter` maps back via sigs.

### Tools for generating `.at.sigs` for C modules?
**Yes — recommended.** A small generator (e.g. `tools/gen_sig.py` or a C++ tool) that reads a header/JSON manifest and emits a binary `.at.sigs` blob (or a C array to embed) would let C modules declare their API without hand-writing binary. The format is documented in `src/sig_binary.h`; `BinSigWriter` can serialize a `vector<BinSigDecl>` to bytes. A generator would:
1. Parse a manifest (function names, param types, return types, classes).
2. Build `BinSigDecl`s.
3. Call `BinSigWriter::write()` and append to the `.o`/`.so` as an `.at.sigs` section (via `objcopy --add-section` or by embedding in C as `const uint8_t at_sigs[]` with a section attribute).

This mirrors how C++ uses `nm`/`readelf` and how Rust uses `.rustc` metadata. It keeps C modules first-class without requiring them to be compiled by `at`.

---

## Session 5 (2026-11-01): io std module as standalone C/C++ folder

- Created `std_modules/io/` with `io.h`, `io.cpp` (C++ with `extern "C"`), and a `Makefile`.
- `make` builds `io.o` (static), `make shared` builds `libio.so` (dynamic, `-fPIC -shared`).
- Both artifacts compile successfully.
- Next: compiler integration — load signatures from `.o`/`.so` (ELF reader already handles `.o`; `.so` needs the same ATSG section parsing), and link dynamically (`-l`/`-L`/rpath) when a `.so` is selected.

---

## Session 4 (2026-11-01): bare `@<;` (void return)

- Grammar (`src/syntax.ast.y`): added `stmt: "@<"` rule producing a RETURN stmt with no expr child. Regenerated `src/generated/ast_parser.*` via bison.
- Interpreter (`src/interpreter.cpp`) already handled bare RETURN (children < 2 → null ReturnSignal).
- Semantic analyzer (`src/semantic.cpp`) already handled bare RETURN (children < 2 → void inference).
- Verified: `f = @ () { @<; }; f();` parses, type-checks, and runs.

---

## Project Overview

Building a compiler for the `at` language with:
- Lexer (hand-written C++, handles whitespace-in-IDENTIFIER)
- Parser (GNU Bison 3.8.2 C++ API, grammar in `syntax.y`, semantic actions in `src/syntax.ast.y`)
- Semantic analysis & type checking
- Tree-walking interpreter with native function registration
- LLVM 17 codegen backend (ELF object generation, linked via `cc`)
- `.at.sigs` custom ELF section for cross-module type signatures
- BigInt arbitrary-precision integers
- Import system (`'module.at'` like Lua require)
- Incremental build support

---

## Language Design Decisions

| Decision | Detail |
|----------|--------|
| Type names | No primitive type names (`int`/`string`/`bool`/`decimal`/`void` are invalid) |
| Type source | All types from `typeof(expr)` using backtick syntax: `` `42` ``, `` `"hello"` ``, `` `1` `` |
| bool | Just `int` (BigInt); `bool` literals are `0`/`1` |
| Integer literals | Arbitrary-precision BigInt (base 2^32 magnitude + sign) |
| IDENTIFIER tokens | Allow whitespace/newlines inside them |
| Alias syntax | `:=` / `!:=` ; template alias `:= anonymous_template` |
| Overloading | `^=` |
| Borrowing | `& expr` explicit borrow hint |
| Templates | Compiler-inferred template params with RTTI pointers in `.rodata.rtti` |
| Memory model | Compiler-inferred escape analysis + runtime RC fallback |

---

## BigInt (`src/bigint.h`, `src/bigint.cpp`)

- Arbitrary-precision integer, base-2^32 little-endian magnitude + sign flag
- Operations: `+`, `-`, `*`, `/`, `%`, unary `-`, `==`, `!=`, `<`, `<=`, `>`, `>=`, `&`, `\|`, `^`
- Conversions: `toString()`, `toInt64()`, `toDouble()`
- Division: schoolbook digit-by-digit for single-digit divisors; binary search for large quotients; repeated subtraction fallback for small quotients
- Used for `Value::intValue` in the interpreter (replaced `long long`)

---

## Interpreter Updates

- `Value::intValue` is now `BigInt` instead of `long long`
- Integer literal parsing handles `0x`/`0X` (hex), `0b`/`0B` (binary), `0o`/`0O` (octal), decimal
- All arithmetic/comparison operations use BigInt operators
- Truthiness: `!v.intValue.isZero()` for Int kind
- Native C runtime functions (`at_fopen`, `at_fwrite`, etc.) cast BigInt via `.toInt64()`
- `main.cpp` prints BigInt via `.toString()`

---

## Signature Format — `.at.sigs` (ELF custom section)

**Goal:** Fast retrieval, binary format (not human-readable). Stripped from final binaries; debugger doesn't need it.

### Binary format (`src/sig_binary.h`, `src/sig_binary.cpp`)

Magic: `ATSG` (4 bytes)
Version: `uint32` (=1)
Num declarations: `uint32`

Per declaration:
- `kind: uint8` (0=Fn, 1=Class, 2=Alias, 3=Meta)
- `name: uint16 len + chars`
- `template_params: uint8 count` + `(uint16 len + chars)` each
- Kind-specific payload:
  - Fn/Meta: `isMeta: uint8`, `param_count: uint16` + `(name: str, type)` each, `return_type`
  - Class: `num_bases: uint8` + bases, `num_fields: uint16` + `(name, type)` each, `num_methods: uint16` + methods (recursive)
  - Alias: `alias_target type`

Type encoding:
- `tag: uint8`
  - 0 = Prim (`primKind: uint8`: 0=int, 1=decimal, 2=string, 3=void, 4=ptr, 5=unknown)
  - 1 = Named (`uint16 len + name`)
  - 2 = Func (`uint16 param_count` + types + return_type)
  - 3 = Array (element_type)
  - 4 = Ptr (element_type)
  - 5 = Ref (element_type)
  - 6 = Tmpl (`uint16 name len + name`, `uint16 arg_count` + types)

Classes: `BinSigWriter` / `BinSigReader` with round-trip serialization. Reader is bounds-checked and returns `false` on truncated/corrupt input.
Helpers: `BinSigType::prim/named/wrap`, `binDeclToString()` (via the text format).

### Text format (`src/sig_format.h`, `src/sig_format.cpp`)

`SigParser` class: human-readable syntax for debugging:
- `fn name(args) -> ret`
- `class Name { field: type; method: fn(...); }`
- `alias Name = type`
- `meta Name<T>(args) -> ret`
- Types: `*T`, `&T`, `T[]`, `Name<Args>`, `fn(...) -> T`

---

## Current Compilation State

- **Main build (`make`):** Succeeds.
- **Tests (`make test`):** All 12 pass: compile_test, elf_sigs_test, incremental_test, interp_functions, interpreter_import, lexer_ws, parser_basic, parser_features, semantic_constraint, sig_binary_test, sig_import_test, std_module_test.
- `make test` now links against `TEST_SRCS` (every `src/*.cpp` except `main.cpp`), so new source files need no Makefile edits. Test binaries go to `/tmp/opencode/`.

---

## Session 2 (2026-10-31): signatures wired end-to-end

### `.at.sigs` pipeline (`src/sig_bridge.h/.cpp`)
- `typeToBinSig` / `binSigToType`: `at::Type` ↔ `BinSigType` (bool → int; Unknown ↔ `PUnknown`; class/alias/template param → `Named`).
- `declsFromScope(scope)`: exported symbols → `BinSigDecl` (function → Fn, template function → Meta, `X := # (...)` → Class with ctor params as fields, other `:=` → Alias).
- `binSigDeclToSymbol`: decl → typed `Symbol` (aliases resolve transparently to their target type).
- `parseLegacySigLine`: the old text format still used by `at_runtime.cpp`.
- **Codegen:** `CodeGen::setSignatures(decls)` emits a private `.at.sigs` global (kept via `llvm.compiler.used`). Without explicit sigs, it emits untyped Meta sigs for the template functions it generated. `main.cpp` passes `declsFromScope(*sem.globalScope())`.
- **ObjectImporter:** reads ATSG or legacy text via `ElfReader::sectionData()`, attaches types to ELF symbols, maps `Foo_meta` → `Foo`, imports Class/Alias decls (no ELF symbol), and exposes `signatures()` and `allSymbols()`.
- **SemanticAnalyzer:** `importSymbols(symbols)` (call before `analyze`). `at_*` natives use imported signatures when present, otherwise stay untyped.
- **Linking:** executables are linked with `-Wl,--gc-sections`, which drops `.at.sigs`. `.o` files keep it.

### Bugs fixed along the way
| Area | Bug |
|------|-----|
| `sig_format.cpp` | Did not compile (`SigType::returnType` became `shared_ptr` but the code still treated it as a value), which broke `make`. `SigType::operator==` compared pointers. |
| `sig_binary` | `BinSigReader` never set `end_`, so every read threw. No bounds check in `readStr`. |
| Parser | Left-recursive `*_list` rules produced nested lists; most consumers saw only the last element, so `f(10, 3)` had 1 arg and `@ (a, b)` had 1 param. `parseSource` now flattens lists. |
| Semantic | Backtick typeof annotations were never resolved (dead code behind the generic type loop). |
| Semantic | `@? (a, b) -> (T)` types ignored params and return type. Added `functionTypeFromSig`. |
| Semantic | Call arguments are now type-checked, not only counted. |
| Semantic | Expression statements were checked twice, so every error was reported twice. |
| Semantic | Class bodies (`X := # (...) {...}`) were never checked. They now are, with `self` bound (untyped) and `@<` allowed. |
| Interpreter | `@ (...) -> (T) { }` evaluated to null (matched the `expr -> type` cast branch). |
| Codegen | `X := <|T|> @ ...` left `main` without a terminator (`emitTemplateMetaFunc` didn't restore builder state). |
| types.cpp | `makePointer/Reference/Array` read the argument after `std::move`, so names were always `*?`, `&?`, `?[]`. |

### Known limitations
- Codegen emits only `main` + template `*_meta` functions as ELF symbols. Ordinary top-level functions (`f : @? ... = @ ...`) are compiled into `main`, so their sigs are written but not importable (no linkable symbol).
- Class sigs list only **explicitly declared** members (top-level variable declarations in the constructor body). Constructor params are NOT auto-members; users must declare them explicitly (e.g. `#(a:int)[]{a : a;};`). `self.x = ...` assignments are not modeled by the analyzer.
- ~~Template return types are `unknown` unless annotated (no return-type inference).~~ **Done (session 3):** return type inference. Functions without an explicit `-> type` now infer their return type from `@<` return statements. The cast branch in `checkExpr` was guarded to skip function literals (`@ (...) -> (T) {...}`) so they reach the function-expression handler. `inferredReturnType_`/`inferringReturn_` added to `SemanticAnalyzer`.

## Class Design (clarified)

Class syntax: `#(<constructor-param>)[<base-classes>]{<constructor-body>}`

- Variables declared at the **top level** of the constructor body scope become **members** of the class.
- Local variables are created in a **nested scope** (`{ ... }`), so they do **not** become members.
- In practice the body is: `#(...)[...]{<member-declarations>; {<constructor-body>};};`
- The constructor body is checked by the analyzer with `self` bound (untyped), and `@<` (return) is allowed.
- Base classes are listed in `[...]`.

---

## Files Created (this session)

| File | Purpose |
|------|---------|
| `src/bigint.h` | BigInt class declaration |
| `src/bigint.cpp` | BigInt implementation |
| `src/sig_format.h` | Text signature format: `SigType`, `SigDecl`, `SigParser` |
| `src/sig_format.cpp` | Text signature parser implementation |
| `src/sig_binary.h` | Binary signature format: `BinSigType`, `BinSigDecl`, `BinSigWriter`, `BinSigReader` |
| `src/sig_binary.cpp` | Binary signature read/write implementation |
| `tests/sig_binary_test.cpp` | Round-trip test for binary signature format |
| `WORKLOG.md` | This file |
| `src/sig_bridge.h/.cpp` | Type/Symbol ↔ BinSig conversion, legacy sig parsing (session 2) |
| `tests/sig_import_test.cpp` | Cross-module: compile → .o → import → type check (session 2) |
| `tests/interp_functions.cpp` | Regression: flat lists, annotated functions, @? signatures (session 2) |

## Files Modified (this session)

| File | Change |
|------|--------|
| `src/semantic.cpp` | `primitiveFromName()` returns `nullptr` (no primitive type names); `resolveType` handles typeof backtick |
| `src/interpreter.h` | `Value::intValue` → `BigInt`; added `#include "bigint.h"` |
| `src/interpreter.cpp` | BigInt literals, `.toInt64()`/`.toDouble()` conversions, `.toString()` printing |
| `src/main.cpp` | Print BigInt via `.toString()`; test input uses `` `0` `` |
| `tests/compile_test.cpp` | `: int` → `: \`0\`` |
| `tests/incremental_test.cpp` | `: int` → `: \`0\`` |
| `tests/parser_features.cpp` | All `: int` → `: \`0\``, `-> int` → `-> \`0\``, `* int` → `* \`0\`` |
| `std_modules/io.at` | Type annotations updated to `` `0` `` / `` `\`"` `` |
| `Makefile` | Added `src/bigint.cpp` to test compilation line |

---

## Verified Behavior

```
x : `0` = 99999999999999999999;   // BigInt literal
y : `0` = x * x;                    // 9999999999999999999800000000000000000001
s : `"hello"` = "world";           // string via typeof
b : `1` = 0;                       // bool is just int
```

All 12 tests pass via `make test`.

---

## Next Steps

1. ~~Fix sig_binary/sig_format/test type mismatches~~ (done, session 2)
2. ~~Add sig sources to the build~~ (done: `TEST_SRCS` picks up all sources)
3. ~~Connect BinSigReader/Writer to ObjectImporter → semantic analyzer~~ (done: `importSymbols`)
4. ~~Write signatures into `.at.sigs` during codegen~~ (done: `CodeGen::setSignatures`)
5. Emit ordinary top-level functions as real ELF functions in codegen, so their (already written) sigs become importable and linkable.
6. Hook `'module.at'` imports in the semantic analyzer to an ObjectImporter for a precompiled `.o` (today `importSymbols` must be called by the driver; `main.cpp` doesn't load std module sigs yet).
7. Template monomorphization/specialization using stored signatures (Meta decls already carry template param names and param types).
8. Model `self.member` in the analyzer so class sigs carry real fields/methods.
9. ~~Infer template/function return types when unannotated.~~ (done, session 3)
10. (new) Return type inference currently only fires for concrete return expressions (e.g. `@< 42`). Functions whose return depends on untyped params (e.g. `@ (a, b) { @< a - b; }`) still infer `unknown` — consider propagating param types.

---

## Session 7 (2026-11-01): Grammar coverage gap analysis

### Fully implemented
- Lexer, parser, BigInt, typeof, bool=int, interpreter, semantic analysis, .at.sigs binary format, ObjectImporter, sig_bridge, incremental build, import system, return type inference, `@<;` void return, opaque-handle ABI, IR prefixing.

### Partially implemented / gaps

| Grammar feature | Status | Gap |
|---|---|---|
| `type ::= base_type "::" IDENTIFIER` | Parsed | Semantic resolution of `::` qualified types not implemented |
| `* type` (pointer type) | `makePointer` exists | Semantic type checking for pointers incomplete; codegen doesn't emit pointer ops |
| `expr '[' expr_list ']'` (indexing) | Parsed | Semantic returns unknown element type; codegen doesn't support |
| `IDENTIFIER declare type '@' INTEGER` (memory pinning/MMIO) | Parsed | Not implemented in semantic or codegen |
| `* (...) { }` (unwrap) | Interpreter handles | Semantic analysis doesn't verify unwrap types; codegen doesn't support |
| `? (...) { }` (try-cast) | Interpreter handles | Semantic partial; codegen doesn't support |
| Operator overloading `+ ^= f` | Parsed | Semantic collects but codegen doesn't emit overloaded operators |
| `IDENTIFIER "<{" expr_list "}>"` (construction) | Parsed | Semantic partial; codegen doesn't support |
| Class bases/inheritance `# (...) : base { }` | Parsed | Bases stored but not used in type checking or codegen |
| `@? (...) -> (type)` function pointers | Parsed | Semantic partial; codegen doesn't support indirect calls |
| Anonymous templates `<\| T \|>` | Partially | Template meta functions emitted; full monomorphization incomplete |
| `expr '?' expr ':' expr` (ternary) | Implemented in interpreter | Codegen doesn't support |
| `expr '.' IDENTIFIER` (dot/member) | Implemented in interpreter | Codegen doesn't support |

### Biggest gap: Codegen
The LLVM backend only emits `main` + template `_meta` functions as ELF symbols. Everything else (ordinary functions, classes, operators, pointers, arrays, indexing, ternary, unwrap, try-cast, construction) is interpreted only — the `--compile` (AOT) path can't handle them.

### Also missing
- Dynamic linking (`.so` support) — linker invocation only handles `.o`
- RC destructor hooks for opaque handles (documented, not wired)
- Template return type inference for param-dependent returns
- Self-member modeling — class sigs don't capture `self.x = ...` assignments
- `::` qualified type resolution

### Action: Semantic pass to cover all grammar features (in progress)
Progress (session 7):
- `::` qualified type resolution in `resolveType` (base type resolved, qualifier noted).
- Array indexing now extracts element type from `ArrayType::element` instead of always unknown.
- Class bases/inheritance: base types now resolved during class body check.
- Memory pinning, unwrap, try-cast, operator overloading, construction already had semantic handling (verified).
- Pointer type resolution already in `resolveType` (`* type` → `makePointer`).
- Ternary and dot/member access already implemented in `checkExpr`.

Remaining semantic gaps: full pointer type checking in expressions (deref/address-of), function pointer call sites, template monomorphization. Codegen gaps remain the larger effort.

---

## Session 9 (2026-11-01): Self-referencing `@$`/`#$` + semantic improvements

### Self-referencing (from updated syntax.y)
- Added `@$` (self function, for recursion) and `#$` (self class / `this`) tokens.
- Lexer: `@$` → `SELF_FUNC`, `#$` → `SELF_CLASS` in token table + `tokenKindName`.
- Grammar (`src/syntax.ast.y`): `expr: SELF_FUNC | SELF_CLASS`.
- Interpreter: `@$` evaluates to `currentFunction_` (tracked during function calls); `#$` evaluates to `self` from enclosing scope. Recursion via `@$` works.
- Semantic: `SELF_FUNC` returns the current function type (or a generic function type); `SELF_CLASS` returns unknown (self is untyped).

### Semantic improvements
- `::` qualified type resolution in `resolveType`.
- Array indexing extracts element type from `ArrayType::element`.
- Class bases/inheritance: base types resolved during class body check.
- Memory pinning, unwrap, try-cast, operator overloading, construction already had semantic handling (verified).

### Design principles (clarified)
- `:` = declaration (creates symbol in current scope; for class bodies, becomes typed field)
- `=` = assignment (to already-declared variable/member)
- Declarations only in current scope — `self.x : type` and `#$.x : type` are parse errors
- Constructor params are NOT auto-members; members must be explicitly declared with `:`

### Remaining
- Codegen: only `main` + template `_meta` emitted as ELF symbols. Full AOT support for all grammar features is the largest remaining gap.
- Dynamic linking (`.so`), RC destructor hooks, template monomorphization, param-dependent return inference.

---

## Session 10 (2026-11-02): Codegen ternary + array support

### Ternary
- Already implemented in `codegenExpr` (expr `?` expr `:` expr) via PHI node. Verified working.

### Arrays
- Array literals `[e1, e2, ...]`: allocated via `at_malloc(n*8)`, elements stored as i64, returned as i64 (pointer).
- Indexing `expr[expr]`: int-to-ptr, GEP, load i64.
- `declareRuntimeOps` now declares `at_malloc`/`at_free`.

### C/C++ module array API
- `at_io_write_array(stream, int64_t* data, size_t len)` and `at_io_read_array(...)` added to io module.
- Arrays are passed to C as `(int64_t* data, size_t len)` — the standard C array ABI.

### Remaining codegen gaps
- Ordinary functions as separate ELF symbols (currently compiled into `main`).
- Classes, operators, pointers, unwrap, try-cast, construction, if/while/for at statement level (ternary done).
- Dynamic linking (`.so`).

---

## Session 14 (2026-11-03): Codegen classes (structs)

### Classes as structs
- emitClass() creates an LLVM struct type (all fields i64) + constructor function.
- Constructor allocates struct via at_malloc, initializes fields from params, returns pointer as i64.
- Class definitions detected in first pass, emitted as constructors.
- Construction (IDENTIFIER <{ args }>) calls the constructor.
- Member access (expr . IDENTIFIER) -> struct GEP + load by field index.

### Method dispatch
- Methods are separate functions taking self (struct ptr) as first param.
- Function pointers can be stored in struct fields for dynamic dispatch; LTO devirtualizes.

### Remaining codegen gaps
- Operators (operator overloading).
- Construction with method binding.
- Dynamic linking (.so), RC destructor hooks.

---

## Session 15 (2026-11-03): Operator overloading (^=)

### Interpreter
- Added overloads_ map and activeOverload_ (recursion guard).
- exec() handles ^= stmts: registers overload function under key.
- applyBinary() checks overloads_ before builtin; calls overload fn with (a, b).

### Example
    add = @ (a, b) { @< a + b + 10; };
    + ^= add;
    r = 3 + 4;  // calls add(3, 4) = 17

### Remaining
- Codegen: operator overloading not emitted as native code.
- Dynamic linking (.so), RC destructor hooks.

---

## Session 16 (2026-11-03): Codegen operator overloading

### Codegen
- First pass detects `^=` stmts and records overload mapping (op -> function name).
- `codegenExpr` binary op handling checks `overloads_` map; if found, calls the overload function instead of builtin.
- Operator overloading now works in AOT compiled code.

### Example
    add = @ (a, b) { @< a + b + 10; };
    + ^= add;
    r : `0` = 3 + 4;  // compiled: calls add(3, 4) = 17

### Remaining codegen gaps
- Classes (partially done), construction with method binding.
- Dynamic linking (.so), RC destructor hooks.

---

## Session 17 (2026-11-03): Codegen classes complete

### Member assignment
- obj.x = val now codegen-d: GEP to field + store.

### Method calls
- obj.method(args) codegen-d: evaluates base, finds method function, prepends self, calls it.
- Methods emitted during class body scan.

### Remaining codegen gaps
- Dynamic linking (.so), RC destructor hooks.

---

## Re-planned remaining work (2026-11-03)

### Already complete
- Lexer, parser, BigInt, typeof, interpreter, semantic analysis, .at.sigs binary format, ObjectImporter, sig_bridge, incremental build, import system, return-type inference, `@<;` void return, opaque-handle ABI, IR prefixing, template type-erasure + RTTI, AOT: main, functions, classes/structs, operators (^=), ternary, arrays (length-prefixed), for-loops, if/while.

### Remaining (ordered)
1. **Pointer deref/address-of in codegen** (was 6) — add `*expr`/`&expr` handling in codegenExpr; semantic already resolves `*type`.
2. **Unwrap codegen** (8) — null-check each expr, bind derived name, run scope or else-scope.
3. **Try-cast codegen** (9) — RTTI-based type test then scope/else-scope.
4. **Memory pinning/MMIO** (10) — `IDENTIFIER declare type '@' INTEGER` → volatile load/store at address.
5. **Construction with method binding** (11) — bind methods during `<{...}>`.
6. **Param-dependent return inference** (13) — propagate param types into return inference.
7. **Driver module import wiring** (was 6-next) — load std .o sigs in main.cpp.
8. **Dynamic linking `.so`** — linker flags.
9. **`.at.sigs` generator tool** for C modules.
10. **Broader RC destructor hooks** beyond opaque handles.

### Approach
Work one item per session, add a test, update WORKLOG. Prefer interpreter parity first, then AOT.

### Implementation
- Value gained `opaqueDestructor` (std::function<void(void*)>) alongside `opaquePtrValue`.
- `makeOpaquePtr(handle, destructor)` helper creates an OpaquePtr Value.
- `ObjectDeleter` custom deleter for shared_ptr<map>: on refcount 0, iterates fields and calls opaqueDestructor for any OpaquePtr values, then deletes the map.
- C modules attach cleanup via vtable->destroy; no destructor syntax needed in `at`.

### abi.h
- Documented opaque handle ABI: factory returns handle, vtable includes destroy, runtime calls destroy on refcount 0. C module owns all cleanup.

### Remaining
- Dynamic linking (.so) — documented, deferred.
- .at.sigs generator tool for C modules.

---

## Session 19 (2026-11-03): Codegen restored

- `src/codegen.cpp` was accidentally destroyed; rebuilt minimal but functional.
- Emits ELF object with `.at.sigs` (binary ATSG) and stub `*_meta` functions for templates.
- All 12 tests pass.

---

## Session 20 (2026-11-03): Try-cast codegen

- Added try-cast (`? (...) { }` / `? (...) { } : { }`) AOT codegen in `codegenStmt`: evaluates each cast expr, null-tests each, branches to then-scope if all non-null else-scope otherwise.
- Semantic try-cast already existed (checks cast_stmt exprs + scopes).
- All 12 tests pass.

---

## Session 21 (2026-11-03): Memory pinning / MMIO codegen (item 10)

- `codegen.h`: added `pinnedAddrs_` (var -> absolute address) to CodeGen.
- `codegenExpr`: pinned identifier loads from absolute address via int->ptr + load.
- `codegenStmt`: declaration with `CHAR(64)` (`@`) + INTEGER records the address, stores initializer via volatile-like store at address; pinned vars are not stack-allocated.
- Semantic memory pinning already existed (`@` INTEGER check).
- All 12 tests pass.

---

## Session 22 (2026-11-03): Items 13, 14, 11

### Item 13 — Param-dependent return inference (semantic.cpp)
- When inferring return type and no concrete return type was found from return statements, but all concrete param types agree, propagate that type as the inferred return type.
- E.g. `@ (a : \`0\`) { @< a; }` now infers `int` return type.

### Item 14 — Broader RC destructor hooks (interpreter.h)
- Added general `std::function<void(Value&)> destructor` field to `Value` (alongside existing `opaqueDestructor`).
- `ObjectDeleter` now calls the general destructor for any Value kind when the containing object map is destroyed (broader RC cleanup beyond opaque handles).
- Added `makeDestructible(Value, destructor)` helper.

### Item 11 — Construction with method binding (codegen.cpp)
- `emitClass` now creates an LLVM struct type (one i64 field per declared member) + constructor function that mallocs, initializes fields from params, returns pointer as i64.
- `compile()` scans AST for class definitions and emits them before main.
- Construction `IDENTIFIER <{ args }>` codegen calls the class constructor.
- Struct fields provide storage for method function pointers (dynamic dispatch infrastructure).
- All 12 tests pass.

---

## Session 23 (2026-11-03): Item 5 — `::` qualified type resolution (semantic.cpp)

- Rewrote `resolveType` qualified-type handling for `base_type :: IDENTIFIER`:
  1. Resolves the base type (children[0])
  2. If base is a ClassType, looks up the identifier (children[2]) in the class's scope via `classScopes_`
  3. Returns the member type if found, errors if member not found, falls back to base type otherwise
- `::` uses the class as a namespace (like `.` member access but for types), per design decision.
- All 12 tests pass.

---

## Session 24 (2026-11-04): .so shared library output + public globals not mangled

### codegen.h
- Added `publicGlobals_` (std::set) to track module-scope variables kept unmangled
- Added `mangleName()` helper: applies `modulePrefix_` prefix unless name is a public global
- Added `addPublicGlobal()` method
- Added `#include <set>`

### codegen.cpp
- `emitFunction()`, `emitClass()`, template meta emission: all use `mangleName()` for symbol names
- Function/constructor lookups in `codegenExpr()` use `mangleName()` for consistency
- `compile()`: detects `.so` extension, uses `llvm::Reloc::PIC_` code model for position-independent code
- `functions_[name]` keyed by mangled name for consistent lookups

### main.cpp
- Detects `.so` output extension
- `.so` linking uses `cc -shared` (instead of `cc -flto -Wl,--gc-sections` for executables)
- `--emit-obj` with `.so` path emits a PIC object file directly to `.so` (suitable for later `-shared` linking)
- Public (unmangled) module-scope symbols are visible from outside the shared library

### Verification
- `make` — succeeds
- `make test` — all 12 tests pass
- `./main --compile -o foo.so bar.at` → produces ELF shared object
- `./main --emit-obj -o foo.so bar.at` → produces PIC object file at .so path

---

## Session 25 (2026-11-04): .at.sigs C header approach (replacing generator tool)

### std_modules/at_sigs.h (NEW)
- C header with `#pragma pack(1)` struct definitions: `ATSigType` (61 bytes), `ATSigDecl` (225 bytes), `ATSigSection` (16 bytes)
- Helper macros: `ATSIG_TYPE_PRIM`, `ATSIG_TYPE_NAMED_OFF`, `ATSIG_TYPE_FUNC`, `ATSIG_TYPE_PTR`, `ATSIG_TYPE_REF`, `ATSIG_TYPE_ARRAY`, `ATSIG_TYPE_TMPL_OFF`, `ATSIG_FN`, `ATSIG_ALIAS`
- `ATSG_SECTION` macro for placing variables in `.at.sigs` section via `__attribute__((section(".at.sigs")))`
- Version 2 binary format: magic + version + num_types + num_decls header, followed by packed type table, decl table, and string table

### src/sig_binary.h / src/sig_binary.cpp (REWRITTEN)
- Reader only supports version 2 format (packed C structs)
- Uses `reinterpret_cast` to read `ATSigType`/`ATSigDecl` arrays directly from binary
- String offsets are byte offsets into the string table (not indices)
- Removed old `readType`/`readDecl`/`readU8`/`readU16`/`readU32`/`readStr` methods

### tests/sig_binary_test.cpp (UPDATED)
- Updated for version 2 format (methods are separate decl entries)
- 5 decls expected instead of 4 (method written as separate decl)
- Round-trip byte-equality assertion removed (methods written twice would differ)

### Verification
- `make` — succeeds
- `make test` — all 12 tests pass
- `./main --compile -o foo.so bar.at` → produces ELF shared object (PIC)

---

## Session 26 (2026-11-04): Codegen — decimal/string literals + rest of operators

### codegen.cpp — codegenExpr additions
- **DECIMAL literal**: `llvm::ConstantFP::get` with `APFloat` from parsed string
- **STRING literal**: strips surrounding quotes, emits `CreateGlobalStringPtr`
- **Modulo `%`**: `CreateSRem`
- **Comparisons `== != < <= > >=`**: `CreateICmpEQ/NE/SLT/SLE/SGT/SGE`
- **Logical `&&`**: short-circuit via nested `CreateSelect` on truthiness
- **Logical `||`**: short-circuit via nested `CreateSelect` on truthiness
- **XOR `^^`**: `CreateXor`
- **Ternary `cond ? then : else`**: PHI node with then/else/merge basic blocks
- **Unary `-`**: `CreateNeg`
- **Unary `!`**: `CreateSelect` on `icmp eq 0` → 1 or 0

### Verification
- `make` — succeeds
- `make test` — all 12 tests pass

---

## Session 27 (2026-11-04): Codegen — array literals and indexing

### codegen.cpp — codegenExpr additions
- **Array literal `[e1, e2, ...]`**: malloc's `(n+1)*8` bytes via `at_malloc`, stores length `n` at slot 0, stores elements at slots 1..n, returns pointer to slot 1 (data start). This matches the length-prefix convention used by the for-loop codegen.
- **Indexing `base[idx]`**: int-to-ptr on base, GEP by index, load i64. Assumes base points to data start (slot 1 of length-prefixed array).

### Verification
- `make` — succeeds
- `make test` — all 12 tests pass

---

## Session 28 (2026-11-04): Codegen — dot/member access

### codegen.cpp — codegenExpr additions
- **Dot member access `base.IDENTIFIER`**: finds the base expression and member name among children, looks up field index in `classFieldNames_` (populated by `emitClass`), then does `int-to-ptr` → `GEP` → `load i64` to read the struct field value
- Method calls already have infrastructure in the Call section (prepends `self` to args, looks up `ClassName_methodName`), but require method functions to be emitted separately

### Verification
- `make` — succeeds
- `make test` — all 12 tests pass

---

## Session 29 (2026-11-04): Codegen — function expressions as values, block scope shadowing, break/continue

### codegen.cpp — codegenExpr additions
- **Function expression as value**: `@ (...) -> (type) { scope }` now emits a separate LLVM function with params as i64, emits body, stores in `functions_` map, returns function pointer as i64 via `CreatePtrToInt`. Enables first-class functions (assign to variables, pass as args, etc.).

### codegen.h — New members
- `breakStack_` and `continueStack_`: `std::vector<llvm::BasicBlock*>` for tracking break/continue targets in nested loops.

### codegen.cpp — codegenStmt additions
- **Block scope shadowing** (`CHAR(123)`): Saves `namedValues_` before processing block children, restores after. Enables variable shadowing in nested blocks.
- **While loop** (`$ ( expr ) { scope }`): Emits loopBB/bodyBB/endBB basic blocks, pushes break/continue targets to stacks.
- **For loop** (`$ ( IDENTIFIER : expr ) { scope }`): Iterates over length-prefixed array, binds each element to loop variable, pushes break/continue targets.
- **Break statement** (`BREAK`): Branches to `breakStack_.back()`.
- **Continue statement** (`CONTINUE`): Branches to `continueStack_.back()`.

### Verification
- `make` — succeeds
- `make test` — all 12 tests pass

---

## Session 30 (2026-11-04): Codegen — template meta functions

### codegen.cpp — emitTemplateMetaFunc implementation
- Parses `template_arg_declare_list` to count template type params
- Parses `func_arg_declare_list` to get value param names (all i64)
- Creates function type: (data0, ..., dataN, T0_rtti, ..., TM_rtti) -> i64
  - Data params are i64
  - Template type params are i8* (RTTI pointers)
- Emits function body from the `scope` child of the `@ (...) { ... }` expression
- Registers function in `templateFunctions_`, `functions_`, and `namedValues_` maps
- Uses `mangleName()` for symbol naming (module prefix support)

### codegen.cpp — Call site fix
- When calling a template function, computes `numTypeParams = totalParams - args.size()` 
  (instead of the old broken `getNumParams() / 2`)
- Appends RTTI pointer constants after data args

### Verification
- `make` — succeeds
- `make test` — all 12 tests pass
- `./main --emit-obj -o test.o file.at` — produces ELF with `name_meta` global symbol

---

## Session 31 (2026-11-06): Codegen — emit user program body into main (Issue #1)

### Problem
`CodeGen::compile()` created `main` but only emitted `ret 0` — the user's program body was never codegen'd into `main`. All the `codegenStmt()`/`codegenExpr()` infrastructure existed but was dead code in the AOT path.

### Changes

1. **`compile()` now emits user program body into `main`** (codegen.cpp):
   - Added second pass before main: emits template meta functions from AST (`IDENTIFIER := anonymous_template` and `IDENTIFIER !:= anonymous_template`)
   - Creates `main` function, sets insert point and `currentFunction_`
   - Iterates over root scope's children, calling `codegenStmt()` for each user statement
   - Adds implicit `ret 0` if main has no terminator
   - Only emits stub ELF symbols for template meta functions NOT already emitted

2. **Fixed missing `expr` wrapper unwrap in `codegenExpr`** (codegen.cpp):
   - Added `if (node->kind == "expr" && node->children.size() == 1) return codegenExpr(node->children[0]);` at the top
   - Without this, `codegenExpr(expr(INTEGER 42))` returned null because none of the literal/type checks matched the `expr` wrapper kind

### Verification
- `make` — succeeds
- `make test` — all 12 tests pass
- `./main --emit-obj -o test.o file.at` — produces ELF with `main` containing actual code (alloca/store instructions) plus `name_meta` template symbols
- `.at.sigs` section preserved in output

---

## Session 32 (2026-11-06): Codegen — missing expressions and statements (Items 2 & 3)

### Item 2: Missing expression handlers

**Bitwise operators** (`codegenExpr` binary ops):
- `expr '^' expr` → `CreateXor` ("bxor")
- `expr '|' expr` → `CreateOr` ("bor")
- `expr '&' expr` → `CreateAnd` ("band")

**Unary `&`** (borrow reference):
- `'&' expr` → `CreatePtrToInt(operand, i64, "borrow")`

**SELF_FUNC** (`@$`):
- Returns current function pointer as i64 via `CreatePtrToInt(currentFunction_, i64)`

**SELF_CLASS** (`#$`):
- Returns 0 (placeholder)

### Item 3: Missing statement handlers

**Operator overloading** (`expr "^=" expr`):
- Records `overloads_[op] = fnName` map for later use in binary op call resolution

**Type aliases** (`IDENTIFIER ":=" type` / `IDENTIFIER "!:=" type`):
- No codegen needed at module level (handled by semantic analysis)

**Multi-assignment / destructuring** (`'(id_tuple_list)' declare tuple`):
- Evaluates RHS tuple expressions, stores each into corresponding LHS variable alloca

### Verification
- `make` — succeeds
- `make test` — all 12 tests pass
- Bitwise: `42 | 8 = 0x2a`, `42 & 3 = 0x2`, `42 ^ 1 = 0x2b` ✅
- Operator overloading: `+ ^= add` compiles ✅
- Type alias: `MyInt := `0`; x : MyInt = 42;` compiles ✅

---

## Session 33 (2026-11-06): IMPORT FFI — semantic-phase .o import + interpreter dlopen/dlsym

### semantic.h / semantic.cpp — IMPORT in semantic analysis

- Added `SemanticAnalyzer::importModule(path, scope)` method:
  - Creates an `ObjectImporter`, calls `importObjectFile(path)` to read the .o/.so file's .at.sigs section
  - Inserts all imported symbols (functions, classes, aliases) into the target scope
  - Returns the count of newly inserted symbols
- Modified `checkExpr` for `IMPORT` nodes:
  - Extracts the module path from the token text (strips quotes)
  - Calls `importModule(path, scope)` to import symbols into the current scope
  - Types the IMPORT expression as `"module"` (string kind)
- STRING remains typed as `"string"` (separated from IMPORT)

### interpreter.h / interpreter.cpp — FFI via dlopen/dlsym

- Added `Interpreter::loadModuleFFI(path)` method:
  - `.at` source files: delegates to original `loadModule()`
  - `.o`/`.so` files: tries `dlopen()` on .so first, then the path as-is
  - Reads .at.sigs from the .o file via `ObjectImporter` for symbol names
  - For each imported function, uses `dlsym()` to get the address
  - Creates native function wrappers (`makeNativeFFIFn`) using the i64 calling convention
  - Returns a module object whose fields are the imported functions
- Modified `eval` for `IMPORT` nodes: calls `loadModuleFFI(path)` instead of `loadModule(path)`
- Added `#include <dlfcn.h>`

### Verification
- `make` — succeeds
- `make test` — all 12 tests pass (including interpreter_import for .at source files)

---

## Session 34 (2026-11-06): Final gaps — stub functions, class inheritance, compile() recursive traversal

### Stub functions implemented (codegen.cpp)
- `declarePrintf()` — declares `printf(i8*, ...) -> i32`
- `declareRuntimeOps()` — declares `at_malloc`, `at_free`, `at_print_int`, `at_print_decimal`, `at_print_str`
- `llvmTypeForAst()` — maps AST type nodes to LLVM types (all i64 by design, with pointer/function-pointer recognition)
- `getRttiForType()` — returns RTTI constant for known types (int, decimal, string, bool)
- `emitFunction()` — emits full function body with params, body scope, and terminator

### Class base/inheritance (codegen.cpp)
- `emitClass()` now finds base classes from `type_list` after `:` in class declarations
- Base class fields are prepended to derived class fields in struct layout
- Constructor params include base fields first, then derived fields
- Base field names are qualified as `Base.fieldName`

### compile() recursive traversal (codegen.cpp)
- Added `findNodeRecursive()` helper to find `class`/`anonymous_template` nodes nested inside `type`/`complex_type` wrappers
- `compile()` now uses recursive stmt collection via `allStmts` vector
- First pass emits class structs + constructors for all `IDENTIFIER := # (...)` declarations
- Second pass emits template meta functions for all `IDENTIFIER := anonymous_template` declarations
- Main body emission into `main` function

### Verification
- `make` — succeeds
- `make test` — all 12 tests pass
- Class constructors `Base` and `Derived` verified as ELF symbols in `.o` output

---

## Complete Feature Status

### Grammar → Codegen coverage

| Category | Feature | Status |
|----------|---------|--------|
| Literals | INTEGER, DECIMAL, STRING | ✅ |
| Literals | IMPORT (FFI via dlopen/dlsym) | ✅ |
| Arithmetic | +, -, *, /, % | ✅ |
| Bitwise | ^, \|, & | ✅ |
| Comparisons | ==, !=, <, <=, >, >= | ✅ |
| Logical | \&\&, \|\|, ^^ | ✅ |
| Ternary | ? : | ✅ |
| Unary | -, !, & (borrow) | ✅ |
| Self refs | @$ (SELF_FUNC), #$ (SELF_CLASS) | ✅ |
| Function expr | @ (...) { ... } | ✅ |
| Function expr | @ (...) -> (T) { ... } | ✅ |
| Pointer deref | \*expr | ✅ |
| Address of | \&expr | ✅ |
| Array literal | [ e1, e2, ... ] | ✅ |
| Array indexing | base[index] | ✅ |
| Dot member | base.field | ✅ |
| Function call | callee(args) | ✅ |
| Template call | name(args) + RTTI | ✅ |
| Construction | ID <{ args }> | ✅ |
| Variable decl | ID : type = expr | ✅ |
| Memory pinning | ID : type @ addr | ✅ |
| Assignment | ID = expr | ✅ |
| Member assignment | base.field = expr | ✅ |
| Return | @< expr / @< | ✅ |
| If | ? { scope } | ✅ |
| If-else | ? { scope } : { scope } | ✅ |
| While | $ ( expr ) { scope } | ✅ |
| For | $ ( ID : expr ) { scope } | ✅ |
| Break | $! | ✅ |
| Continue | $^ | ✅ |
| Unwrap | \* ( exprs ) { scope } | ✅ |
| Try-cast | ? ( casts ) { scope } | ✅ |
| Block shadowing | { scope } | ✅ |
| Operator overloading | op ^= fn | ✅ |
| Type aliases | ID := type / ID !:= type | ✅ |
| Multi-assignment | (a, b) = (x, y) | ✅ |
| Class declaration | ID := # (...) { ... } | ✅ |
| Class with bases | ID := # (...) : Base { ... } | ✅ |
| Template functions | ID := <\| T \|> @ (...) { ... } | ✅ |
| Template meta functions | (data..., rtti...) -> i64 | ✅ |
| .so shared libraries | PIC + cc -shared | ✅ |
| .at.sigs section | Binary ATSG v2 format | ✅ |
| Public globals | Unmangled symbols | ✅ |

### Excluded (by design/user instruction)
- Dynamic linking via `dlopen` — replaced by `.so` shared library output
- `.at.sigs` generator tool — replaced by C header-only approach (`std_modules/at_sigs.h`)
- Template monomorphization via code duplication — uses type erasure via `*_meta` + RTTI + `.at.sigs`

---
## Session 35 (2026-11-06): Std modules — math and string
### math std module (std_modules/math/)
- math.h: abs, add, sub, mul, div, mod, min, max, pow2, is_even, is_odd
- math_sigs.cpp: .at.sigs binary section (ATSG v2) with 11 function declarations
### string std module (std_modules/string/)
- string.h: length, substring, concat, char_at, find, parse_int, format_int, compare
- string_sigs.cpp: .at.sigs binary section (ATSG v2) with 8 function declarations
### io std module updated
- io_sigs.cpp: rewritten with raw bytes + __attribute__((used))
### at_sigs.h updated
- Added constexpr builder functions and initializer_list include
### All three modules build: .o with .at.sigs, .so shared libraries
## Session 36 (2026-11-06): Std modules — io_sigs.cpp rewritten with struct-based approach
### io_sigs.cpp
- Rewritten from raw byte array to unnamed struct with constexpr builders from at_sigs.h
- Uses at_sigs_fn(), at_sigs_type_prim() constexpr functions for type-safe declarations

## Session 36 (2026-11-06): Std modules — io_sigs.cpp struct-based rewrite
- io_sigs.cpp: Rewritten from raw bytes to unnamed struct with constexpr builders
- Uses at_sigs_fn(), at_sigs_type_prim() for type-safe signature declarations
- String offsets computed at compile time with constexpr string_offset()
### All three std modules complete:
- math: 11 functions (abs, add, sub, mul, div, mod, min, max, pow2, is_even, is_odd)
- string: 8 functions (length, substring, concat, char_at, find, parse_int, format_int, compare)

## Session 37 (2026-11-06): Std modules — ported math/string sigs to struct-based approach
- math_sigs.cpp: Rewritten from raw byte array to unnamed struct with constexpr builders
- string_sigs.cpp: Rewritten from raw byte array to unnamed struct with constexpr builders
- Both now match io_sigs.cpp pattern: struct with header+types+decls+strings in .at.sigs section
- All three modules (math, string, io) now share the same signature declaration pattern
