---
title: SemanticAnalyzer — Semantic Analysis & Type Checking
tags: [entity, semantic, type-checking]
sourceRefs:
- src/semantic.h
- src/semantic.cpp
lastReviewed: 2026-12-04
---

# SemanticAnalyzer — Semantic Analysis & Type Checking

`src/semantic.cpp` implements the two-pass semantic analyzer: pass 1 collects declarations, pass 2 performs type checking.

## Two-Pass Design

**Pass 1 — collect()**: Walks the AST, registers symbols in scopes, handles:
- Variable declarations
- Function definitions
- Class definitions
- Template definitions
- Import statements (`import 'file'`)

**Pass 2 — check()**: Walks the AST again, type-checks:
- Expressions (`checkExpr`)
- Statements (`checkStmt`)
- Return type inference
- Imported module member access

## Key Features

### .$ Desugaring
`io.$println("hello")` → `io.println(io, "hello")`. The `.$` operator desugars member calls on imported module variables into regular calls with the module object passed as the first (hidden `self`) argument.

### Import-as-Variable
`imported_var : import 'module.at'` binds `imported_var` to the address of `<modname>_main` (ptrtoint). Imported modules initialize on-demand via variable declarations calling `<modname>_main()`; the `main()` trampoline does NOT call all `initFuncs` (prevents double initialization).

### Template Lookup
`lookupTemplate(name)` — Looks up a template declaration by name across all imported modules. Returns the type index of the TEMPLATE record.

### Type Conversion
`binSigTypeToAstType(entry, module)` — Converts an `ATSigTypeEntry` from `.at.sigs` into an AST `TypePtr` recursively.

## Related Wiki Pages

- [[concepts/dot_self_desugaring]] — `.$` desugaring details
- [[concepts/import_system]] — Module import system
- [[entities/sig_handler]] — `.at.sigs` format
- [[entities/object_importer]] — Imported module symbols
- [[entities/types_system]] — Type system (ClosureType, FutureType)
