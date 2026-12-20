// test_interpreter.cpp - Yousra: Interpreter + integration tests
// Runs the whole path (lexer -> parser -> semantic -> codegen -> interpreter)
// on Arabic source text and checks the printed output and the result.
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "codegen.h"
#include "error.h"
#include "interpreter.h"
#include "lexer.h"
#include "parser.h"
#include "semantic.h"
#include "symbol_table.h"
#include "test_utils.h"

using namespace std;

namespace {

struct Result {
    bool ok = false;      // true if the program ran with no error
    string out;           // what the program printed
    string err;           // what was reported as an error
};

// Same pipeline as main.cpp, but reading from a string and capturing the output.
Result runSource(const string& source) {
    Result r;
    ostringstream outBuf, errBuf;
    streambuf* oldOut = cout.rdbuf(outBuf.rdbuf());
    streambuf* oldErr = cerr.rdbuf(errBuf.rdbuf());

    vector<Stmt> stmts;
    vector<int> lines;
    bool failed = false;

    istringstream in(source);
    string line;
    int lineNo = 0;
    while (getline(in, line)) {
        lineNo++;
        line = trim(line);
        if (line.empty()) continue;
        try {
            stmts.push_back(parseLine(tokenize(line)));
            lines.push_back(lineNo);
        } catch (const CompileError& e) {
            cerr << "Line " << lineNo << ": " << e.message << "\n";
            failed = true;
        }
    }

    if (!failed) {
        SymbolTable table;
        SemanticAnalyzer analyzer(table);
        vector<Statement> program;
        for (size_t i = 0; i < stmts.size(); i++) {
            const Stmt& s = stmts[i];
            Statement st;
            st.line = lines[i];
            st.target = s.target;
            switch (s.kind) {
                case StmtKind::DECLARE: st.type = StmtType::Declare;  break;
                case StmtKind::ASSIGN:  st.type = StmtType::Assign;   break;
                case StmtKind::ADD:     st.type = StmtType::Add;      break;
                case StmtKind::SUB:     st.type = StmtType::Subtract; break;
                case StmtKind::PRINT:   st.type = StmtType::Print;    break;
                case StmtKind::HALT:    st.type = StmtType::End;      break;
            }
            if (s.kind == StmtKind::ASSIGN || s.kind == StmtKind::ADD || s.kind == StmtKind::SUB) {
                Operand op;
                if (s.operandIsNumber) { op.isNumber = true; op.value = s.operandNumber; }
                else op.name = s.operand;
                st.operands.push_back(op);
            }
            program.push_back(st);
        }
        for (const auto& e : analyzer.analyzeProgram(program)) {
            cerr << e.message << "\n";
            failed = true;
        }
    }

    if (!failed) {
        Interpreter interpreter;
        failed = !interpreter.run(generateCode(stmts));
    }

    cout.rdbuf(oldOut);
    cerr.rdbuf(oldErr);
    r.ok = !failed;
    r.out = outBuf.str();
    r.err = errBuf.str();
    return r;
}

bool contains(const string& text, const string& part) {
    return text.find(part) != string::npos;
}

}  // namespace

