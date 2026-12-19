// MOCK of Oraby's symbol table, for testing semantic.cpp only. Do NOT commit to main.
#pragma once
#include <string>
#include <unordered_map>

class SymbolTable {
    std::unordered_map<std::string, bool> vars_;  // name -> initialized
public:
    bool isDeclared(const std::string& n) const { return vars_.count(n) > 0; }
    bool isInitialized(const std::string& n) const {
        auto it = vars_.find(n);
        return it != vars_.end() && it->second;
    }
    bool declare(const std::string& n) { return vars_.emplace(n, false).second; }
    void assign(const std::string& n) { vars_[n] = true; }
};
