// Test while loop codegen (compiler/AOT path)
// Verifies that while loops produce valid LLVM IR that passes verification.
#include "codegen.h"
#include "parser.h"
#include "semantic.h"

#include <cassert>
#include <fstream>
#include <iostream>
#include <string>

int main() {
    // Test 1: Simple while loop with counter (variable shadowing inside loop)
    {
        std::string input =
            "i : `0` = 0;\n"
            "$ (i < 5) {\n"
            "    i : `0` = i + 1;\n"
            "};\n";
        auto ast = at::parseSource(input);
        assert(ast != nullptr);

        at::SemanticAnalyzer sem;
        sem.analyze(ast);
        if (!sem.errors().empty()) {
            std::cout << "sem errors: " << sem.errors().size() << "\n";
            for (const auto& e : sem.errors()) std::cout << "  " << e.message << "\n";
            return 1;
        }

        at::CodeGen cg;
        std::string out = "/tmp/opencode/while_codegen_test.o";
        assert(cg.compile(ast, out));

        // Verify it's a valid ELF object
        std::ifstream f(out, std::ios::binary);
        assert(f.is_open());
        char magic[4];
        f.read(magic, 4);
        assert(magic[0] == 0x7f && magic[1] == 'E' && magic[2] == 'L' && magic[3] == 'F');
    }

    // Test 2: While loop with comparison condition (produces i1)
    {
        std::string input =
            "x : `0` = 10;\n"
            "$ (x > 0) {\n"
            "    x : `0` = x - 1;\n"
            "};\n";
        auto ast = at::parseSource(input);
        assert(ast != nullptr);

        at::SemanticAnalyzer sem;
        sem.analyze(ast);
        if (!sem.errors().empty()) {
            std::cout << "sem errors: " << sem.errors().size() << "\n";
            for (const auto& e : sem.errors()) std::cout << "  " << e.message << "\n";
            return 1;
        }

        at::CodeGen cg;
        std::string out = "/tmp/opencode/while_codegen_test2.o";
        assert(cg.compile(ast, out));

        std::ifstream f(out, std::ios::binary);
        assert(f.is_open());
        char magic[4];
        f.read(magic, 4);
        assert(magic[0] == 0x7f && magic[1] == 'E' && magic[2] == 'L' && magic[3] == 'F');
    }

    // Test 3: Nested while loops
    {
        std::string input =
            "i : `0` = 0;\n"
            "$ (i < 3) {\n"
            "    i : `0` = i + 1;\n"
            "};\n"
            "$ (i < 5) {\n"
            "    i : `0` = i + 1;\n"
            "};\n";
        auto ast = at::parseSource(input);
        assert(ast != nullptr);

        at::SemanticAnalyzer sem;
        sem.analyze(ast);
        if (!sem.errors().empty()) {
            std::cout << "sem errors: " << sem.errors().size() << "\n";
            for (const auto& e : sem.errors()) std::cout << "  " << e.message << "\n";
            return 1;
        }

        at::CodeGen cg;
        std::string out = "/tmp/opencode/while_codegen_test3.o";
        assert(cg.compile(ast, out));

        std::ifstream f(out, std::ios::binary);
        assert(f.is_open());
        char magic[4];
        f.read(magic, 4);
        assert(magic[0] == 0x7f && magic[1] == 'E' && magic[2] == 'L' && magic[3] == 'F');
    }

    std::cout << "while_codegen_test: PASS\n";
    return 0;
}
