#include "io.h"

#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include "../at_sigs.h"

static void io_destroy(at_io_stream* s) {
    if (!s) return;
    if (s->file && s->file != stdin && s->file != stdout && s->file != stderr) {
        fclose(s->file);
    }
    free(s);
}

static const char* io_name(at_io_stream* s) { return s ? s->name : ""; }

static size_t io_read(at_io_stream* s, char* buf, size_t n) {
    if (!s || !s->file) return 0;
    return fread(buf, 1, n, s->file);
}

static size_t io_write(at_io_stream* s, const void* buf, size_t n) {
    if (!s || !s->file) return 0;
    return fwrite(buf, 1, n, s->file);
}

static int io_close(at_io_stream* s) {
    if (!s) return 0;
    if (s->file && s->file != stdin && s->file != stdout && s->file != stderr) {
        fclose(s->file);
        s->file = nullptr;
    }
    return 0;
}

static int io_flush(at_io_stream* s) {
    if (!s || !s->file) return 0;
    return fflush(s->file);
}

static const at_io_stream_vtable IO_VTABLE = {
    io_destroy, io_name, io_read, io_write, io_close, io_flush
};

const at_io_stream_vtable* at_io_stream_vtable_ptr() { return &IO_VTABLE; }

at_io_stream* at_io_open(const char* path, int mode) {
    const char* m = "r";
    switch (mode) {
        case 0: m = "r"; break;
        case 1: m = "w"; break;
        case 2: m = "a"; break;
        case 3: m = "r+"; break;
    }
    FILE* f = fopen(path, m);
    if (!f) return nullptr;
    at_io_stream* s = (at_io_stream*)malloc(sizeof(at_io_stream));
    if (!s) { fclose(f); return nullptr; }
    s->vtable = &IO_VTABLE;
    s->file = f;
    snprintf(s->name, sizeof(s->name), "%s", path ? path : "");
    return s;
}

static at_io_stream* wrap_std(FILE* f, const char* name) {
    at_io_stream* s = (at_io_stream*)malloc(sizeof(at_io_stream));
    if (!s) return nullptr;
    s->vtable = &IO_VTABLE;
    s->file = f;
    snprintf(s->name, sizeof(s->name), "%s", name);
    return s;
}

at_io_stream* at_io_stdin_stream() { return wrap_std(stdin, "stdin"); }
at_io_stream* at_io_stdout_stream() { return wrap_std(stdout, "stdout"); }
at_io_stream* at_io_stderr_stream() { return wrap_std(stderr, "stderr"); }

// Print functions used by codegen for printing values
extern "C" void io_at_print_int(int64_t v) {
    printf("%lld\n", (long long)v);
}

extern "C" void at_print_decimal(double v) {
    printf("%g\n", v);
}

extern "C" void at_print_str(const char* s) {
    if (s) printf("%s\n", s);
}

extern "C" __attribute__((used)) void io_println(void* self, const char* s) {
    (void)self;
    if (s) printf("%s\n", s);
}

extern "C" void println(const char* s) {
    if (s) printf("%s\n", s);
}

extern "C" __attribute__((used)) void io_stdout_write(void* self, const char* s) {
    (void)self;
    if (s) printf("%s", s);
}

extern "C" __attribute__((used)) void io_stdout_flush(void* self) {
    (void)self;
    fflush(stdout);
}

// Module object: holds function pointers for the io module's API.
// Returned by io_main() so importers can access functions via the object,
// similar to Lua's module table pattern.
typedef struct {
    void (*println)(void* self, const char* s);
    void (*stdout_write)(void* self, const char* s);
    void (*stdout_flush)(void* self);
} io_module_t;

static io_module_t io_module = {
    io_println,
    io_stdout_write,
    io_stdout_flush,
};

// Module entry point: io_main
// Returns a pointer to the io module object (as int64_t).
// Importers can call io_main() to get the module object, then access
// functions through its fields (Lua-style module table).
extern "C" __attribute__((used)) int64_t io_main() {
    return (int64_t)(uintptr_t)&io_module;
}

ATSIG_SECTION auto atsig_section = emit_atsig_section([](){
  ATSigRegistry reg;
  auto void_t = reg.add_type(at_type_prim(ATSigTag::PRIM_VOID));
  auto str_t = reg.add_type(at_type_prim(ATSigTag::PRIM_STRING));
// io_module CLASS type: type_id(0), println(8), stdout_write(16), stdout_flush(24)
// Uses offsetof() for field offsets to match C struct layout exactly.
  auto println_t = reg.add_type(at_type_func(void_t, str_t));
  auto write_t   = reg.add_type(at_type_func(void_t, str_t));
  auto flush_t   = reg.add_type(at_type_func(void_t));

  auto io_module = reg.add_type("io_module", at_type_class(
      /*ctor_type_idx=*/0,
      ATSigTypeMember{static_cast<uint32_t>(offsetof(io_module_t, println)), println_t, ATSigFlag::PUBLIC, "println"},
      ATSigTypeMember{static_cast<uint32_t>(offsetof(io_module_t, stdout_write)), write_t, ATSigFlag::PUBLIC, "stdout_write"},
      ATSigTypeMember{static_cast<uint32_t>(offsetof(io_module_t, stdout_flush)), flush_t, ATSigFlag::PUBLIC, "stdout_flush"}
  ));

  // io_main decl: FUNC() -> io_module
  auto io_main_t = reg.add_type(at_type_func(io_module));
    return reg.finalize("io_main", io_main_t, 0);
});
