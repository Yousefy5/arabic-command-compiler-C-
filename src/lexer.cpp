#include "lexer.h"

#include <cctype>
#include <set>

using namespace std;

namespace {
const set<string> KEYWORDS = {"عرف", "اجمع", "اطرح", "اطبع", "انتهى"};
}

bool isKeyword(const string& word) {
    return KEYWORDS.count(word) != 0;
}

vector<Token> tokenize(const string& line) {
    vector<Token> tokens;
    size_t i = 0, n = line.size();

    while (i < n) {
        unsigned char c = static_cast<unsigned char>(line[i]);

        if (isspace(c)) {
            i++;
            continue;
        }

        if (c == '=') {
            tokens.push_back({TokenType::ASSIGN, "="});
            i++;
            continue;
        }

        if (isdigit(c)) {
            size_t start = i;
            while (i < n && isdigit(static_cast<unsigned char>(line[i]))) i++;
            tokens.push_back({TokenType::NUMBER, line.substr(start, i - start)});
            continue;
        }

        if (ispunct(c)) {
            tokens.push_back({TokenType::UNKNOWN, string(1, static_cast<char>(c))});
            i++;
            continue;
        }

        size_t start = i;
        while (i < n) {
            unsigned char cc = static_cast<unsigned char>(line[i]);
            if (isspace(cc) || cc == '=' || isdigit(cc) || ispunct(cc)) break;
            i++;
        }
        string word = line.substr(start, i - start);
        tokens.push_back({isKeyword(word) ? TokenType::KEYWORD : TokenType::IDENTIFIER, word});
    }

    return tokens;
}

string trim(const string& s) {
    size_t a = s.find_first_not_of(" \t\r\n");
    if (a == string::npos) return "";
    size_t b = s.find_last_not_of(" \t\r\n");
    return s.substr(a, b - a + 1);
}
