// ============================================================================
// Calculator test — demanding test for integer arithmetic
// Operations: add, subtract, multiply, divide (truncating), modulo
// Type: int (`0`)
//
// Note: Decimal return types through the interpreter JIT path are a
// pre-existing limitation (closures always return i64). This test focuses
// on integer arithmetic which is fully supported.
// ============================================================================

#include "interpreter.h"
#include "parser.h"
#include "semantic.h"

#include <cassert>
#include <iostream>
#include <string>

namespace {

struct Result {
    size_t semErrors;
    at::Value value;
};

Result run(const std::string& src) {
    auto ast = at::parseSource(src);
    assert(ast != nullptr);
    at::SemanticAnalyzer sem;
    sem.analyze(ast);
    Result r{sem.errors().size(), {}};
    if (r.semErrors == 0) {
        at::Interpreter interp;
        r.value = interp.run(ast);
    }
    return r;
}

bool isInt(const at::Value& v, long long n) {
    return v.kind == at::Value::Kind::Int && v.intValue.toInt64() == n;
}

// Declare an int binary function and call it with two literals.
#define INT_BIN_TEST(name, op, a, b, expected)                                      \
    do {                                                                            \
        std::string src =                                                           \
            #name " : @? (a : `0`, b : `0`) -> (`0`) = @"                           \
            " (a : `0`, b : `0`) -> (`0`) { @< a " #op " b; };\n"                  \
            #name "(" #a ", " #b ");\n";                                            \
        auto r = run(src);                                                          \
        assert(r.semErrors == 0 && "no semantic errors for " #name);               \
        assert(isInt(r.value, expected) && #name "(" #a ", " #b " = " #expected);   \
    } while (0)

} // namespace

int main() {
    // ====================================================================
    // Basic integer arithmetic
    // ====================================================================

    INT_BIN_TEST(add_i, +, 100, 25, 125);    // 100 + 25 = 125
    INT_BIN_TEST(sub_i, -, 100, 25, 75);      // 100 - 25 = 75
    INT_BIN_TEST(mul_i, *, 7, 8, 56);         // 7 * 8 = 56
    INT_BIN_TEST(div_i, /, 100, 7, 14);       // 100 / 7 = 14 (truncated)
    INT_BIN_TEST(mod_i, %, 100, 7, 2);        // 100 % 7 = 2

    // ====================================================================
    // Negative integer arithmetic
    // ====================================================================

    INT_BIN_TEST(add_i_neg, +, -20, 5, -15);   // -20 + 5 = -15
    INT_BIN_TEST(sub_i_neg, -, 0, 100, -100);   // 0 - 100 = -100
    INT_BIN_TEST(mul_i_neg, *, -7, 8, -56);     // -7 * 8 = -56
    INT_BIN_TEST(div_i_neg, /, -100, 7, -14);   // -100 / 7 = -14 (truncated)
    INT_BIN_TEST(mod_i_neg, %, -7, 3, -1);      // -7 % 3 = -1 (sign of dividend)
    INT_BIN_TEST(mod_i_neg2, %, 7, -3, 1);      // 7 % -3 = 1 (sign of dividend)

    // ====================================================================
    // Zero edge cases
    // ====================================================================

    INT_BIN_TEST(add_i_zero, +, 0, 0, 0);      // 0 + 0 = 0
    INT_BIN_TEST(sub_i_zero, -, 0, 0, 0);      // 0 - 0 = 0
    INT_BIN_TEST(mul_i_zero, *, 0, 42, 0);     // 0 * 42 = 0
    INT_BIN_TEST(div_i_zero, /, 0, 5, 0);      // 0 / 5 = 0

    // ====================================================================
    // Large integer arithmetic
    // ====================================================================

    INT_BIN_TEST(add_i_large, +, 1000000, 2000000, 3000000LL);   // 1M + 2M = 3M
    INT_BIN_TEST(mul_i_large, *, 100000, 100000, 10000000000LL); // 100K * 100K = 10B

    // ====================================================================
    // Full calculator program: all operations combined
    // ====================================================================
    const std::string kFullCalc =
        "add_i : @? (a : `0`, b : `0`) -> (`0`) = @ (a : `0`, b : `0`) -> (`0`) { @< a + b; };\n"
        "sub_i : @? (a : `0`, b : `0`) -> (`0`) = @ (a : `0`, b : `0`) -> (`0`) { @< a - b; };\n"
        "mul_i : @? (a : `0`, b : `0`) -> (`0`) = @ (a : `0`, b : `0`) -> (`0`) { @< a * b; };\n"
        "div_i : @? (a : `0`, b : `0`) -> (`0`) = @ (a : `0`, b : `0`) -> (`0`) { @< a / b; };\n"
        "mod_i : @? (a : `0`, b : `0`) -> (`0`) = @ (a : `0`, b : `0`) -> (`0`) { @< a % b; };\n"
        "\n"
        // Integer arithmetic tests
        "r1 = add_i(100, 25);\n"      // 125
        "r2 = sub_i(100, 25);\n"      // 75
        "r3 = mul_i(7, 8);\n"         // 56
        "r4 = div_i(100, 7);\n"       // 14
        "r5 = mod_i(100, 7);\n"       // 2
        "r6 = add_i(-20, 5);\n"       // -15
        "r7 = sub_i(0, 100);\n"       // -100
        "r8 = mul_i(-7, 8);\n"        // -56
        "r9 = div_i(-100, 7);\n"      // -14
        "r10 = mod_i(-7, 3);\n"       // -1
        "\n"
        // Weighted checksum combining all results
        // 125 + 75*10 + 56*100 + 14*1000 + 2*10000 +
        // -15*100000 + -100*1000000 + -56*10000000 + -14*100000000 + -1*1000000000
        // = 125 + 750 + 5600 + 14000 + 20000 - 1500000 - 100000000 - 560000000 - 1400000000 - 1000000000
        "checksum = r1 + r2 * 10 + r3 * 100 + r4 * 1000 + r5 * 10000 +\n"
        "           r6 * 100000 + r7 * 1000000 + r8 * 10000000 + r9 * 100000000 + r10 * 1000000000;\n"
        "\n"
        "checksum;\n";

    {
        auto r = run(kFullCalc);
        assert(r.semErrors == 0 && "no semantic errors for full calculator");
        // Compute expected: 125 + 750 + 5600 + 14000 + 20000 - 1500000 - 100000000 - 560000000 - 1400000000 - 1000000000
        // = -3061459525
        assert(isInt(r.value, -3061459525LL) && "calculator checksum mismatch");
    }

    std::cout << "calculator_test: PASS (all integer operations verified)\n";
    return 0;
}
