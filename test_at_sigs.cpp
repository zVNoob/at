// Test file for std_modules/at_sigs.h
// Compile: g++ -std=c++20 -I. test_at_sigs.cpp -o test_at_sigs

#include "std_modules/at_sigs.h"
#include <cstdint>
#include <cstdio>
#include <cstring>

static uint32_t read_u32(const void* p) { uint32_t v; memcpy(&v, p, 4); return v; }
static uint16_t read_u16(const void* p) { uint16_t v; memcpy(&v, p, 2); return v; }
static uint16_t read_u8(const void* p) { uint16_t v; memcpy(&v, p, 1); return v; }

int main() {
    int failures = 0;

    // === Test 1: Primitive types ===
    printf("=== Test 1: Primitive types ===\n");
    auto prim_int = at_type_prim(ATSigTag::PRIM_INT);
    auto prim_str = at_type_prim(ATSigTag::PRIM_STRING);
    auto prim_void = at_type_prim(ATSigTag::PRIM_VOID);

    if (static_cast<uint32_t>(prim_int.tag) != 1u) { printf("FAIL: prim_int.tag = %u (expected 1)\n", static_cast<uint32_t>(prim_int.tag)); failures++; }
    if (static_cast<uint32_t>(prim_str.tag) != 3u) { printf("FAIL: prim_str.tag = %u (expected 3)\n", static_cast<uint32_t>(prim_str.tag)); failures++; }
    if (static_cast<uint32_t>(prim_void.tag) != 0u) { printf("FAIL: prim_void.tag = %u (expected 0)\n", static_cast<uint32_t>(prim_void.tag)); failures++; }
    printf("  Primitive types OK\n");

    // === Test 2: Function types ===
    printf("=== Test 2: Function types ===\n");
    auto func_int = at_type_func(0);           // void -> int (return=int, 0 params)
    auto func_add = at_type_func(1, 1, 1);     // int(int, int) -> int

    if (static_cast<uint32_t>(func_int.tag) != 4u) { printf("FAIL: func_int.tag = %u\n", static_cast<uint32_t>(func_int.tag)); failures++; }
    if (func_int.param_count != 0u) { printf("FAIL: func_int.param_count = %u\n", func_int.param_count); failures++; }
    if (func_int.return_type_off != 0u) { printf("FAIL: func_int.return_type_off = %u\n", func_int.return_type_off); failures++; }

    if (static_cast<uint32_t>(func_add.tag) != 4u) { printf("FAIL: func_add.tag\n"); failures++; }
    if (func_add.param_count != 2u) { printf("FAIL: func_add.param_count = %u\n", func_add.param_count); failures++; }
    if (func_add.return_type_off != 1u) { printf("FAIL: func_add.return_type_off = %u\n", func_add.return_type_off); failures++; }
    if (func_add.param_type_off[0] != 1u || func_add.param_type_off[1] != 1u) { printf("FAIL: func_add params\n"); failures++; }

    printf("  Function types OK\n");

    // === Test 3: Type members ===
    printf("=== Test 3: Type members ===\n");
    auto m_x = ATSigTypeMember(10, ATSigFlag::PUBLIC, "x");
    auto m_y = ATSigTypeMember(20, ATSigFlag::CONST, "y");

    if (m_x.type_off != 10u) { printf("FAIL: m_x.type_off = %u\n", m_x.type_off); failures++; }
    if (static_cast<uint32_t>(m_x.flags) != 0u) { printf("FAIL: m_x.flags\n"); failures++; }
    if (m_x.name_len != 1u) { printf("FAIL: m_x.name_len = %u\n", m_x.name_len); failures++; }
    if (m_x.name_literal[0] != 'x') { printf("FAIL: m_x.name\n"); failures++; }

    if (m_y.type_off != 20u) { printf("FAIL: m_y.type_off\n"); failures++; }
    if (static_cast<uint32_t>(m_y.flags) != 1u) { printf("FAIL: m_y.flags\n"); failures++; }
    if (m_y.name_len != 1u) { printf("FAIL: m_y.name_len\n"); failures++; }
    if (m_y.name_literal[0] != 'y') { printf("FAIL: m_y.name\n"); failures++; }

    printf("  Type members OK\n");

    // === Test 4: Class types ===
    printf("=== Test 4: Class types ===\n");
    auto point = at_type_class(5, m_x, m_y);  // ctor_type_off=5, members x, y

    if (static_cast<uint32_t>(point.tag) != 7u) { printf("FAIL: point.tag = %u\n", static_cast<uint32_t>(point.tag)); failures++; }
    if (point.constructor_type_off != 5u) { printf("FAIL: point.constructor_type_off = %u\n", point.constructor_type_off); failures++; }
    if (point.parent_count != 0u) { printf("FAIL: point.parent_count = %u\n", point.parent_count); failures++; }
    if (point.field_count != 2u) { printf("FAIL: point.field_count = %u\n", point.field_count); failures++; }

    // Parse fields_data
    size_t coff = 0;
    uint32_t m1_type = read_u32(point.fields_data + coff); coff += 4;
    uint16_t m1_flags = read_u8(point.fields_data + coff); coff += 1;
    uint16_t m1_nlen = read_u16(point.fields_data + coff); coff += 2;
    char m1_name[2] = {static_cast<char>(point.fields_data[coff]), '\0'}; coff += 1;

    if (m1_type != 10u) { printf("FAIL: m1_type = %u\n", m1_type); failures++; }
    if (m1_flags != 0u) { printf("FAIL: m1_flags\n"); failures++; }
    if (m1_nlen != 1u) { printf("FAIL: m1_nlen = %u\n", m1_nlen); failures++; }
    if (m1_name[0] != 'x') { printf("FAIL: m1_name = %c\n", m1_name[0]); failures++; }

    uint32_t m2_type = read_u32(point.fields_data + coff); coff += 4;
    uint16_t m2_flags = read_u8(point.fields_data + coff); coff += 1;
    uint16_t m2_nlen = read_u16(point.fields_data + coff); coff += 2;
    char m2_name[2] = {static_cast<char>(point.fields_data[coff]), '\0'};

    if (m2_type != 20u) { printf("FAIL: m2_type = %u\n", m2_type); failures++; }
    if (m2_flags != 1u) { printf("FAIL: m2_flags\n"); failures++; }
    if (m2_nlen != 1u) { printf("FAIL: m2_nlen = %u\n", m2_nlen); failures++; }
    if (m2_name[0] != 'y') { printf("FAIL: m2_name = %c\n", m2_name[0]); failures++; }

    printf("  Class types OK\n");

    // === Test 5: Class with parent ===
    printf("=== Test 5: Class with parent ===\n");
    auto derived = at_type_class((uint32_t)100, {1}, m_x);

    if (static_cast<uint32_t>(derived.tag) != 7u) { printf("FAIL: derived.tag\n"); failures++; }
    if (derived.constructor_type_off != 100u) { printf("FAIL: derived.constructor_type_off = %u\n", derived.constructor_type_off); failures++; }
    if (derived.parent_count != 1u) { printf("FAIL: derived.parent_count\n"); failures++; }
    if (derived.parent_type_off[0] != 1u) { printf("FAIL: derived.parent_type_off[0] = %u\n", derived.parent_type_off[0]); failures++; }
    if (derived.field_count != 1u) { printf("FAIL: derived.field_count\n"); failures++; }

    printf("  Class with parent OK\n");

    // === Test 6: Registry ===
    printf("=== Test 6: Registry ===\n");
    constexpr auto test_reg_fn = []() {
        ATSigRegistry reg;
        reg.add_type("int", at_type_prim(ATSigTag::PRIM_INT));
        reg.add_type("string", at_type_prim(ATSigTag::PRIM_STRING));
        reg.add_type("void", at_type_prim(ATSigTag::PRIM_VOID));

        // Evaluated at compile time (fails compilation if any condition is true)
        if (reg.idx("int") != 0u) throw "FAIL: reg.idx('int')";
        if (reg.idx("string") != 1u) throw "FAIL: reg.idx('string')";
        if (reg.idx("void") != 2u) throw "FAIL: reg.idx('void')";
        //if (reg.idx("nonexistent") != 0xFFFFFFFFu) throw "FAIL: reg.idx('nonexistent')";

        return reg.finalize();
    };

    constexpr auto blob = emit_atsig_section(test_reg_fn);

    if (blob.size() != sizeof(ATSigHeader) + 12) { printf("FAIL: blob size = %zu\n", blob.size()); failures++; }
    if (blob[0] != 0 || blob[1] != 0) { printf("FAIL: blob magic\n"); failures++; }
    if (blob[4] != 5u) { printf("FAIL: blob version = %u\n", blob[2]); failures++; }

    printf("  Registry OK\n");

    // === Test 7: emit_atsig_section ===
    printf("=== Test 7: emit_atsig_section ===\n");
    constexpr auto lambda = []() {
        ATSigRegistry r;
        r.add_type("bool", at_type_prim(ATSigTag::PRIM_VOID));
        return r.finalize();
    };
    constexpr auto section = emit_atsig_section(lambda);
    if (section.size() != sizeof(ATSigHeader) + 1) { printf("FAIL: section size = %zu\n", section.size()); failures++; }
    if (section[2] != 5u) { printf("FAIL: section version\n"); failures++; }

    printf("  emit_atsig_section OK\n");

    {
            constexpr auto reg = emit_atsig_section([]() {
                ATSigRegistry reg;
        
                // Add types first
                auto int_idx = reg.add_type("int", at_type_prim(ATSigTag::PRIM_INT));
                auto str_idx = reg.add_type("string", at_type_prim(ATSigTag::PRIM_STRING));
        
                // Add declarations
                reg.add_decl("print", ATSigFlag::PUBLIC, int_idx);
                reg.add_decl("println", ATSigFlag::PUBLIC, str_idx);
        
                return reg.finalize();
            });
    
            printf("blob size = %zu\n", reg.size());
            printf("blob[0] = %u, blob[1] = %u, blob[2] = %u\n", blob[0], blob[1], blob[2]);
    }

    // === Summary ===
    printf("\n=== %s ===\n", failures == 0 ? "ALL TESTS PASSED" : "TESTS FAILED");
    return failures == 0 ? 0 : 1;
 }
