#include <vector>

#include "codegen.h"
#include "test_utils.h"

using namespace std;

static Stmt makeStmt(StmtKind kind, const string& target = "",
                     const string& operand = "") {
    Stmt s;
    s.kind = kind;
    s.target = target;
    s.operand = operand;
    return s;
}

static Stmt makeAssign(const string& target, int number) {
    Stmt s;
    s.kind = StmtKind::ASSIGN;
    s.target = target;
    s.operandIsNumber = true;
    s.operandNumber = number;
    return s;
}

static void testSingleInstructions() {
    CHECK(instructionToString(generateInstruction(makeStmt(StmtKind::DECLARE, "س"))) == "DECLARE س",
          "declare -> DECLARE");
    CHECK(instructionToString(generateInstruction(makeAssign("س", 10))) == "MOV س, 10",
          "assign -> MOV");
    CHECK(instructionToString(generateInstruction(makeStmt(StmtKind::ADD, "س", "ص"))) == "ADD س, ص",
          "add -> ADD");
    CHECK(instructionToString(generateInstruction(makeStmt(StmtKind::SUB, "س", "ص"))) == "SUB س, ص",
          "subtract -> SUB");
    CHECK(instructionToString(generateInstruction(makeStmt(StmtKind::PRINT, "س"))) == "PRINT س",
          "print -> PRINT");
    CHECK(instructionToString(generateInstruction(makeStmt(StmtKind::HALT))) == "HALT",
          "end -> HALT");
}

static void testFullProgram() {
    vector<Stmt> program = {
        makeStmt(StmtKind::DECLARE, "س"),
        makeStmt(StmtKind::DECLARE, "ص"),
        makeAssign("س", 10),
        makeAssign("ص", 20),
        makeStmt(StmtKind::ADD, "س", "ص"),
        makeStmt(StmtKind::PRINT, "س"),
        makeStmt(StmtKind::PRINT, "ص"),
        makeStmt(StmtKind::HALT),
    };

    vector<Instruction> code = generateCode(program);

    CHECK(code.size() == 8, "full program produces 8 instructions");
    CHECK(instructionToString(code[0]) == "DECLARE س", "program line 1");
    CHECK(instructionToString(code[1]) == "DECLARE ص", "program line 2");
    CHECK(instructionToString(code[2]) == "MOV س, 10", "program line 3");
    CHECK(instructionToString(code[3]) == "MOV ص, 20", "program line 4");
    CHECK(instructionToString(code[4]) == "ADD س, ص", "program line 5");
    CHECK(instructionToString(code[5]) == "PRINT س", "program line 6");
    CHECK(instructionToString(code[6]) == "PRINT ص", "program line 7");
    CHECK(instructionToString(code[7]) == "HALT", "program line 8");
}

static void testEmptyProgram() {
    vector<Stmt> empty;
    CHECK(generateCode(empty).empty(), "empty program produces no instructions");
}

int main() {
    testSingleInstructions();
    testFullProgram();
    testEmptyProgram();
    return TEST_REPORT();
}
