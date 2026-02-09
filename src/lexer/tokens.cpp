#include "tokens.hpp"

namespace lexer {
    Token::Token(const TokenType token_type, const std::string value) {
        this->token_type = token_type;
        this->value = value;
    }
}