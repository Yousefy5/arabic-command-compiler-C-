#include "parser.h"

#include <algorithm>

#include "error.h"

using namespace std;

Stmt parseLine(const vector<Token>& tok) {
    if (tok.empty()) throwErr("Lexical Error: Unknown Command");
    const Token& first = tok[0];

    if (first.type == TokenType::KEYWORD) {
        if (first.text == "عرف") {
            if (tok.size() == 2 && tok[1].type == TokenType::IDENTIFIER)
                return Stmt{StmtKind::DECLARE, tok[1].text, "", false, 0};
            throwErr("Syntax Error: Invalid Declare Statement");
        }
        if (first.text == "اجمع") {
            if (tok.size() == 3 && tok[1].type == TokenType::IDENTIFIER && tok[2].type == TokenType::IDENTIFIER)
                return Stmt{StmtKind::ADD, tok[1].text, tok[2].text, false, 0};
            throwErr("Syntax Error: Invalid Add Statement");
        }
        if (first.text == "اطرح") {
            if (tok.size() == 3 && tok[1].type == TokenType::IDENTIFIER && tok[2].type == TokenType::IDENTIFIER)
                return Stmt{StmtKind::SUB, tok[1].text, tok[2].text, false, 0};
            throwErr("Syntax Error: Invalid Subtract Statement");
        }
        if (first.text == "اطبع") {
            if (tok.size() == 2 && tok[1].type == TokenType::IDENTIFIER)
                return Stmt{StmtKind::PRINT, tok[1].text, "", false, 0};
            throwErr("Syntax Error: Invalid Print Statement");
        }
        if (first.text == "انتهى") {
            if (tok.size() == 1) return Stmt{StmtKind::HALT, "", "", false, 0};
            throwErr("Syntax Error: Invalid Halt Statement");
        }
    }

    if (first.type == TokenType::IDENTIFIER) {
        bool hasAssign = any_of(tok.begin(), tok.end(),
                                 [](const Token& t) { return t.type == TokenType::ASSIGN; });
        if (hasAssign) {
            if (tok.size() == 3 && tok[1].type == TokenType::ASSIGN &&
                (tok[2].type == TokenType::NUMBER || tok[2].type == TokenType::IDENTIFIER)) {
                Stmt s;
                s.kind = StmtKind::ASSIGN;
                s.target = tok[0].text;
                if (tok[2].type == TokenType::NUMBER) {
                    s.operandIsNumber = true;
                    s.operandNumber = stoi(tok[2].text);
                } else {
                    s.operand = tok[2].text;
                }
                return s;
            }
            throwErr("Syntax Error: Invalid Assignment Statement");
        }
    }

    throwErr("Lexical Error: Unknown Command");
}
