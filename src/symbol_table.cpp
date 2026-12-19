#include "symbol_table.h"

#include "error.h"

using namespace std;

void SymbolTable::declare(const string& name) {
    if (name.empty()) {
        throwErr("Semantic Error: Empty Variable Name");
    }
    if (isDeclared(name)) {
        throwErr("Semantic Error: Variable Already Declared");
    }
    table.emplace(name, SymbolInfo{0, false});
}

void SymbolTable::assign(const string& name, int value) {
    auto it = table.find(name);
    if (it == table.end()) {
        throwErr("Semantic Error: Undeclared Variable");
    }
    it->second.value = value;
    it->second.initialized = true;
}

const SymbolInfo* SymbolTable::lookup(const string& name) const {
    auto it = table.find(name);
    if (it == table.end()) {
        return nullptr;
    }
    return &it->second;
}

SymbolInfo* SymbolTable::lookup(const string& name) {
    auto it = table.find(name);
    if (it == table.end()) {
        return nullptr;
    }
    return &it->second;
}

bool SymbolTable::isDeclared(const string& name) const {
    return table.find(name) != table.end();
}

bool SymbolTable::isInitialized(const string& name) const {
    auto it = table.find(name);
    if (it == table.end()) {
        return false;
    }
    return it->second.initialized;
}
