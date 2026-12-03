// Round-trip test for v1 .at.sigs entry-point metadata.
// The entry-point function type is deliberately NOT type index zero,
// verifying that main_type_off is correctly written as an absolute byte
// offset (not a type-table index) and that the reader maps it back.
#include "sig_handler.h"

#include <cassert>
#include <iostream>
#include <string>

namespace {

// Build a .at.sigs blob with: PRIM_VOID (idx 0), PRIM_INT (idx 1),
// FUNC(void->int) as entry point (idx 2),
// CLOSURE(i64 -> i64, 1 user param: i64) at index 3,
// CLOSURE(i64 -> i64, 0 user params) at index 4 (zero-param closure at end),
// FUTURE(i64) at index 5 (future type).
std::vector<uint8_t> buildBlob() {
    at::ATSigWriter writer;

    // Register PRIM_VOID at index 0
    uint32_t voidIdx = writer.addPrimType("void", ATSigTag::PRIM_VOID);
    assert(voidIdx == 0);

    // Register PRIM_INT at index 1
    uint32_t intIdx = writer.addPrimType("int", ATSigTag::PRIM_INT);
    assert(intIdx == 1);

    // Register FUNC(void -> int) as the entry-point type at index 2
    std::vector<uint32_t> params = {voidIdx};
    uint32_t funcIdx = writer.addFuncType("io_main", intIdx, params);
    assert(funcIdx == 2);

    // Register CLOSURE(i64 -> i64, 1 user param: i64) at index 3
    std::vector<uint32_t> closureParams = {intIdx};
    uint32_t closureIdx = writer.addClosureType("my_closure", intIdx, closureParams);
    assert(closureIdx == 3);

    // Register CLOSURE(i64 -> i64, 0 user params) at index 4 — zero-param
    // closure at end of type table (exercises the fixed bounds check).
    std::vector<uint32_t> emptyParams;
    uint32_t emptyClosureIdx = writer.addClosureType("empty_closure", intIdx, emptyParams);
    assert(emptyClosureIdx == 4);

    // Register FUTURE(i64) at index 5 — future type (exercises FUTURE
    // reader/writer/patch_types handling).
    uint32_t futureIdx = writer.addFutureType("my_future", intIdx);
    assert(futureIdx == 5);

    // Finalize with explicit entry-point metadata:
    // main_name = "io_main", main_type_index = 2 (NOT index 0!)
    return writer.finalize("io_main", funcIdx);
}

} // namespace

int main() {
    auto blob = buildBlob();

    // Read it back
    at::ATSigModule module;
    assert(at::ATSigReader::read(blob, module));

    // Verify version
    assert(module.version == 1);

    // Verify main_name
    assert(module.main_name == "io_main");

    // Verify main_type_index is NOT zero and points to the FUNC type (index 2)
    assert(module.main_type_index != 0);
    assert(module.main_type_index == 2);

    // Verify the type at that index is FUNC
    const at::ATSigTypeEntry* mainType = module.getType(module.main_type_index);
    assert(mainType != nullptr);
    assert(mainType->tag == ATSigTag::FUNC);

    // Verify the FUNC return type is PRIM_INT (index 1)
    assert(mainType->return_type_index == 1);
    const at::ATSigTypeEntry* retType = module.getType(mainType->return_type_index);
    assert(retType != nullptr);
    assert(retType->tag == ATSigTag::PRIM_INT);

    // Verify CLOSURE type at index 3
    assert(module.main_type_index == 2); // entry point is still FUNC at index 2
    const at::ATSigTypeEntry* closureType = module.getType(3);
    assert(closureType != nullptr);
    assert(closureType->tag == ATSigTag::CLOSURE);
    assert(closureType->return_type_index == 1); // returns PRIM_INT
    assert(closureType->param_count == 1); // 1 user param
    assert(closureType->param_type_indices[0] == 1); // user param is PRIM_INT

    // Verify zero-param CLOSURE type at index 4 (at end of type table)
    const at::ATSigTypeEntry* emptyClosureType = module.getType(4);
    assert(emptyClosureType != nullptr);
    assert(emptyClosureType->tag == ATSigTag::CLOSURE);
    assert(emptyClosureType->return_type_index == 1); // returns PRIM_INT
    assert(emptyClosureType->param_count == 0); // 0 user params
    assert(emptyClosureType->param_type_indices.empty());

    // Verify FUTURE type at index 5
    const at::ATSigTypeEntry* futureType = module.getType(5);
    assert(futureType != nullptr);
    assert(futureType->tag == ATSigTag::FUTURE);
    assert(futureType->target_type_index == 1); // wraps PRIM_INT

    std::cout << "sig_v1_roundtrip_test: PASS\n";
    return 0;
}
