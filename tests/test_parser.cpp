#include "parser.h"

#include <vector>

#include "error.h"
#include "lexer.h"
#include "test_utils.h"

using namespace std;

namespace {
vector<Token> toks(const string& line) { return tokenize(line); }
}  // namespace

int main() {
    {
        Stmt s = parseLine(toks("عرف س"));
        CHECK(s.kind == StmtKind::DECLARE && s.target == "س", "declare: عرف س");
    }
    {
        Stmt s = parseLine(toks("س = 10"));
        CHECK(s.kind == StmtKind::ASSIGN && s.target == "س" && s.operandIsNumber && s.operandNumber == 10,
              "assign: س = 10 (numeric literal operand)");
    }
    {
        Stmt s = parseLine(toks("س = ص"));
        CHECK(s.kind == StmtKind::ASSIGN && s.target == "س" && !s.operandIsNumber && s.operand == "ص",
              "assign: س = ص (variable operand)");
    }
    {
        Stmt s = parseLine(toks("اجمع س ص"));
        CHECK(s.kind == StmtKind::ADD && s.target == "س" && s.operand == "ص", "add: اجمع س ص");
    }
    {
        Stmt s = parseLine(toks("اطرح س ص"));
        CHECK(s.kind == StmtKind::SUB && s.target == "س" && s.operand == "ص", "subtract: اطرح س ص");
    }
    {
        Stmt s = parseLine(toks("اطبع س"));
        CHECK(s.kind == StmtKind::PRINT && s.target == "س", "print: اطبع س");
    }
    {
        Stmt s = parseLine(toks("انتهى"));
        CHECK(s.kind == StmtKind::HALT, "halt: انتهى");
    }

    CHECK_THROWS_MSG(parseLine(toks("عرف")), "Syntax Error: Invalid Declare Statement",
                      "declare with missing identifier");
    CHECK_THROWS_MSG(parseLine(toks("عرف س ص")), "Syntax Error: Invalid Declare Statement",
                      "declare with an extra token");
    CHECK_THROWS_MSG(parseLine(toks("اجمع س")), "Syntax Error: Invalid Add Statement",
                      "add with a missing operand");
    CHECK_THROWS_MSG(parseLine(toks("اطرح")), "Syntax Error: Invalid Subtract Statement",
                      "subtract with no operands");
    CHECK_THROWS_MSG(parseLine(toks("اطبع")), "Syntax Error: Invalid Print Statement",
                      "print with a missing identifier");
    CHECK_THROWS_MSG(parseLine(toks("انتهى س")), "Syntax Error: Invalid Halt Statement",
                      "halt with a trailing token");
    CHECK_THROWS_MSG(parseLine(toks("س = @")), "Syntax Error: Invalid Assignment Statement",
                      "assignment with an invalid operand token");
    CHECK_THROWS_MSG(parseLine(toks("س ص")), "Lexical Error: Unknown Command",
                      "two identifiers with no operator is an unknown command");
    CHECK_THROWS_MSG(parseLine(toks("@")), "Lexical Error: Unknown Command",
                      "a bare unrecognized symbol is an unknown command");
    CHECK_THROWS_MSG(parseLine({}), "Lexical Error: Unknown Command",
                      "an empty token list is an unknown command");

    return TEST_REPORT();
}
