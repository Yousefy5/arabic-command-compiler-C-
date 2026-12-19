// interpreter.h - Yousra: Interpreter
#pragma once

#include <string>
#include <vector>

#include "codegen.h"
#include "symbol_table.h"

class Interpreter {
public:
    // Runs the program. Returns false if an execution error happened.
    bool run(const std::vector<Instruction>& program);

private:
    SymbolTable table;   // fresh table, used only while running
    bool halted = false;

    bool execute(const Instruction& ins);
    bool getOperandValue(const Instruction& ins, int& out);
    bool error(const std::string& message);
};
