# Wiki Index — `at` Compiler

## Entity Pages

- [[entities/codegen_lower]] — AST-to-LLVM IR lowering; emits `<modname>_main` for all modules; `main()` trampoline for main module
- [[entities/codegen_main]] — High-level CodeGen wrapper; passes module name to CodeGenLower
- [[entities/main]] — Compiler entry point; import scanning, `.o`/`.so` linking, `<modname>_main` verification
- [[entities/object_importer]] — Reads `.at.sigs` from imported `.o`/`.so` files
- [[entities/interpreter]] — Tree-walking interpreter with JIT support; calls `main` symbol via JIT
- [[entities/semantic]] — Semantic analysis; `importModule()`, `lookupTemplate()`, import-as-variable
- [[entities/sig_handler]] — `ATSigReader`/`ATSigWriter` for v6 packed binary format
- [[entities/io_module]] — `std_modules/io/io.cpp`; exports `io_main`, `io_println`, `io_stdout_write`, `io_stdout_flush`

## Concept Pages

- [[concepts/modname_main]] — `<modname>_main` symbol convention for Lua-style module importing
- [[concepts/atsigs_v6]] — Packed v6 binary signature format (TLV records, little-endian, header with main_type_off/main_name)
- [[concepts/atsigs_v5]] — Legacy v5 format (superseded by v6)
- [[concepts/module_import]] — Import semantics: `.at` source compilation, `.o`/`.so` linking, `<modname>_main` requirement
- [[concepts/linking]] — Link flow: `cc -no-pie -flto`, `src/at_runtime.cpp`, `__at_last_value`

## Source Pages

- [[sources/io_test_at]] — Test: `tests/io_test.at` imports `std_modules/io/io.o`, calls `io_println`, `io_stdout_write`, `io_stdout_flush`

## Tags

- `#compiler` `#codegen` `#linking` `#import` `#atsigs` `#modname-main` `#interpreter`
