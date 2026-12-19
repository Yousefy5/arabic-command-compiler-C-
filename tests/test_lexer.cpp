#include "lexer.h"

#include <initializer_list>
#include <string>
#include <utility>
#include <vector>

#include "test_utils.h"

using namespace std;

namespace {

bool matches(const vector<Token>& tokens,
             initializer_list<pair<TokenType, string>> expected) {
    if (tokens.size() != expected.size()) return false;
    size_t i = 0;
    for (auto& e : expected) {
        if (tokens[i].type != e.first || tokens[i].text != e.second) return false;
        i++;
    }
    return true;
}

}  // namespace

int main() {
    CHECK(tokenize("").empty(), "empty line produces no tokens");
    CHECK(tokenize("   \t  ").empty(), "whitespace-only line produces no tokens");

    CHECK(matches(tokenize("عرف س"), {{TokenType::KEYWORD, "عرف"}, {TokenType::IDENTIFIER, "س"}}),
          "declare keyword + identifier");

    CHECK(matches(tokenize("س = 10"),
                  {{TokenType::IDENTIFIER, "س"}, {TokenType::ASSIGN, "="}, {TokenType::NUMBER, "10"}}),
          "identifier, assign, multi-digit number stays one token");

    CHECK(matches(tokenize("اجمع س ص"),
                  {{TokenType::KEYWORD, "اجمع"}, {TokenType::IDENTIFIER, "س"}, {TokenType::IDENTIFIER, "ص"}}),
          "add keyword with two identifiers");

    CHECK(matches(tokenize("اطرح س ص"),
                  {{TokenType::KEYWORD, "اطرح"}, {TokenType::IDENTIFIER, "س"}, {TokenType::IDENTIFIER, "ص"}}),
          "subtract keyword with two identifiers");

    CHECK(matches(tokenize("اطبع س"), {{TokenType::KEYWORD, "اطبع"}, {TokenType::IDENTIFIER, "س"}}),
          "print keyword + identifier");

    CHECK(matches(tokenize("انتهى"), {{TokenType::KEYWORD, "انتهى"}}), "halt keyword alone");

    CHECK(matches(tokenize("@"), {{TokenType::UNKNOWN, "@"}}), "unrecognized punctuation becomes UNKNOWN");

    CHECK(matches(tokenize("ناتج"), {{TokenType::IDENTIFIER, "ناتج"}}),
          "a non-keyword Arabic word is an IDENTIFIER, not a KEYWORD");

    CHECK(isKeyword("عرف") && isKeyword("اجمع") && isKeyword("اطرح") && isKeyword("اطبع") && isKeyword("انتهى"),
          "all five required keywords are recognized");
    CHECK(!isKeyword("س"), "a plain identifier is not a keyword");

    CHECK(tokenize("  عرف   س  ").size() == 2, "extra surrounding/internal whitespace is ignored");

    CHECK(trim("   hello  ") == "hello", "trim strips surrounding whitespace");
    CHECK(trim("\tEND\r\n") == "END", "trim strips tabs/CR/LF");
    CHECK(trim("   ").empty(), "trim of a whitespace-only string is empty");

    return TEST_REPORT();
}
