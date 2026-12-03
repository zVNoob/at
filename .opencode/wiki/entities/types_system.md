---
title: Type System — Type Hierarchy
tags: [entity, types]
sourceRefs:
- src/types.h
- src/types.cpp
lastReviewed: 2026-12-04
---

# Type System — Type Hierarchy

`src/types.h` defines the `at` type system AST types. All types inherit from `Type` (virtual destructor, `name`, `templateParams`).

## Type Kinds

| Type | Fields | Description |
|------|--------|-------------|
| `PrimitiveType` | `kind: Kind{Int,Decimal,String,Bool,Void,Unknown}` | Primitive types; `Bool` is just `Int` |
| `PointerType` | `pointee: TypePtr` | Pointer to another type |
| `ReferenceType` | `referent: TypePtr`, `isMutable: bool` | Reference/borrow |
| `ArrayType` | `element: TypePtr` | Array type |
| `FunctionType` | `params`, `paramNames`, `returnType`, `templateParamNames`, `body` | Function type |
| `ClassType` | `scope: void*` | Class type (scope filled by analyzer) |
| `AliasType` | `target: TypePtr` | Type alias |
| `ClosureType` | `capturedTypes`, `capturedNames`, `fnType` | Closure: captures + underlying fn type `(closure_ptr, user_params...) -> i64` |
| `FutureType` | `element: TypePtr` | `Future<T>` wrapper type |

## Factory Functions

- `makePrimitive(kind, name)`, `makePointer(pointee)`, `makeReference(referent, mutable)`, `makeArray(element)`, `makeFunction(params, returnType)`, `makeFuture(element)`, `coroReturnType(inner)`
- `typesCompatible(a, b)` — Type compatibility check

## FutureType

Added as part of closure/cross-module support. `BinSigTag::FUTURE` = 7 in the `ATSigTag` enum. Represents a `Future<T>` wrapper for asynchronous/cross-module values.

## Related Wiki Pages

- [[entities/semantic_analyzer]] — Uses types for type checking
- [[entities/codegen_lower]] — Lowers types to LLVM IR
- [[concepts/closure_support]] — ClosureType usage
- [[entities/sig_handler]] — ATSigTypeEntry (binary format counterpart)
