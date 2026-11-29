#include "io.h"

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

extern "C" __attribute__((used)) void io_println(const char* s) {
    if (s) printf("%s\n", s);
}

extern "C" void println(const char* s) {
    if (s) printf("%s\n", s);
}

extern "C" __attribute__((used)) void io_stdout_write(const char* s) {
    if (s) printf("%s", s);
}

extern "C" __attribute__((used)) void io_stdout_flush() {
    fflush(stdout);
}

// Module entry point: io_main
// Required by the <modname>_main import mechanism.
// The io module has no top-level code, so this is a no-op.
extern "C" __attribute__((used)) int64_t io_main() {
    return 0;
}

ATSIG_SECTION auto at_sigs_section = emit_atsig_section([](){
    ATSigRegistry reg;

// Primitives
  auto void_t = reg.add_type("void", at_type_prim(ATSigTag::PRIM_VOID));
  auto int_t  = reg.add_type("int",  at_type_prim(ATSigTag::PRIM_INT));
  auto dec_t  = reg.add_type("decimal", at_type_prim(ATSigTag::PRIM_DECIMAL));
  auto str_t  = reg.add_type("str",  at_type_prim(ATSigTag::PRIM_STRING));

  // Pointers & arrays used by at_io_stream and callbacks
  auto void_ptr_t = reg.add_type("void*", at_type_pointer(void_t));
  auto char_ptr_t = reg.add_type("char*", at_type_pointer(int_t));
  auto name_arr_t = reg.add_type("char[64]", at_type_array(int_t));

  // Because at_io_stream holds `const at_io_stream_vtable*` and
  // at_io_stream_vtable callbacks take `at_io_stream*`, build `at_io_stream`
  // first with a placeholder pointer index for `vtable`, then build the
  // function/vtable types using `at_io_stream*`.
  auto stream_t = reg.add_type(
      "at_io_stream",
      at_type_class(
          void_t,
          ATSigTypeMember{void_ptr_t, ATSigFlag::PUBLIC, "vtable"},
          ATSigTypeMember{void_ptr_t, ATSigFlag::PUBLIC, "file"},
          ATSigTypeMember{name_arr_t, ATSigFlag::PUBLIC, "name"}
      )
  );
  auto stream_ptr_t = reg.add_type("at_io_stream*", at_type_pointer(stream_t));

  // Vtable callback function & pointer types
  auto fn_destroy_t = reg.add_type(at_type_func(void_t, stream_ptr_t));
  auto fn_name_t    = reg.add_type(at_type_func(str_t, stream_ptr_t));
  auto fn_read_t    = reg.add_type(at_type_func(int_t, stream_ptr_t, char_ptr_t, int_t));
  auto fn_write_t   = reg.add_type(at_type_func(int_t, stream_ptr_t, void_ptr_t, int_t));
  auto fn_close_t   = reg.add_type(at_type_func(int_t, stream_ptr_t));
  auto fn_flush_t   = reg.add_type(at_type_func(int_t, stream_ptr_t));

  auto vtable_t = reg.add_type(
      "at_io_stream_vtable",
      at_type_class(
          void_t,
          ATSigTypeMember{fn_destroy_t, ATSigFlag::PUBLIC, "destroy"},
          ATSigTypeMember{fn_name_t,    ATSigFlag::PUBLIC, "name"},
          ATSigTypeMember{fn_read_t,    ATSigFlag::PUBLIC, "read"},
          ATSigTypeMember{fn_write_t,   ATSigFlag::PUBLIC, "write"},
          ATSigTypeMember{fn_close_t,   ATSigFlag::PUBLIC, "close"},
          ATSigTypeMember{fn_flush_t,   ATSigFlag::PUBLIC, "flush"}
      )
  );
  auto vtable_ptr_t = reg.add_type("const at_io_stream_vtable*", at_type_pointer(vtable_t));
  (void)vtable_ptr_t;

  // Exported functions declared in io.h / defined in io.cpp
  reg.add_decl(
      "at_io_open",
      ATSigFlag::PUBLIC,
      reg.add_type(at_type_func(stream_ptr_t, str_t, int_t))
  );
  reg.add_decl(
      "at_io_stream_vtable_ptr",
      ATSigFlag::PUBLIC,
      reg.add_type(at_type_func(vtable_ptr_t))
  );
  reg.add_decl(
      "at_io_stdin_stream",
      ATSigFlag::PUBLIC,
      reg.add_type(at_type_func(stream_ptr_t))
  );
  reg.add_decl(
      "at_io_stdout_stream",
      ATSigFlag::PUBLIC,
      reg.add_type(at_type_func(stream_ptr_t))
  );
  reg.add_decl(
      "at_io_stderr_stream",
      ATSigFlag::PUBLIC,
      reg.add_type(at_type_func(stream_ptr_t))
  );
  reg.add_decl(
      "at_print_int",
      ATSigFlag::PUBLIC,
      reg.add_type(at_type_func(void_t, int_t))
  );
  reg.add_decl(
      "at_print_decimal",
      ATSigFlag::PUBLIC,
      reg.add_type(at_type_func(void_t, dec_t))
  );
  reg.add_decl(
      "at_print_str",
      ATSigFlag::PUBLIC,
      reg.add_type(at_type_func(void_t, str_t))
  );
  reg.add_decl(
      "println",
      ATSigFlag::PUBLIC,
      reg.add_type(at_type_func(void_t, str_t))
  );
  reg.add_decl(
      "io_println",
      ATSigFlag::PUBLIC,
      reg.add_type(at_type_func(void_t, str_t))
  );
  reg.add_decl(
      "io_stdout_write",
      ATSigFlag::PUBLIC,
      reg.add_type(at_type_func(void_t, str_t))
  );
  reg.add_decl(
      "io_stdout_flush",
      ATSigFlag::PUBLIC,
      reg.add_type(at_type_func(void_t))
  );
  reg.add_decl(
      "io_main",
      ATSigFlag::PUBLIC,
      reg.add_type(at_type_func(int_t))
  );
    return reg.finalize();
});
