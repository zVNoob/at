#include "std_modules/at_sigs.h"
#include <cstdio>
#include <cstring>

int main() {
    // Test emit_atsig_section with registry
    printf("=== Test: emit_atsig_section ===\n");
    
    constexpr auto blob = emit_atsig_section([]() {
        ATSigRegistry reg;
        auto int_idx = reg.add_type("int", at_type_prim(ATSigTag::PRIM_INT));
        auto str_idx = reg.add_type("string", at_type_prim(ATSigTag::PRIM_STRING));
        reg.add_decl("print", ATSigFlag::PUBLIC, int_idx);
        reg.add_decl("println", ATSigFlag::PUBLIC, str_idx);
        return reg.finalize();
    });

    printf("blob size = %zu\n", blob.size());
    printf("magic = %u %u, version = %u\n", blob[0], blob[1], blob[2]);
    printf("  OK\n");

    return 0;
}
