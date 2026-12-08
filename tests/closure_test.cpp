// Regression test for closure capture-by-reference.
//
// Tests that closures capture variables by reference (heap boxed cell) so
// that:
//   - Reads inside the closure see the current value, not the capture-time value
//   - Mutations after closure creation are visible inside the closure
//   - Two closures capturing the same variable see the same cell
//
// Drives closure semantics through the interpreter/JIT.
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
    at::Interpreter interp;
    Result r{0, interp.run(ast)};
    return r;
}

bool isInt(const at::Value& v, long long n) {
    return v.kind == at::Value::Kind::Int && v.intValue.toInt64() == n;
}

} // namespace

int main() {
    // Simple closure without capture.
    {
        std::string src =
            "f = @ (x) { @< x + 1; };\n"
            "f(41);\n";
        auto r = run(src);
        assert(r.semErrors == 0 && "no semantic errors for simple closure");
        assert(isInt(r.value, 42) && "simple closure: f(41) = 42");
    }

    // Closure with captured variable, no mutation.
    {
        std::string src =
            "c = 42;\n"
            "f = @ (x) { @< x + c; };\n"
            "f(10);\n";
        auto r = run(src);
        assert(r.semErrors == 0 && "no semantic errors for capture no-mut");
        assert(isInt(r.value, 52) && "capture no-mut: f(10) = 10 + 42 = 52");
    }

    // Closure captures c by reference: c changes after capture, closure sees new value.
    {
        std::string src =
            "c = 42;\n"
            "f = @ (x) { @< x + c; };\n"
            "c = 99;\n"
            "result1 = f(10);\n"
            "result1;\n";
        auto r = run(src);
        assert(r.semErrors == 0 && "no semantic errors for closure test");
        assert(isInt(r.value, 109) && "closure captures c by reference: f(10) = 10 + 99 = 109");
    }

    // Two closures capturing the same variable both see mutations.
    {
        std::string src =
            "c = 0;\n"
            "f1 = @ (x) { @< x + c; };\n"
            "f2 = @ (x) { @< x + c; };\n"
            "c = 5;\n"
            "f1(10);\n"
            "f2(10);\n";
        auto r = run(src);
        assert(r.semErrors == 0);
        assert(isInt(r.value, 15) && "two closures share captured cell");
    }

    // Mutation inside closure updates shared cell.
    {
        std::string src =
            "c = 0;\n"
            "inc = @ () { c = c + 1; @< c; };\n"
            "inc();\n"
            "inc();\n"
            "c;\n";
        auto r = run(src);
        assert(r.semErrors == 0);
        assert(isInt(r.value, 2) && "closure mutation updates shared cell: c = 2");
    }

    std::cout << "closure_test: PASS\n";
    return 0;
}
