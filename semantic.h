// semantic.h - Santa: Semantic Analysis
// NOTE: Statement / Operand / SymbolTable method names are PLACEHOLDERS.
// When Yousef's parser and Oraby's table are final, rename them here only.
#pragma once
#include <string>
#include <vector>
#include "symbol_table.h"   // Oraby: needs isDeclared, isInitialized, declare, assign

// ---- Placeholder statement format (to be replaced by Yousef's parser output) ----
enum class StmtType { Declare, Assign, Add, Subtract, Print, End };

struct Operand {
    bool isNumber = false;   // true: numeric literal, false: variable name
    std::string name;        // used when isNumber == false
    double value = 0;        // used when isNumber == true
};

struct Statement {
    StmtType type = StmtType::End;
    int line = 0;
    std::string target;              // Declare/Assign/Add/Subtract/Print: variable name
    std::vector<Operand> operands;   // Assign: [source], Add/Subtract: [amount]
};

// ---- Semantic errors ----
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

// ---- Analyzer ----
class SemanticAnalyzer {
public:
    explicit SemanticAnalyzer(SymbolTable& table) : table_(table) {}

    // Checks one statement. Returns the errors found (empty = statement is correct).
    // On a valid Declare/Assign it also updates the symbol table so later lines see it.
    std::vector<SemanticError> analyze(const Statement& stmt);

    // Checks a whole program, in order.
    std::vector<SemanticError> analyzeProgram(const std::vector<Statement>& program);

private:
    SymbolTable& table_;

    // Returns true if the variable is declared and has a value; otherwise records an error.
    bool requireUsable(const std::string& name, int line, SemanticErrorKind kindIfBad,
                       std::vector<SemanticError>& errors);
    bool checkOperand(const Operand& op, int line, SemanticErrorKind kindIfBad,
                      std::vector<SemanticError>& errors);
    void report(std::vector<SemanticError>& errors, SemanticErrorKind kind, int line,
                const std::string& message);
};
