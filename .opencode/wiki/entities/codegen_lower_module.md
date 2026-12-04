---
title: CodeGenLower Module Descriptor Support
tags: [entity, codegen, llvm, modules]
sourceRefs:
- src/codegen_lower_module.cpp
- src/codegen_lower.h
lastReviewed: 2026-12-04
---

# CodeGenLower Module Descriptor Support

`src/codegen_lower_module.cpp` implements module descriptor support:
- `llvmTypeForAst` — LLVM type from AST type node
- `getRttiForType` — RTTI constant for type
- `getOrCreateModuleDescriptor` — module descriptor GlobalVariable
- `emitModuleDescriptor` — full module descriptor emission

See [[entities/codegen_lower]] for module descriptor usage in .at.sigs emission.
