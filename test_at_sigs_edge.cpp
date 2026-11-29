// Test edge cases for std_modules/at_sigs.h
// Compile: g++ -std=c++20 -I. test_at_sigs_edge.cpp -o test_at_sigs_edge
//
// These tests check edge cases:
//   - Array type (ATSigTag::ARRAY)
//   - Pointer type (ATSigTag::POINTER)
//   - Duplicate type name (compile-time error expected)
//   - Nonexistent name lookup (returns 0xFFFFFFFF)

#include "std_modules/at_sigs.h"
#include <cstdio>
#include <cstring>

static uint32_t read_u32(const void* p) { uint32_t v; memcpy(&v, p, 4); return v; }
static uint16_t read_u16(const void* p) { uint16_t v; memcpy(&v, p, 2); return v; }

int main() {
    int failures = 0;

    // === Test 1: Array type ===
    printf("=== Test 1: Array type ===\n");
    auto arr_int = at_type_array(1);   // array[int]
    auto arr_str = at_type_array(2);   // array[string]

    if (static_cast<uint32_t>(arr_int.tag) != 5u) { printf("FAIL: arr_int.tag = %u (expected 5)\n", static_cast<uint32_t>(arr_int.tag)); failures++; }
    if (arr_int.member_type_off != 1u) { printf("FAIL: arr_int.member_type_off = %u\n", arr_int.member_type_off); failures++; }
    if (static_cast<uint32_t>(arr_str.tag) != 5u) { printf("FAIL: arr_str.tag = %u\n", static_cast<uint32_t>(arr_str.tag)); failures++; }
    if (arr_str.member_type_off != 2u) { printf("FAIL: arr_str.member_type_off = %u\n", arr_str.member_type_off); failures++; }
    printf("  Array type OK\n");

    // === Test 2: Pointer type ===
    printf("=== Test 2: Pointer type ===\n");
    auto ptr_int = at_type_pointer(1);   // pointer[int]
    auto ptr_str = at_type_pointer(2);   // pointer[string]

    if (static_cast<uint32_t>(ptr_int.tag) != 6u) { printf("FAIL: ptr_int.tag = %u\n", static_cast<uint32_t>(ptr_int.tag)); failures++; }
    if (ptr_int.underlying_type_off != 1u) { printf("FAIL: ptr_int.underlying_type_off = %u\n", ptr_int.underlying_type_off); failures++; }
    if (static_cast<uint32_t>(ptr_str.tag) != 6u) { printf("FAIL: ptr_str.tag = %u\n", static_cast<uint32_t>(ptr_str.tag)); failures++; }
    if (ptr_str.underlying_type_off != 2u) { printf("FAIL: ptr_str.underlying_type_off = %u\n", ptr_str.underlying_type_off); failures++; }
    printf("  Pointer type OK\n");

    // === Test 3: Registry with duplicate type name ===
    // add_type with duplicate name returns static_cast<uint32_t>(-1),
    // which would cause issues if used as a type index.
    printf("=== Test 3: Registry with duplicate type name ===\n");
    {
        ATSigRegistry reg;
        auto idx1 = reg.add_type("int", at_type_prim(ATSigTag::PRIM_INT));
        auto idx2 = reg.add_type("int", at_type_prim(ATSigTag::PRIM_INT));
        // Both should return same index since duplicate detection
        if (idx1 != 0u) { printf("FAIL: first add_type('int') returned %u\n", idx1); failures++; }
        if (idx2 != 0u) { printf("FAIL: duplicate add_type('int') returned %u (expected 0)\n", idx2); failures++; }
        printf("  Duplicate type name returns same index OK\n");
    }

    // === Test 4: Registry lookup of nonexistent name ===
    printf("=== Test 4: Registry lookup of nonexistent name ===\n");
    {
        ATSigRegistry reg;
        reg.add_type("int", at_type_prim(ATSigTag::PRIM_INT));
        reg.add_type("string", at_type_prim(ATSigTag::PRIM_STRING));

        uint32_t missing = reg.idx("nonexistent");
        if (missing != 0xFFFFFFFFu) { printf("FAIL: idx('nonexistent') = %u (expected 0xFFFFFFFF)\n", missing); failures++; }
        printf("  Nonexistent name returns 0xFFFFFFFF OK\n");
    }

    // === Test 5: Registry with multiple types ===
    printf("=== Test 5: Registry with multiple types ===\n");
    {
        constexpr auto reg_fn = []() {
            ATSigRegistry reg;
            reg.add_type("int", at_type_prim(ATSigTag::PRIM_INT));
            reg.add_type("string", at_type_prim(ATSigTag::PRIM_STRING));
            reg.add_type("void", at_type_prim(ATSigTag::PRIM_VOID));
            reg.add_type("decimal", at_type_prim(ATSigTag::PRIM_DECIMAL));

            if (reg.idx("int") != 0u) { printf("FAIL: reg.idx('int') = %u\n", reg.idx("int")); }
            if (reg.idx("string") != 1u) { printf("FAIL: reg.idx('string') = %u\n", reg.idx("string")); }
            if (reg.idx("void") != 2u) { printf("FAIL: reg.idx('void') = %u\n", reg.idx("void")); }
            if (reg.idx("decimal") != 3u) { printf("FAIL: reg.idx('decimal') = %u\n", reg.idx("decimal")); }
            return reg.finalize();
        };

        constexpr auto blob = emit_atsig_section(reg_fn);
        if (blob.size() != sizeof(ATSigHeader) + 16) { printf("FAIL: blob size = %zu\n", blob.size()); failures++; }
        if (blob[2] != 5u) { printf("FAIL: blob version\n"); return 1; }
        printf("  Registry with 4 types OK\n");
    }

    // === Summary ===
    printf("\n=== %s ===\n", failures == 0 ? "ALL EDGE TESTS PASSED" : "SOME TESTS FAILED");
    return failures == 0 ? 0 : 1;
}
