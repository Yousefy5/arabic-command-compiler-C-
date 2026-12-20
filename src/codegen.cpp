#include "codegen.h"

using namespace std;

Instruction generateInstruction(const Stmt& stmt) {
    Instruction ins;
    ins.target = stmt.target;
    ins.operand = stmt.operand;
    ins.operandIsNumber = stmt.operandIsNumber;
    ins.operandNumber = stmt.operandNumber;

    switch (stmt.kind) {
        case StmtKind::DECLARE: ins.op = OpCode::DECLARE; break;
        case StmtKind::ASSIGN:  ins.op = OpCode::MOV;     break;
        case StmtKind::ADD:     ins.op = OpCode::ADD;     break;
        case StmtKind::SUB:     ins.op = OpCode::SUB;     break;
        case StmtKind::PRINT:   ins.op = OpCode::PRINT;   break;
        case StmtKind::HALT:    ins.op = OpCode::HALT;    break;
    }
    return ins;
}

vector<Instruction> generateCode(const vector<Stmt>& stmts) {
    vector<Instruction> code;
    for (const auto& s : stmts) {
        code.push_back(generateInstruction(s));
    }
    return code;
}

string instructionToString(const Instruction& ins) {
    string second = ins.operandIsNumber ? to_string(ins.operandNumber) : ins.operand;
    switch (ins.op) {
        case OpCode::DECLARE: return "DECLARE " + ins.target;
        case OpCode::MOV:     return "MOV " + ins.target + ", " + second;
        case OpCode::ADD:     return "ADD " + ins.target + ", " + second;
        case OpCode::SUB:     return "SUB " + ins.target + ", " + second;
        case OpCode::PRINT:   return "PRINT " + ins.target;
        case OpCode::HALT:    return "HALT";
    }
    return "";
}
