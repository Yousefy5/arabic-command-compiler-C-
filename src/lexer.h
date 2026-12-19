#pragma once

#include <string>
#include <vector>

using namespace std;

enum class TokenType {
    KEYWORD,
    IDENTIFIER,
    NUMBER,
    ASSIGN,
    UNKNOWN
};

struct Token {
    TokenType type;
    string text;
};

bool isKeyword(const string& word);

vector<Token> tokenize(const string& line);

string trim(const string& s);
