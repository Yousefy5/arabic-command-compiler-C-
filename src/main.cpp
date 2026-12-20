// main.cpp - Yousra: Integration
// Pipeline: Lexer -> Parser -> Semantic -> CodeGen -> Interpreter
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

#ifdef _WIN32
// declared by hand: including <windows.h> clashes with our own names
extern "C" __declspec(dllimport) int __stdcall SetConsoleOutputCP(unsigned int);
#endif

#include "codegen.h"
#include "error.h"
#include "interpreter.h"
#include "lexer.h"
#include "parser.h"
#include "semantic.h"
#include "symbol_table.h"

// Converts Yousef's Stmt into the Statement format that Santa's analyzer uses.
static Statement toStatement(const Stmt& s, int line) {
    Statement st;
    st.line = line;
    st.target = s.target;

    switch (s.kind) {
        case StmtKind::DECLARE: st.type = StmtType::Declare;  break;
        case StmtKind::ASSIGN:  st.type = StmtType::Assign;   break;
        case StmtKind::ADD:     st.type = StmtType::Add;      break;
        case StmtKind::SUB:     st.type = StmtType::Subtract; break;
        case StmtKind::PRINT:   st.type = StmtType::Print;    break;
        case StmtKind::HALT:    st.type = StmtType::End;      break;
    }

    if (s.kind == StmtKind::ASSIGN || s.kind == StmtKind::ADD ||
        s.kind == StmtKind::SUB) {
        Operand op;
        if (s.operandIsNumber) {
            op.isNumber = true;
            op.value = s.operandNumber;
        } else {
            op.name = s.operand;
        }
        st.operands.push_back(op);
    }
    return st;
}

int main(int argc, char* argv[]) {
#ifdef _WIN32
    SetConsoleOutputCP(65001);   // show Arabic correctly
#endif

    // 1) Read the source: from a file if given, otherwise from the console.
    std::ifstream file;
    std::istream* in = &std::cin;
    bool showIR = false;

    for (int i = 1; i < argc; i++) {
        std::string arg = argv[i];
        if (arg == "--ir") {
            showIR = true;
        } else {
            file.open(arg);
            if (!file) {
                std::cerr << "Error: cannot open file: " << arg << "\n";
                return 1;
            }
            in = &file;
        }
    }

    // 2) Lexer + Parser, line by line.
    std::vector<Stmt> stmts;
    std::vector<int> lineNumbers;
    bool hadError = false;
    std::string line;
    int lineNo = 0;

    while (std::getline(*in, line)) {
        lineNo++;
        // remove UTF-8 BOM on the first line
        if (lineNo == 1 && line.size() >= 3 && line.compare(0, 3, "\xEF\xBB\xBF") == 0) {
            line = line.substr(3);
        }
        line = trim(line);
        if (line.empty()) continue;

        try {
            std::vector<Token> tokens = tokenize(line);
            Stmt s = parseLine(tokens);
            stmts.push_back(s);
            lineNumbers.push_back(lineNo);
        } catch (const CompileError& e) {
            std::cerr << "Line " << lineNo << ": " << e.message << "\n";
            hadError = true;
        } catch (const std::exception& e) {
            std::cerr << "Line " << lineNo << ": " << e.what() << "\n";
            hadError = true;
        } catch (const std::string& e) {
            std::cerr << "Line " << lineNo << ": " << e << "\n";
            hadError = true;
        } catch (const char* e) {
            std::cerr << "Line " << lineNo << ": " << e << "\n";
            hadError = true;
        } catch (...) {
            std::cerr << "Line " << lineNo << ": unknown error\n";
            hadError = true;
        }
    }
    if (hadError) return 1;

    // 3) Semantic analysis (uses Oraby's symbol table).
    SymbolTable semanticTable;
    SemanticAnalyzer analyzer(semanticTable);

    std::vector<Statement> program;
    for (size_t i = 0; i < stmts.size(); i++) {
        program.push_back(toStatement(stmts[i], lineNumbers[i]));
    }

    std::vector<SemanticError> errors = analyzer.analyzeProgram(program);
    if (!errors.empty()) {
        for (const auto& e : errors) {
            std::cerr << e.message << "\n";
        }
        return 1;
    }

    // 4) Code generation (Menna).
    std::vector<Instruction> code = generateCode(stmts);

    if (showIR) {
        std::cout << "--- Instructions ---\n";
        for (const auto& ins : code) {
            std::cout << instructionToString(ins) << "\n";
        }
        std::cout << "--- Output ---\n";
    }

    // 5) Run (Yousra).
    Interpreter interpreter;
    if (!interpreter.run(code)) return 1;

    return 0;
}
