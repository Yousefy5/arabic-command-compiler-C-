#pragma once

#include <string>
#include <unordered_map>

using namespace std;

struct SymbolInfo {
    int value = 0;
    bool initialized = false;
};

class SymbolTable {
public:
    void declare(const string& name);

    void assign(const string& name, int value);

    const SymbolInfo* lookup(const string& name) const;
    SymbolInfo* lookup(const string& name);

    bool isDeclared(const string& name) const;

    bool isInitialized(const string& name) const;

private:
    unordered_map<string, SymbolInfo> table;
};
