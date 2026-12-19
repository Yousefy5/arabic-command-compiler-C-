#pragma once

#include <string>
#include <vector>

#include "lexer.h"

using namespace std;

enum class StmtKind {
    DECLARE,
    ASSIGN,
    ADD,
    SUB,
    PRINT,
    HALT
};

struct Stmt {
    StmtKind kind;
    string target;
    string operand;
    bool operandIsNumber = false;
    int operandNumber = 0;
};

Stmt parseLine(const vector<Token>& tokens);
