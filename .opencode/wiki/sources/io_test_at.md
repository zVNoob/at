---
title: io_test.at
tags: [test, io, import, modname-main]
sourceRefs: [tests/io_test.at, std_modules/io/io.cpp]
lastReviewed: 2026-11-30
---

# io_test.at

Test file that verifies `.o` module import with `<modname>_main`.

## Content

```at
'std_modules/io/io.o';
io_println("Hello from io module!");
io_stdout_write("Direct stdout write\n");
io_stdout_flush();
io_println("Done");
```

## What It Tests

1. Bare `.o` import (`'std_modules/io/io.o'`) is recognized and linked
2. `io.o` exports `io_main` — verified by ElfReader before linking
3. `io_println`, `io_stdout_write`, `io_stdout_flush` are callable from `.at` code
4. `main()` trampoline calls `io_main()` then `io_test_main()`

## Expected Output

```
Hello from io module!
Direct stdout write
Done
```

## See Also

- [[entities/io_module]]
- [[concepts/modname_main]]
- [[concepts/module_import]]
