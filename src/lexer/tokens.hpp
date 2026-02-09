#pragma once
#include <string>

namespace lexer {
    enum struct TokenType {
        END_OF_FILE,
        AND,
        OR,
        NOT,
        VARIABLE,
        BOOLEAN,
        LPAREN,
        RPAREN
    };

    struct Token {
        TokenType token_type;
        std::string value;

        Token(const TokenType token_type, const std::string value);
    };
}