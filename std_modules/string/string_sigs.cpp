/* string_sigs.cpp — .at.sigs binary section for the string std module.
 *
 * Uses ATSigRegistry from at_sigs.h to build signatures at compile time.
 * Everything is packed into one unnamed variable placed in
 * the .at.sigs ELF section via ATSIG_SECTION.
 *
 * Compile together with string.cpp into string.o:
 *   g++ -std=c++20 -c string.cpp string_sigs.cpp -o string.o
 */

#include "../at_sigs.h"
#include "string.h"

// Module object: holds function pointers for the string module's API.
// Returned by string_main() so importers can access functions via the object.
typedef struct {
    int64_t (*length)(const char* s);
    const char* (*substring)(const char* s, int64_t start, int64_t len);
    const char* (*concat)(const char* a, const char* b);
    int64_t (*char_at)(const char* s, int64_t i);
    int64_t (*find)(const char* haystack, const char* needle);
    int64_t (*parse_int)(const char* s);
    const char* (*format_int)(int64_t n);
    int64_t (*compare)(const char* a, const char* b);
} string_module_t;

static string_module_t string_module = {
    string_length,
    string_substring,
    string_concat,
    string_char_at,
    string_find,
    string_parse_int,
    string_format_int,
    string_compare,
};

ATSIG_SECTION auto string_at_sigs_section = emit_atsig_section([]() {
    ATSigRegistry reg;

    // Primitives
    auto int_t  = reg.add_type("int",  at_type_prim(ATSigTag::PRIM_INT));
    auto str_t  = reg.add_type("str",  at_type_prim(ATSigTag::PRIM_STRING));
    auto void_t = reg.add_type("void", at_type_prim(ATSigTag::PRIM_VOID));

    auto length_t   = reg.add_type(at_type_func(int_t, str_t));
    auto substring_t= reg.add_type(at_type_func(str_t, str_t, int_t, int_t));
    auto concat_t   = reg.add_type(at_type_func(str_t, str_t, str_t));
    auto char_at_t  = reg.add_type(at_type_func(int_t, str_t, int_t));
    auto find_t     = reg.add_type(at_type_func(int_t, str_t, str_t));
    auto parse_int_t= reg.add_type(at_type_func(int_t, str_t));
    auto format_int_t= reg.add_type(at_type_func(str_t, int_t));
    auto compare_t  = reg.add_type(at_type_func(int_t, str_t, str_t));

    auto string_module_ty = reg.add_type("string_module", at_type_class(0,
        ATSigTypeMember{static_cast<uint32_t>(offsetof(string_module_t, length)),   length_t,   ATSigFlag::PUBLIC, "length"},
        ATSigTypeMember{static_cast<uint32_t>(offsetof(string_module_t, substring)), substring_t, ATSigFlag::PUBLIC, "substring"},
        ATSigTypeMember{static_cast<uint32_t>(offsetof(string_module_t, concat)),    concat_t,   ATSigFlag::PUBLIC, "concat"},
        ATSigTypeMember{static_cast<uint32_t>(offsetof(string_module_t, char_at)),   char_at_t,  ATSigFlag::PUBLIC, "char_at"},
        ATSigTypeMember{static_cast<uint32_t>(offsetof(string_module_t, find)),      find_t,     ATSigFlag::PUBLIC, "find"},
        ATSigTypeMember{static_cast<uint32_t>(offsetof(string_module_t, parse_int)), parse_int_t, ATSigFlag::PUBLIC, "parse_int"},
        ATSigTypeMember{static_cast<uint32_t>(offsetof(string_module_t, format_int)), format_int_t, ATSigFlag::PUBLIC, "format_int"},
        ATSigTypeMember{static_cast<uint32_t>(offsetof(string_module_t, compare)),   compare_t,  ATSigFlag::PUBLIC, "compare"}
    ));

    // string_main decl: FUNC() -> string_module
    auto string_main_t = reg.add_type(at_type_func(string_module_ty));

    return reg.finalize("string_main", string_main_t, 0);
});

// Module entry point: string_main
// Returns a pointer to the string module object (as int64_t).
extern "C" __attribute__((used)) int64_t string_main() {
    return (int64_t)(uintptr_t)&string_module;
}
