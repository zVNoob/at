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
