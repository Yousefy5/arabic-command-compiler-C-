#pragma once
#include <string>
#include <vector>
#include "symbol_table.h"   

enum class StmtType { Declare, Assign, Add, Subtract, Print, End };

struct Operand {
    bool isNumber = false;   
    std::string name;        
    double value = 0;        
};

struct Statement {
    StmtType type = StmtType::End;
    int line = 0;
    std::string target;              
    std::vector<Operand> operands;   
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
    std::string message;
};

class SemanticAnalyzer {
public:
    explicit SemanticAnalyzer(SymbolTable& table) : table_(table) {}

  
    std::vector<SemanticError> analyze(const Statement& stmt);

    std::vector<SemanticError> analyzeProgram(const std::vector<Statement>& program);

private:
    SymbolTable& table_;

    bool requireUsable(const std::string& name, int line, SemanticErrorKind kindIfBad,
                       std::vector<SemanticError>& errors);
    bool checkOperand(const Operand& op, int line, SemanticErrorKind kindIfBad,
                      std::vector<SemanticError>& errors);
    void report(std::vector<SemanticError>& errors, SemanticErrorKind kind, int line,
                const std::string& message);
};
