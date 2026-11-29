/* math_sigs.cpp — .at.sigs binary section for the math std module.
 *
 * Uses ATSigRegistry from at_sigs.h to build signatures at compile time.
 * Everything is packed into one unnamed variable placed in
 * the .at.sigs ELF section via ATSIG_SECTION.
 *
 * Compile together with math.cpp into math.o:
 *   g++ -std=c++20 -c math.cpp math_sigs.cpp -o math.o
 */

#include "../at_sigs.h"

ATSIG_SECTION auto math_at_sigs_section = emit_atsig_section([]() {
    ATSigRegistry reg;

    // Primitives
    auto int_t  = reg.add_type("int",  at_type_prim(ATSigTag::PRIM_INT));
    auto void_t = reg.add_type("void", at_type_prim(ATSigTag::PRIM_VOID));

    // Exported functions declared in math.h / defined in math.cpp
    reg.add_decl("math_abs",     ATSigFlag::PUBLIC,
                 reg.add_type(at_type_func(int_t, int_t)));
    reg.add_decl("math_add",     ATSigFlag::PUBLIC,
                 reg.add_type(at_type_func(int_t, int_t, int_t)));
    reg.add_decl("math_sub",     ATSigFlag::PUBLIC,
                 reg.add_type(at_type_func(int_t, int_t, int_t)));
    reg.add_decl("math_mul",     ATSigFlag::PUBLIC,
                 reg.add_type(at_type_func(int_t, int_t, int_t)));
    reg.add_decl("math_div",     ATSigFlag::PUBLIC,
                 reg.add_type(at_type_func(int_t, int_t, int_t)));
    reg.add_decl("math_mod",     ATSigFlag::PUBLIC,
                 reg.add_type(at_type_func(int_t, int_t, int_t)));
    reg.add_decl("math_min",     ATSigFlag::PUBLIC,
                 reg.add_type(at_type_func(int_t, int_t, int_t)));
    reg.add_decl("math_max",     ATSigFlag::PUBLIC,
                 reg.add_type(at_type_func(int_t, int_t, int_t)));
    reg.add_decl("math_pow2",    ATSigFlag::PUBLIC,
                 reg.add_type(at_type_func(int_t, int_t)));
    reg.add_decl("math_is_even", ATSigFlag::PUBLIC,
                 reg.add_type(at_type_func(int_t, int_t)));
    reg.add_decl("math_is_odd",  ATSigFlag::PUBLIC,
                 reg.add_type(at_type_func(int_t, int_t)));

    return reg.finalize();
});
