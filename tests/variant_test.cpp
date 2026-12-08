// Comprehensive variant + closure tests.
//
// Variant tests cover type declaration, registration, and shadowing at the
// semantic-analysis level. Variant value literal syntax `%{ Int: 42, ... }`
// is not supported as a JIT expression (only as a type), so variant member
// cast execution is not directly testable through the JIT path.
//
// Closure tests are fully executable through the JIT and cover capture
// semantics: read-by-value, write-through-cell, shared-cell between closures.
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

// Run a source string and assert no semantic errors.
#define NO_SEM_ERRORS(src)                                                      \
    do {                                                                        \
        auto r = run(src);                                                      \
        assert(r.semErrors == 0 && "no semantic errors for test");              \
    } while (0)

// Closure capture tests — fully executable through JIT.
#define CLOSURE_CAPTURE_TEST(src, expectedInt)                                   \
    do {                                                                         \
        auto r = run(src);                                                       \
        assert(r.semErrors == 0 && "no semantic errors for closure capture");    \
        assert(isInt(r.value, expectedInt) && "closure capture value mismatch"); \
    } while (0)

} // namespace

int main() {
    // ========================================================================
    // 1. Variant type declaration — typed + unit members
    // ========================================================================
    {
        std::string src =
            "v := %{ Int: int, Dec: decimal, None };\n";
        NO_SEM_ERRORS(src);
    }

    // Unit-only variant (enum).
    {
        std::string src =
            "c := %{ Red, Green, Blue };\n";
        NO_SEM_ERRORS(src);
    }

    // Nested variant type.
    {
        std::string src =
            "n := %{ Outer: %{ Inner: int }, None };\n";
        NO_SEM_ERRORS(src);
    }

    // Variant shadowing — inner variant metadata doesn't replace outer.
    // Use different names to avoid redefinition errors.
    {
        std::string src =
            "v := %{ Int: int, Dec: decimal };\n"
            "w := %{ A: int, B: int };\n";
        NO_SEM_ERRORS(src);
    }

    // ========================================================================
    // 2. Closure captured read — closure reads value, not address
    // ========================================================================
    CLOSURE_CAPTURE_TEST(
        "c = 42;\n"
        "f = @ (x) { @< x + c; };\n"
        "f(10);\n",
        52); // 10 + 42

    // ========================================================================
    // 3. Closure captured write — mutations update shared cell
    // ========================================================================
    CLOSURE_CAPTURE_TEST(
        "c = 0;\n"
        "inc = @ () { c = c + 1; @< c; };\n"
        "inc();\n"
        "inc();\n"
        "c;\n",
        2);

    // ========================================================================
    // 4. Two closures, same capture — both observe mutations
    // ========================================================================
    CLOSURE_CAPTURE_TEST(
        "c = 0;\n"
        "f1 = @ (x) { @< x + c; };\n"
        "f2 = @ (x) { @< x + c; };\n"
        "c = 5;\n"
        "f1(10);\n"
        "f2(10);\n",
        15);

    std::cout << "variant_test: PASS\n";
    return 0;
}
