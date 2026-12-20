#pragma once

#include <string>
#include <vector>

#include "codegen.h"
#include "symbol_table.h"

using namespace std;

class Interpreter {
public:
    bool run(const vector<Instruction>& program);

private:
    SymbolTable table;
    bool halted = false;

    bool execute(const Instruction& ins);
    bool getOperandValue(const Instruction& ins, int& out);
    bool error(const string& message);
};
