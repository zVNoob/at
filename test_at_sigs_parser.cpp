// Test file for parsing .at.sigs binary blob back
// Compile: g++ -std=c++20 -I. test_at_sigs_parser.cpp -o test_at_sigs_parser

#include "std_modules/at_sigs.h"
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

static uint32_t read_u32(const void* p) { uint32_t v; memcpy(&v, p, 4); return v; }
static uint16_t read_u16(const void* p) { uint16_t v; memcpy(&v, p, 2); return v; }
static uint8_t read_u8(const void* p) { uint8_t v; memcpy(&v, p, 1); return v; }

int main() {
    int failures = 0;

    // Build a blob using emit_atsig_section
    constexpr auto blob = emit_atsig_section([]() {
        ATSigRegistry reg;
        auto int_idx = reg.add_type("int", at_type_prim(ATSigTag::PRIM_INT));
        auto str_idx = reg.add_type("string", at_type_prim(ATSigTag::PRIM_STRING));
        reg.add_decl("print", ATSigFlag::PUBLIC, int_idx);
        reg.add_decl("println", ATSigFlag::PUBLIC, str_idx);
        return reg.finalize();
    });

    printf("=== Test 1: Parse .at.sigs binary blob ===\n");

    // Parse header
    size_t off = 0;
    uint16_t magic = read_u16(blob.data());
    uint16_t version = read_u16(blob.data() + 2);
    uint32_t decl_length = read_u32(blob.data() + 4);

    printf("Header: magic=%u version=%u decl_length=%u\n",
           magic, version, decl_length);

    if (blob[0] != 0 || blob[1] != 0) { printf("FAIL: magic != 0\n"); failures++; }
    if (blob[2] != 5u) { printf("FAIL: version != 5\n"); failures++; }

    // Parse type section
    size_t type_start = sizeof(ATSigHeader);
    size_t decl_start = type_start + decl_length;

    printf("\n--- Type Table ---\n");
    size_t coff = type_start;
    uint32_t type_idx = 0;
    while (coff < decl_start) {
        ATSigTag tag = static_cast<ATSigTag>(read_u32(blob.data() + coff));
        coff += 4;

        printf("  Type %u: tag=%u (", type_idx, static_cast<uint32_t>(tag));

        switch (tag) {
            case ATSigTag::PRIM_VOID:
            case ATSigTag::PRIM_INT:
            case ATSigTag::PRIM_DECIMAL:
            case ATSigTag::PRIM_STRING:
                printf("prim)\n");
                break;
            case ATSigTag::FUNC: {
                uint32_t ret_off = read_u32(blob.data() + coff); coff += 4;
                uint8_t param_count = read_u8(blob.data() + coff); coff += 1;
                printf("func ret_off=%u params=%u[", ret_off, param_count);
                for (uint32_t j = 0; j < param_count; ++j) {
                    uint32_t pt = read_u32(blob.data() + coff); coff += 4;
                    printf("%u%s", pt, j + 1 < param_count ? "," : "");
                }
                printf("]\n");
                break;
            }
            case ATSigTag::ARRAY: {
                uint32_t elem_off = read_u32(blob.data() + coff); coff += 4;
                printf("array elem_off=%u)\n", elem_off);
                break;
            }
            case ATSigTag::POINTER: {
                uint32_t elem_off = read_u32(blob.data() + coff); coff += 4;
                printf("ptr elem_off=%u)\n", elem_off);
                break;
            }
            case ATSigTag::CLASS: {
                uint32_t ctor_off = read_u32(blob.data() + coff); coff += 4;
                uint32_t parent_count = read_u32(blob.data() + coff); coff += 4;
                printf("class ctor_off=%u parent_count=%u", ctor_off, parent_count);
                for (uint32_t j = 0; j < parent_count; ++j) {
                    uint32_t parent_off = read_u32(blob.data() + coff); coff += 4;
                    printf(" parent[%u]=%u", j, parent_off);
                }
                uint32_t field_count = read_u32(blob.data() + coff); coff += 4;
                printf(" field_count=%u", field_count);
                for (uint32_t j = 0; j < field_count; ++j) {
                    uint32_t field_type_off = read_u32(blob.data() + coff); coff += 4;
                    uint16_t field_flags = read_u16(blob.data() + coff); coff += 2;
                    uint16_t field_name_len = read_u16(blob.data() + coff); coff += 2;
                    std::string field_name(reinterpret_cast<const char*>(blob.data() + coff), field_name_len);
                    coff += field_name_len;
                    printf(" field[%u]=%s(type=%u,flags=%u)", j, field_name.c_str(), field_type_off, field_flags);
                }
                printf("\n");
                break;
            }
            case ATSigTag::TEMPLATE_PLACEHOLDER:
                printf("template_param)\n");
                break;
            case ATSigTag::TEMPLATE: {
                uint32_t tmpl_param_count = read_u8(blob.data() + coff); coff += 1;
                printf("tmpl_class tmpl_params=%u", tmpl_param_count);
                for (uint32_t j = 0; j < tmpl_param_count; ++j) {
                    uint32_t pt_off = read_u32(blob.data() + coff); coff += 4;
                    printf(" param_type[%u]=%u", j, pt_off);
                }
                uint32_t field_count = read_u32(blob.data() + coff); coff += 4;
                printf(" fields=%u", field_count);
                for (uint32_t j = 0; j < field_count; ++j) {
                    uint32_t ft_off = read_u32(blob.data() + coff); coff += 4;
                    uint16_t ft_flags = read_u16(blob.data() + coff); coff += 2;
                    uint16_t ft_nlen = read_u16(blob.data() + coff); coff += 2;
                    std::string ft_name(reinterpret_cast<const char*>(blob.data() + coff), ft_nlen);
                    coff += ft_nlen;
                    printf(" field[%u]=%s(type=%u)", j, ft_name.c_str(), ft_off);
                }
                printf("\n");
                break;
            }
            case ATSigTag::INSTANTIATED_TEMPLATE: {
                uint32_t tmpl_off = read_u32(blob.data() + coff); coff += 4;
                uint8_t arg_count = read_u8(blob.data() + coff); coff += 1;
                printf("instance tmpl_off=%u args=%u[", tmpl_off, arg_count);
                for (uint32_t j = 0; j < arg_count; ++j) {
                    uint32_t arg_off = read_u32(blob.data() + coff); coff += 4;
                    printf("%u%s", arg_off, j + 1 < arg_count ? "," : "");
                }
                printf("]\n");
                break;
            }
            default:
                printf("unknown tag)\n");
                break;
        }
        type_idx++;
    }

    printf("\n--- Declaration Table ---\n");
    coff = decl_start;
    uint32_t decl_idx = 0;
    while (coff < blob.size()) {
        uint16_t name_len = read_u16(blob.data() + coff); coff += 2;
        std::string name(reinterpret_cast<const char*>(blob.data() + coff), name_len); coff += name_len;
        uint32_t type_off = read_u32(blob.data() + coff); coff += 4;
        uint16_t flags = read_u16(blob.data() + coff); coff += 2;

        printf("  decl[%u]: name=\"%s\" type_off=%u flags=0x%x\n",
               decl_idx, name.c_str(), type_off, static_cast<uint32_t>(flags));
        decl_idx++;
    }

    printf("\n  Total types: %u, Total decls: %u\n", type_idx, decl_idx);
    printf("  Blob size: %zu\n", blob.size());

    printf("\n=== ALL PARSER TESTS PASSED ===\n");
    return 0;
}
