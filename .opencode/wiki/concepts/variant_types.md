---
title: Variant Types
tags: [concept, variant, type-system, abi]
sourceRefs: [src/syntax.ast.y, src/sig_types.h, src/types.h, src/semantic.cpp, src/codegen_lower_stmt.cpp, src/codegen_lower.cpp, src/sig_handler.cpp, std_modules/at_sigs.h]
lastReviewed: 2026-12-07
---

# Variant Types

Variant types (`%{ ... }`) hold a value of one of several member types, with an integer index tag for type identification.

## Syntax

```
%{ Int: int, Dec: decimal, None }   // Variant with typed + unit members
%{ Red, Green, Blue }               // Unit-only variant (enum)
```

- Typed members: `Name: Type` (e.g., `Int: int`)
- Unit members: `Name` (e.g., `None`, `Red`)
- Member order matters for tag values

## ABI (Heap-Boxed Tagged Union)

```
{ i32 tag, i8* payload }   // 16 bytes
```

- Offset 0: `i32` tag = index into member list (0-based)
- Offset 1: pointer to heap cell containing the actual value
- Unit members: payload = `null` (tag alone conveys the value)
- Typed members: payload = pointer to heap cell with the actual value

## Cast/Else Syntax

```
x : v -> .IntMember else { ... }   // Cast variant to member by name
x : expr -> Type                   // Cast expr to type, bind to x
```

- Every cast requires a binding name (no implicit shadowing)
- Same-scope redefinition produces an error
- Child-scope shadowing is allowed

## `.at.sigs` Wire Format

```
[tag: 1B] [field_count: 4B] [member: (type_off: 4B, name_len: 2B, name_literal: N)*]
```

- `tag`: `ATSigTag::VARIANT`
- Unit members use `type_off = UINT32_MAX`
- Type deduplication uses content-based byte comparison, not pointer addresses

## Implementation Notes

- `BinSigType::Variant` tag value: 8
- LLVM type: `{ i32, i8* }` struct
- No RTTI IDs needed — integer index is the tag
- No variant type equality required — member order defines identity
- Nested variants supported (member can be another VARIANT type)

## Related Pages

- [[entities/sig_handler]] — `.at.sigs` reader/writer with VARIANT support
- [[entities/codegen_lower]] — LLVM codegen including variant type emission
- [[entities/semantic_analyzer]] — Semantic analysis including variant type resolution
- [[entities/types_system]] — Type system including VariantType