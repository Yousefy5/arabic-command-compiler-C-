#pragma once

#include <string>
#include <vector>

#include "symbol_table.h"

using namespace std;

enum class StmtType { Declare, Assign, Add, Subtract, Print, End };

struct Operand {
    bool isNumber = false;
    string name;
    double value = 0;
};

struct Statement {
    StmtType type = StmtType::End;
    int line = 0;
    string target;
    vector<Operand> operands;
};

enum class SemanticErrorKind {
    UndeclaredVariable,
    DuplicateDeclaration,
    UninitializedVariable,
    InvalidAssignment,
    InvalidArithmetic,
    InvalidPrint
};

struct SemanticError {
    SemanticErrorKind kind;
    int line;
    string message;
};

class SemanticAnalyzer {
public:
    explicit SemanticAnalyzer(SymbolTable& table) : table_(table) {}

    vector<SemanticError> analyze(const Statement& stmt);

    vector<SemanticError> analyzeProgram(const vector<Statement>& program);

private:
    SymbolTable& table_;

    bool requireUsable(const string& name, int line, vector<SemanticError>& errors);
    bool checkOperand(const Operand& op, int line, SemanticErrorKind kindIfBad,
                       vector<SemanticError>& errors);
    void report(vector<SemanticError>& errors, SemanticErrorKind kind, int line,
                const string& message);
};
