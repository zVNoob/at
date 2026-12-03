---
title: .$ Desugaring — Module Member Access
tags: [concept, syntax, semantic]
sourceRefs:
- src/semantic.cpp
- src/codegen_lower.cpp
lastReviewed: 2026-12-04
---

# .$ Desugaring — Module Member Access

The `.$` operator provides member access on imported module variables, desugaring into regular function calls with the module object passed as the first (hidden `self`) argument.

## Syntax

```
io.$println("hello")    →    io.println(io, "hello")
io.$stdout_write("x")   →    io.stdout_write(io, "x")
```

## Implementation

In `src/semantic.cpp`, the `.$` expression is desugared during semantic analysis:
1. The receiver expression (e.g. `io`) is resolved to its imported module object.
2. The member name (e.g. `println`) is looked up in the module's signature table.
3. The call is rewritten with the module object prepended to the argument list.

## Codegen

The desugared call is lowered normally: the module object pointer (i64) is passed as the first argument to the imported function, which expects `void* self` as its first parameter.

## Related Wiki Pages

- [[entities/semantic_analyzer]] — `.$` desugaring implementation
- [[entities/codegen_lower]] — Call codegen for imported module members
- [[concepts/import_system]] — Import-as-variable binding
- [[tests/io_test.at]] — End-to-end test using `.$` syntax
