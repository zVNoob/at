---
title: Init-Once Guard — <modname>_main Initialization
tags: [concept, import, initialization]
sourceRefs:
- src/codegen_lower.cpp
- src/main.cpp
lastReviewed: 2026-12-04
---

# Init-Once Guard — <modname>_main Initialization

Imported modules use an init-once pattern for `<modname>_main` to prevent double initialization in diamond import graphs.

## Problem

In a diamond import (main → left → leaf, main → right → leaf), if `main()` called all imported module mains, `leaf`'s top-level statements would execute twice.

## Solution

Each imported module's `<modname>_main` is generated with an init-once guard:

1. **Globals** (internal linkage, unique per module):
   - `<modname>_init_flag` (i1) — initialized to `false`
   - `<modname>_init_cache` (i64) — initialized to `0`

2. **Basic blocks**:
   - `entry`: Load `init_flag`. If true, branch to `cached`; otherwise `init`.
   - `init`: Run module body, cache `__at_last_value` to `init_cache`, set `init_flag = true`, return cached pointer.
   - `cached`: Load `init_cache`, return cached pointer (no re-execution).

## Import Initialization

Imported modules initialize **on-demand** via variable declarations that call `<modname>_main()` to obtain the module object. The `main()` trampoline does NOT call all `initFuncs` — this prevents double initialization.

## Related Wiki Pages

- [[entities/codegen_lower]] — Init-once guard codegen
- [[entities/main_compiler]] — Import scanning and linking
- [[entities/object_importer]] — Imported module symbols
- [[concepts/import_system]] — Module import system overview
