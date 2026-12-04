---
title: CodeGenLower Closure Emission
tags: [entity, codegen, llvm, closures]
sourceRefs:
- src/codegen_lower_closure.cpp
- src/codegen_lower.h
lastReviewed: 2026-12-04
---

# CodeGenLower Closure Emission

`src/codegen_lower_closure.cpp` implements `CodeGenLower::emitClosure()` — emits closure structs and inner functions.

See [[entities/codegen_lower]] for closure calling convention and capture-by-reference semantics.
