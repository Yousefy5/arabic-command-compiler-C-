#pragma once

#include <string>
#include <vector>

#include "parser.h"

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
    std::string target;
    std::string operand;
    bool operandIsNumber = false;
    int operandNumber = 0;
};

Instruction generateInstruction(const Stmt& stmt);
std::vector<Instruction> generateCode(const std::vector<Stmt>& stmts);
std::string instructionToString(const Instruction& ins);