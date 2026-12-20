// interpreter.cpp - Yousra: Interpreter
#include "interpreter.h"

#include <iostream>

bool Interpreter::error(const std::string& message) {
    std::cerr << "Execution error: " << message << "\n";
    return false;
}

// Gets the second value of an instruction: a number, or a variable's value.
bool Interpreter::getOperandValue(const Instruction& ins, int& out) {
    if (ins.operandIsNumber) {
        out = ins.operandNumber;
        return true;
    }
    const SymbolInfo* info = table.lookup(ins.operand);
    if (info == nullptr) {
        return error("variable not declared: " + ins.operand);
    }
    if (!info->initialized) {
        return error("variable has no value: " + ins.operand);
    }
    out = info->value;
    return true;
}

bool Interpreter::execute(const Instruction& ins) {
    switch (ins.op) {
        case OpCode::DECLARE:
            if (table.isDeclared(ins.target)) {
                return error("variable already declared: " + ins.target);
            }
            table.declare(ins.target);
            return true;

        case OpCode::MOV: {
            if (!table.isDeclared(ins.target)) {
                return error("variable not declared: " + ins.target);
            }
            int v;
            if (!getOperandValue(ins, v)) return false;
            table.assign(ins.target, v);
            return true;
        }

        case OpCode::ADD:
        case OpCode::SUB: {
            const SymbolInfo* info = table.lookup(ins.target);
            if (info == nullptr) {
                return error("variable not declared: " + ins.target);
            }
            if (!info->initialized) {
                return error("variable has no value: " + ins.target);
            }
            int v;
            if (!getOperandValue(ins, v)) return false;
            int result = (ins.op == OpCode::ADD) ? info->value + v
                                                 : info->value - v;
            table.assign(ins.target, result);
            return true;
        }

        case OpCode::PRINT: {
            const SymbolInfo* info = table.lookup(ins.target);
            if (info == nullptr) {
                return error("variable not declared: " + ins.target);
            }
            if (!info->initialized) {
                return error("variable has no value: " + ins.target);
            }
            std::cout << ins.target << " = " << info->value << "\n";
            return true;
        }

        case OpCode::HALT:
            halted = true;
            return true;
    }
    return error("unknown instruction");
}

bool Interpreter::run(const std::vector<Instruction>& program) {
    halted = false;
    for (const auto& ins : program) {
        if (!execute(ins)) return false;
        if (halted) break;
    }
    return true;
}
