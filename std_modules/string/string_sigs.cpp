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

ATSIG_SECTION auto string_at_sigs_section = emit_atsig_section([]() {
    ATSigRegistry reg;

    // Primitives
    auto int_t  = reg.add_type("int",  at_type_prim(ATSigTag::PRIM_INT));
    auto str_t  = reg.add_type("str",  at_type_prim(ATSigTag::PRIM_STRING));
    auto void_t = reg.add_type("void", at_type_prim(ATSigTag::PRIM_VOID));

    // Exported functions declared in string.h / defined in string.cpp
    reg.add_decl("string_length",    ATSigFlag::PUBLIC,
                 reg.add_type(at_type_func(int_t, str_t)));
    reg.add_decl("string_substring", ATSigFlag::PUBLIC,
                 reg.add_type(at_type_func(str_t, str_t, int_t, int_t)));
    reg.add_decl("string_concat",    ATSigFlag::PUBLIC,
                 reg.add_type(at_type_func(str_t, str_t, str_t)));
    reg.add_decl("string_char_at",   ATSigFlag::PUBLIC,
                 reg.add_type(at_type_func(int_t, str_t, int_t)));
    reg.add_decl("string_find",      ATSigFlag::PUBLIC,
                 reg.add_type(at_type_func(int_t, str_t, str_t)));
    reg.add_decl("string_parse_int", ATSigFlag::PUBLIC,
                 reg.add_type(at_type_func(int_t, str_t)));
    reg.add_decl("string_format_int",ATSigFlag::PUBLIC,
                 reg.add_type(at_type_func(str_t, int_t)));
    reg.add_decl("string_compare",   ATSigFlag::PUBLIC,
                 reg.add_type(at_type_func(int_t, str_t, str_t)));

    return reg.finalize();
});
