// Harness that executes tests/closure_test.at through the interpreter.
//
// The Makefile test loop only runs C++ tests (tests/*.cpp). closure_test.at
// is a fixture that was never executed. This harness reads the .at file and
// drives it through at::Interpreter, asserting the expected result.
//
// closure_test.at:
//   c = 42;
//   f = @ (x) { @< x + c; };
//   c = 99;
//   result1 = f(10);
//   result1;
//
// Expected: closure captures c by reference, so f(10) = 10 + 99 = 109.
#include "interpreter.h"
#include "parser.h"

#include <cassert>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

namespace {

std::string readFile(const std::string& path) {
    std::ifstream file(path);
    assert(file.is_open() && "cannot open fixture file");
    std::stringstream ss;
    ss << file.rdbuf();
    return ss.str();
}

} // namespace

int main() {
    std::string src = readFile("tests/closure_test.at");

    auto ast = at::parseSource(src);
    assert(ast != nullptr && "failed to parse closure_test.at");

    at::Interpreter interp;
    at::Value v = interp.run(ast);

    // result1 = f(10) = 10 + 99 = 109
    assert(v.kind == at::Value::Kind::Int && "closure_test.at result should be Int");
    assert(v.intValue.toInt64() == 109 &&
           "closure captures c by reference: f(10) = 10 + 99 = 109");

    std::cout << "closure_at_test: PASS (result = " << v.intValue.toInt64() << ")\n";
    return 0;
}
