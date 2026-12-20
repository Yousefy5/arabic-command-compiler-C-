#include <fstream>
#include <iostream>
#include <string>
#include <vector>

#ifdef _WIN32
extern "C" __declspec(dllimport) int __stdcall SetConsoleOutputCP(unsigned int);
extern "C" __declspec(dllimport) int __stdcall SetConsoleCP(unsigned int);
#endif

#include "codegen.h"
#include "error.h"
#include "interpreter.h"
#include "lexer.h"
#include "parser.h"
#include "semantic.h"
#include "symbol_table.h"

using namespace std;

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
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif

    ifstream file;
    istream* in = &cin;
    bool showIR = false;

    for (int i = 1; i < argc; i++) {
        string arg = argv[i];
        if (arg == "--ir") {
            showIR = true;
        } else {
            file.open(arg);
            if (!file) {
                cerr << "Error: cannot open file: " << arg << "\n";
                return 1;
            }
            in = &file;
        }
    }

    vector<Stmt> stmts;
    vector<int> lineNumbers;
    bool hadError = false;
    string line;
    int lineNo = 0;

    while (getline(*in, line)) {
        lineNo++;
        if (lineNo == 1 && line.size() >= 3 && line.compare(0, 3, "\xEF\xBB\xBF") == 0) {
            line = line.substr(3);
        }
        line = trim(line);
        if (line.empty()) continue;
        if (line == "END" || line == "end") break;

        try {
            vector<Token> tokens = tokenize(line);
            Stmt s = parseLine(tokens);
            stmts.push_back(s);
            lineNumbers.push_back(lineNo);
            if (s.kind == StmtKind::HALT) {
                break;
            }
        } catch (const CompileError& e) {
            cerr << "Line " << lineNo << ": " << e.message << "\n";
            hadError = true;
        } catch (const exception& e) {
            cerr << "Line " << lineNo << ": " << e.what() << "\n";
            hadError = true;
        } catch (const string& e) {
            cerr << "Line " << lineNo << ": " << e << "\n";
            hadError = true;
        } catch (const char* e) {
            cerr << "Line " << lineNo << ": " << e << "\n";
            hadError = true;
        } catch (...) {
            cerr << "Line " << lineNo << ": unknown error\n";
            hadError = true;
        }
    }
    if (hadError) return 1;

    SymbolTable semanticTable;
    SemanticAnalyzer analyzer(semanticTable);

    vector<Statement> program;
    for (size_t i = 0; i < stmts.size(); i++) {
        program.push_back(toStatement(stmts[i], lineNumbers[i]));
    }

    vector<SemanticError> errors = analyzer.analyzeProgram(program);
    if (!errors.empty()) {
        for (const auto& e : errors) {
            cerr << e.message << "\n";
        }
        return 1;
    }

    vector<Instruction> code = generateCode(stmts);

    if (showIR) {
        cout << "--- Instructions ---\n";
        for (const auto& ins : code) {
            cout << instructionToString(ins) << "\n";
        }
        cout << "--- Output ---\n";
    }

    Interpreter interpreter;
    if (!interpreter.run(code)) return 1;

    return 0;
}
