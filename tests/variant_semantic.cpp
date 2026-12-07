#include "parser.h"
#include "semantic.h"
#include "types.h"
#include "sig_bridge.h"

#include <cassert>
#include <iostream>
#include <string>
#include <memory>

// Helper: find the type node (kind == "type") inside a stmt's expression subtree.
static at::AstPtr findTypeNode(const at::AstPtr& node) {
    if (!node) return nullptr;
    if (node->kind == "type") return node;
    for (const auto& c : node->children) {
        if (auto r = findTypeNode(c)) return r;
    }
    return nullptr;
}

int main() {
    // Test 1: Parse and semantically analyze a variant type declaration
    std::string input = "v := %{ Int: int, Dec: decimal, None };\n";
    at::AstPtr ast = at::parseSource(input);
    assert(ast != nullptr && "Failed to parse variant type declaration");

    at::SemanticAnalyzer sem;
    sem.analyze(ast);
    assert(sem.errors().empty() && "Semantic analysis should have no errors");

    // Find the type node in the AST
    at::AstPtr typeNode = findTypeNode(ast);
    assert(typeNode != nullptr && "Should find type node");
    at::TypePtr t = sem.typeOf(typeNode);
    assert(t != nullptr && "Type should be resolved");
    auto vt = std::dynamic_pointer_cast<at::VariantType>(t);
    assert(vt != nullptr && "Type should be VariantType");
    assert(vt->members.size() == 3 && "Should have 3 members");
    assert(vt->memberNames[0] == "Int" && "First member should be Int");
    assert(vt->memberNames[1] == "Dec" && "Second member should be Dec");
    assert(vt->memberNames[2] == "None" && "Third member should be None");
    assert(!vt->memberIsUnit[0] && "Int should not be unit");
    assert(!vt->memberIsUnit[1] && "Dec should not be unit");
    assert(vt->memberIsUnit[2] && "None should be unit");
    // Check member types — "int" resolves to ClassType named "int"
    assert(vt->members[0]->name == "int" && "Int member type should be named 'int'");
    assert(vt->members[1]->name == "decimal" && "Dec member type should be named 'decimal'");

    // Test 2: Unit-only variant (enum)
    std::string input2 = "e := %{ Red, Green, Blue };\n";
    at::AstPtr ast2 = at::parseSource(input2);
    assert(ast2 != nullptr && "Failed to parse enum type declaration");

    at::SemanticAnalyzer sem2;
    sem2.analyze(ast2);
    assert(sem2.errors().empty() && "Semantic analysis should have no errors for enum");

    at::AstPtr typeNode2 = findTypeNode(ast2);
    assert(typeNode2 != nullptr && "Should find type node");
    at::TypePtr t2 = sem2.typeOf(typeNode2);
    assert(t2 != nullptr && "Type should be resolved");
    auto vt2 = std::dynamic_pointer_cast<at::VariantType>(t2);
    assert(vt2 != nullptr && "Type should be VariantType");
    assert(vt2->members.size() == 3 && "Enum should have 3 members");
    assert(vt2->memberNames[0] == "Red" && "First member should be Red");
    assert(vt2->memberNames[1] == "Green" && "Second member should be Green");
    assert(vt2->memberNames[2] == "Blue" && "Third member should be Blue");
    assert(vt2->memberIsUnit[0] && "Red should be unit");
    assert(vt2->memberIsUnit[1] && "Green should be unit");
    assert(vt2->memberIsUnit[2] && "Blue should be unit");

    // Test 3: Verify signature bridge round-trip
    std::string input3 = "w := %{ Int: int, None };\n";
    at::AstPtr ast3 = at::parseSource(input3);
    assert(ast3 != nullptr && "Failed to parse variant type declaration");

    at::SemanticAnalyzer sem3;
    sem3.analyze(ast3);
    assert(sem3.errors().empty() && "Semantic analysis should have no errors");

    at::AstPtr typeNode3 = findTypeNode(ast3);
    assert(typeNode3 != nullptr && "Should find type node");
    at::TypePtr t3 = sem3.typeOf(typeNode3);
    assert(t3 != nullptr && "Type should be resolved");
    auto vt3 = std::dynamic_pointer_cast<at::VariantType>(t3);
    assert(vt3 != nullptr && "Type should be VariantType");

    // Convert to BinSigType
    at::BinSigType bt = at::typeToBinSig(t3);
    assert(bt.tag == at::BinSigType::Variant && "Should encode as Variant tag");
    assert(bt.variantMembers.size() == 2 && "Should have 2 members");
    assert(bt.variantMemberNames[0] == "Int" && "First member name should be Int");
    assert(bt.variantMemberNames[1] == "None" && "Second member name should be None");
    assert(bt.variantMemberIsUnit[1] && "None should be unit");

    // Convert back
    at::TypePtr t4 = at::binSigToType(bt);
    auto vt4 = std::dynamic_pointer_cast<at::VariantType>(t4);
    assert(vt4 != nullptr && "Should decode back to VariantType");
    assert(vt4->members.size() == 2 && "Should have 2 members after round-trip");
    assert(vt4->memberNames[0] == "Int" && "First member name should be Int after round-trip");
    assert(vt4->memberNames[1] == "None" && "Second member name should be None after round-trip");
    assert(vt4->memberIsUnit[1] && "None should be unit after round-trip");

    std::cout << "variant_semantic: PASS\n";
    return 0;
}
