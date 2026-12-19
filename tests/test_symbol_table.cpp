#include "symbol_table.h"

#include "error.h"
#include "test_utils.h"

using namespace std;

int main() {
    SymbolTable sym;

    CHECK(!sym.isDeclared("س"), "undeclared variable isDeclared returns false");
    CHECK(!sym.isInitialized("س"), "undeclared variable isInitialized returns false");
    CHECK(sym.lookup("س") == nullptr, "lookup of undeclared variable returns nullptr");

    sym.declare("س");
    CHECK(sym.isDeclared("س"), "declared variable isDeclared returns true");
    CHECK(!sym.isInitialized("س"), "newly declared variable is not initialized");
    {
        const SymbolInfo* info = sym.lookup("س");
        CHECK(info != nullptr && !info->initialized && info->value == 0,
              "lookup returns uninitialized SymbolInfo after declare");
    }

    CHECK_THROWS_MSG(sym.declare("س"), "Semantic Error: Variable Already Declared",
                     "duplicate declare throws CompileError");

    sym.assign("س", 10);
    CHECK(sym.isInitialized("س"), "variable is initialized after assign");
    {
        const SymbolInfo* info = sym.lookup("س");
        CHECK(info != nullptr && info->initialized && info->value == 10,
              "lookup reflects assigned value 10");
    }

    sym.assign("س", 42);
    {
        const SymbolInfo* info = sym.lookup("س");
        CHECK(info != nullptr && info->value == 42,
              "assign updates existing variable value to 42");
    }

    CHECK_THROWS_MSG(sym.assign("ص", 5), "Semantic Error: Undeclared Variable",
                     "assign to undeclared variable throws CompileError");

    sym.declare("مجموع");
    sym.assign("مجموع", -7);
    {
        SymbolInfo* info = sym.lookup("مجموع");
        CHECK(sym.isDeclared("مجموع") && sym.isInitialized("مجموع") &&
                  info != nullptr && info->value == -7,
              "multi-character UTF-8 Arabic identifier and negative value work");
    }

    CHECK_THROWS_MSG(sym.declare(""), "Semantic Error: Empty Variable Name",
                     "declaring empty variable name throws CompileError");

    return TEST_REPORT();
}
