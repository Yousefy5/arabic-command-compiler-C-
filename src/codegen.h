#pragma once

#include <string>
#include <vector>

#include "parser.h"

using namespace std;

enum class OpCode {
    DECLARE,
    MOV,
    ADD,
    SUB,
    PRINT,
    HALT
};

struct Instruction {
    OpCode op;
    string target;
    string operand;
    bool operandIsNumber = false;
    int operandNumber = 0;
};

Instruction generateInstruction(const Stmt& stmt);
vector<Instruction> generateCode(const vector<Stmt>& stmts);
string instructionToString(const Instruction& ins);
