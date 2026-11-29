#include "std_modules/at_sigs.h"
#include <cstdio>
#include <cstring>

int main() {
    auto prim_int = at_type_prim(ATSigTag::PRIM_INT);
    auto prim_str = at_type_prim(ATSigTag::PRIM_STRING);
    auto prim_void = at_type_prim(ATSigTag::PRIM_VOID);
    if (static_cast<uint32_t>(prim_int.tag) != 1u) return 1;
    if (static_cast<uint32_t>(prim_str.tag) != 2u) return 1;
    if (static_cast<uint32_t>(prim_void.tag) != 0u) return 1;
    printf("  Primitive types OK\n");

    auto func_int = at_type_func(0);
    auto func_add = at_type_func(1, 1, 1);
    if (static_cast<uint32_t>(func_int.tag) != 4u) return 1;
    if (func_int.param_count != 0u) return 1;
    if (func_int.return_type_off != 1u) return 1;
    if (static_cast<uint32_t>(func_add.tag) != 4u) return 1;
    if (func_add.param_count != 2u) return 1;
    if (func_add.return_type_off != 1u) return 1;
    if (func_add.param_type_off[0] != 1u || func_add.param_type_off[1] != 1u) return 1;
    printf("  Function types OK\n");

    auto m_x = ATSigTypeMember(10, ATSigFlag::PUBLIC, "x");
    auto m_y = ATSigTypeMember(20, ATSigFlag::CONST, "y");
    if (m_x.type_off != 10u) return 1;
    if (static_cast<uint32_t>(m_x.flags) != 0u) return 1;
    if (m_x.name_len != 1u) return 1;
    if (m_x.name_literal[0] != 'x') return 1;
    if (m_y.type_off != 20u) return 1;
    if (static_cast<uint32_t>(m_y.flags) != 1u) return 1;
    if (m_y.name_len != 1u) return 1;
    if (m_y.name_literal[0] != 'y') return 1;
    printf("  Type members OK\n");

    auto point = at_type_class(5, m_x, m_y);
    if (static_cast<uint32_t>(point.tag) != 7u) return 1;
    if (point.constructor_type_off != 5u) return 1;
    if (point.parent_count != 0u) return 1;
    if (point.field_count != 2u) return 1;
    printf("  Class types OK\n");

    constexpr auto reg = []() {
        ATSigRegistry reg;
        reg.add_type("int", at_type_prim(ATSigTag::PRIM_INT));
        reg.add_type("string", at_type_prim(ATSigTag::PRIM_STRING));
        reg.add_type("void", at_type_prim(ATSigTag::PRIM_VOID));
        return reg;
    }();

    if (reg.idx("int") != 0u) return 1;
    if (reg.idx("string") != 1u) return 1;
    if (reg.idx("void") != 2u) return 1;
    printf("  Registry OK\n");

    constexpr auto blob = reg.finalize();
    if (blob.size() != sizeof(ATSigHeader) + 12) return 1;
    if (blob[0] != 0 || blob[1] != 0) return 1;
    if (blob[2] != 5u) return 1;
    printf("  Registry finalize OK\n");

    constexpr auto section = emit_atsig_section([]() {
        ATSigRegistry r;
        r.add_type("bool", at_type_prim(ATSigTag::PRIM_VOID));
        return r;
    });
    if (section.size() != sizeof(ATSigHeader) + 4) return 1;
    if (section[2] != 5u) return 1;
    printf("  emit_atsig_section OK\n");

    printf("\n=== ALL TESTS PASSED ===\n");
    return 0;
}
