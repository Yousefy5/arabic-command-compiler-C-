// test_semantic.cpp - Santa: unit tests for semantic analysis
#include <iostream>
#include "semantic.h"

static int passed = 0, failed = 0;

static Operand num(double v) { Operand o; o.isNumber = true; o.value = v; return o; }
static Operand var(const std::string& n) { Operand o; o.name = n; return o; }
static Statement st(StmtType t, const std::string& target, std::vector<Operand> ops = {}, int line = 1) {
    Statement s; s.type = t; s.target = target; s.operands = ops; s.line = line; return s;
}

static void expectKinds(const char* name, const std::vector<Statement>& prog,
                        const std::vector<SemanticErrorKind>& expected) {
    SymbolTable t; SemanticAnalyzer a(t);
    auto errs = a.analyzeProgram(prog);
    bool ok = errs.size() == expected.size();
    for (size_t i = 0; ok && i < errs.size(); ++i) ok = errs[i].kind == expected[i];
    std::cout << (ok ? "[PASS] " : "[FAIL] ") << name << "\n";
    if (!ok) { for (auto& e : errs) std::cout << "       got: " << e.message << "\n"; }
    ok ? ++passed : ++failed;
}

int main() {
    using K = SemanticErrorKind; using T = StmtType;

    expectKinds("valid program", {
        st(T::Declare, "x", {}, 1), st(T::Assign, "x", {num(5)}, 2),
        st(T::Add, "x", {num(3)}, 3), st(T::Subtract, "x", {num(1)}, 4),
        st(T::Print, "x", {}, 5), st(T::End, "", {}, 6)}, {});

    expectKinds("undeclared in assign", {st(T::Assign, "x", {num(1)})}, {K::UndeclaredVariable});
    expectKinds("undeclared in add", {st(T::Add, "x", {num(1)})}, {K::UndeclaredVariable});
    expectKinds("undeclared in print", {st(T::Print, "x")}, {K::UndeclaredVariable});
    expectKinds("duplicate declaration", {st(T::Declare, "x"), st(T::Declare, "x")}, {K::DuplicateDeclaration});
    expectKinds("print uninitialized", {st(T::Declare, "x"), st(T::Print, "x")}, {K::UninitializedVariable});
    expectKinds("add to uninitialized", {st(T::Declare, "x"), st(T::Add, "x", {num(1)})}, {K::UninitializedVariable});
    expectKinds("assign from uninitialized var", {
        st(T::Declare, "x"), st(T::Declare, "y"), st(T::Assign, "y", {var("x")})}, {K::UninitializedVariable});
    expectKinds("assign from undeclared var", {
        st(T::Declare, "y"), st(T::Assign, "y", {var("z")})}, {K::UndeclaredVariable});
    expectKinds("assign wrong operand count", {
        st(T::Declare, "x"), st(T::Assign, "x", {})}, {K::InvalidAssignment});
    expectKinds("arithmetic wrong operand count", {
        st(T::Declare, "x"), st(T::Assign, "x", {num(1)}), st(T::Add, "x", {})}, {K::InvalidArithmetic});
    expectKinds("arithmetic undeclared operand", {
        st(T::Declare, "x"), st(T::Assign, "x", {num(1)}), st(T::Subtract, "x", {var("q")})}, {K::UndeclaredVariable});
    expectKinds("empty operand name", {
        st(T::Declare, "x"), st(T::Assign, "x", {var("")})}, {K::InvalidAssignment});
    expectKinds("failed assign does not initialize", {
        st(T::Declare, "x"), st(T::Assign, "x", {var("nope")}), st(T::Print, "x")},
        {K::UndeclaredVariable, K::UninitializedVariable});
    expectKinds("variable-to-variable assign ok", {
        st(T::Declare, "x"), st(T::Declare, "y"), st(T::Assign, "x", {num(2)}), st(T::Assign, "y", {var("x")}),
        st(T::Print, "y")}, {});

    std::cout << passed << " passed, " << failed << " failed\n";
    return failed ? 1 : 0;
}