int main() {
    // ---- Interpreter on its own: hand written instructions ----
    {
        Instruction i1; i1.op = OpCode::DECLARE; i1.target = "x";
        Instruction i2; i2.op = OpCode::MOV; i2.target = "x"; i2.operandIsNumber = true; i2.operandNumber = 5;
        Instruction i3; i3.op = OpCode::ADD; i3.target = "x"; i3.operandIsNumber = true; i3.operandNumber = 3;
        Instruction i4; i4.op = OpCode::PRINT; i4.target = "x";
        Instruction i5; i5.op = OpCode::HALT;

        ostringstream buf;
        streambuf* old = cout.rdbuf(buf.rdbuf());
        Interpreter interp;
        bool ok = interp.run({i1, i2, i3, i4, i5});
        cout.rdbuf(old);
        CHECK(ok && buf.str() == "x = 8\n", "interpreter: DECLARE, MOV, ADD, PRINT, HALT prints x = 8");
    }
    {
        Instruction i1; i1.op = OpCode::PRINT; i1.target = "y";
        ostringstream err;
        streambuf* old = cerr.rdbuf(err.rdbuf());
        Interpreter interp;
        bool ok = interp.run({i1});
        cerr.rdbuf(old);
        CHECK(!ok && contains(err.str(), "variable not declared"),
              "interpreter: printing an undeclared variable fails safely");
    }
    {
        Instruction i1; i1.op = OpCode::DECLARE; i1.target = "x";
        Instruction i2; i2.op = OpCode::PRINT; i2.target = "x";
        ostringstream err;
        streambuf* old = cerr.rdbuf(err.rdbuf());
        Interpreter interp;
        bool ok = interp.run({i1, i2});
        cerr.rdbuf(old);
        CHECK(!ok && contains(err.str(), "variable has no value"),
              "interpreter: printing a variable with no value fails safely");
    }
    {
        Instruction i1; i1.op = OpCode::DECLARE; i1.target = "x";
        Instruction i2; i2.op = OpCode::DECLARE; i2.target = "x";
        ostringstream err;
        streambuf* old = cerr.rdbuf(err.rdbuf());
        Interpreter interp;
        bool ok = interp.run({i1, i2});
        cerr.rdbuf(old);
        CHECK(!ok && contains(err.str(), "already declared"),
              "interpreter: declaring twice fails safely");
    }

    // ---- Whole pipeline: Arabic text in, printed output out ----
    {
        Result r = runSource("عرف س\nس = 5\nعرف ص\nص = 3\nاجمع س ص\nاطبع س\nاطرح س ص\nاطبع س\nانتهى\n");
        CHECK(r.ok && r.out == "س = 8\nس = 5\n", "full program: add and subtract print س = 8 then س = 5");
    }
    {
        Result r = runSource("عرف س\nس = 5\nعرف ص\nص = س\nاطبع ص\n");
        CHECK(r.ok && r.out == "ص = 5\n", "full program: copying a variable (ص = س)");
    }
    {
        Result r = runSource("عرف س\nس = 1\nانتهى\nاطبع س\n");
        CHECK(r.ok && r.out.empty(), "full program: nothing runs after انتهى");
    }
    {
        Result r = runSource("");
        CHECK(r.ok && r.out.empty(), "full program: an empty file does nothing");
    }
    {
        Result r = runSource("\n\nعرف س\n\nس = 2\n\nاطبع س\n");
        CHECK(r.ok && r.out == "س = 2\n", "full program: blank lines are ignored");
    }

    // ---- Errors found by each stage ----
    {
        Result r = runSource("كلام س\n");
        CHECK(!r.ok && contains(r.err, "Lexical Error: Unknown Command") && r.out.empty(),
              "lexical error: unknown word");
    }
    {
        Result r = runSource("عرف س1\n");
        CHECK(!r.ok && contains(r.err, "Invalid Declare Statement"), "syntax error: digit in a name");
    }
    {
        Result r = runSource("عرف س\nس = 1\nعرف ص\nص = 2\nاجمع س, ص\n");
        CHECK(!r.ok && contains(r.err, "Line 5") && contains(r.err, "Invalid Add Statement"),
              "syntax error: comma in an add statement (reports line 5)");
    }
    {
        Result r = runSource("عرف س\nس = 1\nاجمع س 3\n");
        CHECK(!r.ok && contains(r.err, "Invalid Add Statement"), "syntax error: number operand in an add");
    }
    {
        Result r = runSource("س = -5\n");
        CHECK(!r.ok && contains(r.err, "Invalid Assignment Statement"), "syntax error: negative number");
    }
    {
        Result r = runSource("اطبع س\n");
        CHECK(!r.ok && contains(r.err, "لم يتم تعريفه") && r.out.empty(),
              "semantic error: undeclared variable");
    }
    {
        Result r = runSource("عرف س\nعرف س\n");
        CHECK(!r.ok && contains(r.err, "معرّف من قبل"), "semantic error: duplicate declaration");
    }
    {
        Result r = runSource("عرف س\nاطبع س\n");
        CHECK(!r.ok && contains(r.err, "ليس له قيمة بعد"), "semantic error: variable has no value");
    }
    {
        Result r = runSource("عرف س\nس = 1\nاطبع س\nاطبع ص\n");
        CHECK(!r.ok && r.out.empty(), "semantic error stops the program before anything is printed");
    }

    return TEST_REPORT();
}
