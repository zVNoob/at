---
title: CodeGenLower Template Meta Functions
tags: [entity, codegen, llvm, templates]
sourceRefs:
- src/codegen_lower_template.cpp
- src/codegen_lower.h
lastReviewed: 2026-12-04
---

# CodeGenLower Template Meta Functions

`src/codegen_lower_template.cpp` implements `CodeGenLower::emitTemplateMetaFunc()` — emits template meta-function LLVM functions as `<name>_meta` symbols.

See [[entities/codegen_lower]] and [[concepts/template_meta]] for details.
