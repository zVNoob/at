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
#include "math.h"

// Module object: holds function pointers for the math module's API.
// Returned by math_main() so importers can access functions via the object.
typedef struct {
    int64_t (*abs)(int64_t x);
    int64_t (*add)(int64_t a, int64_t b);
    int64_t (*sub)(int64_t a, int64_t b);
    int64_t (*mul)(int64_t a, int64_t b);
    int64_t (*div)(int64_t a, int64_t b);
    int64_t (*mod)(int64_t a, int64_t b);
    int64_t (*min)(int64_t a, int64_t b);
    int64_t (*max)(int64_t a, int64_t b);
    int64_t (*pow2)(int64_t x);
    int64_t (*is_even)(int64_t x);
    int64_t (*is_odd)(int64_t x);
} math_module_t;

static math_module_t math_module = {
    math_abs,
    math_add,
    math_sub,
    math_mul,
    math_div,
    math_mod,
    math_min,
    math_max,
    math_pow2,
    math_is_even,
    math_is_odd,
};

ATSIG_SECTION auto math_at_sigs_section = emit_atsig_section([]() {
    ATSigRegistry reg;

    // Primitives
    auto int_t  = reg.add_type("int",  at_type_prim(ATSigTag::PRIM_INT));
    auto void_t = reg.add_type("void", at_type_prim(ATSigTag::PRIM_VOID));

    auto abs_t  = reg.add_type(at_type_func(int_t, int_t));
    auto add_t  = reg.add_type(at_type_func(int_t, int_t, int_t));
    auto sub_t  = reg.add_type(at_type_func(int_t, int_t, int_t));
    auto mul_t  = reg.add_type(at_type_func(int_t, int_t, int_t));
    auto div_t  = reg.add_type(at_type_func(int_t, int_t, int_t));
    auto mod_t  = reg.add_type(at_type_func(int_t, int_t, int_t));
    auto min_t  = reg.add_type(at_type_func(int_t, int_t, int_t));
    auto max_t  = reg.add_type(at_type_func(int_t, int_t, int_t));
    auto pow2_t = reg.add_type(at_type_func(int_t, int_t));
    auto ieven_t= reg.add_type(at_type_func(int_t, int_t));
    auto iodd_t = reg.add_type(at_type_func(int_t, int_t));

    auto math_module_ty = reg.add_type("math_module", at_type_class(0,
        ATSigTypeMember{static_cast<uint32_t>(offsetof(math_module_t, abs)),  abs_t,  ATSigFlag::PUBLIC, "abs"},
        ATSigTypeMember{static_cast<uint32_t>(offsetof(math_module_t, add)),  add_t,  ATSigFlag::PUBLIC, "add"},
        ATSigTypeMember{static_cast<uint32_t>(offsetof(math_module_t, sub)),  sub_t,  ATSigFlag::PUBLIC, "sub"},
        ATSigTypeMember{static_cast<uint32_t>(offsetof(math_module_t, mul)),  mul_t,  ATSigFlag::PUBLIC, "mul"},
        ATSigTypeMember{static_cast<uint32_t>(offsetof(math_module_t, div)),  div_t,  ATSigFlag::PUBLIC, "div"},
        ATSigTypeMember{static_cast<uint32_t>(offsetof(math_module_t, mod)),  mod_t,  ATSigFlag::PUBLIC, "mod"},
        ATSigTypeMember{static_cast<uint32_t>(offsetof(math_module_t, min)),  min_t,  ATSigFlag::PUBLIC, "min"},
        ATSigTypeMember{static_cast<uint32_t>(offsetof(math_module_t, max)),  max_t,  ATSigFlag::PUBLIC, "max"},
        ATSigTypeMember{static_cast<uint32_t>(offsetof(math_module_t, pow2)), pow2_t, ATSigFlag::PUBLIC, "pow2"},
        ATSigTypeMember{static_cast<uint32_t>(offsetof(math_module_t, is_even)), ieven_t, ATSigFlag::PUBLIC, "is_even"},
        ATSigTypeMember{static_cast<uint32_t>(offsetof(math_module_t, is_odd)), iodd_t, ATSigFlag::PUBLIC, "is_odd"}
    ));

    // math_main decl: FUNC() -> math_module
    auto math_main_t = reg.add_type(at_type_func(math_module_ty));

    return reg.finalize("math_main", math_main_t, 0);
});

// Module entry point: math_main
// Returns a pointer to the math module object (as int64_t).
extern "C" __attribute__((used)) int64_t math_main() {
    return (int64_t)(uintptr_t)&math_module;
}
