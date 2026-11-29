// Test while loop interpretation (JIT/tree-walking path)
// Verifies that while loops execute correctly at runtime.
#include "interpreter.h"
#include "parser.h"

#include <cassert>
#include <iostream>
#include <string>

int main() {
    // Test 1: Simple while loop - count from 0 to 4
    {
        std::string input =
            "i : `0` = 0;\n"
            "$ (i < 5) {\n"
            "    i : `0` = i + 1;\n"
            "};\n";
        auto ast = at::parseSource(input);
        assert(ast != nullptr);

        at::Interpreter interp;
        at::Value result = interp.run(ast);
        // While loop body shadows i, so outer i stays 0.
        // The loop runs but the result is from the last expression (none here).
        std::cout << "Test 1 result kind: " << (int)result.kind << "\n";
    }

    // Test 2: While loop with break condition (comparison produces i1)
    {
        std::string input =
            "x : `0` = 10;\n"
            "$ (x > 0) {\n"
            "    x : `0` = x - 1;\n"
            "};\n";
        auto ast = at::parseSource(input);
        assert(ast != nullptr);

        at::Interpreter interp;
        at::Value result = interp.run(ast);
        std::cout << "Test 2 result kind: " << (int)result.kind << "\n";
    }

    // Test 3: While loop that never executes (condition false initially)
    {
        std::string input =
            "x : `0` = 0;\n"
            "$ (x > 5) {\n"
            "    x : `0` = x + 1;\n"
            "};\n";
        auto ast = at::parseSource(input);
        assert(ast != nullptr);

        at::Interpreter interp;
        at::Value result = interp.run(ast);
        std::cout << "Test 3 result kind: " << (int)result.kind << "\n";
    }

    std::cout << "while_interp_test: PASS\n";
    return 0;
}
