#include "lexer.hpp"

namespace lexer {
    Lexer::Lexer(const std::string expression) {
        this->expression = expression;
        this->idx = 0;
    }

    result::LexerResult Lexer::tokenize() {
        std::vector<lexer::Token> tokens = {};
        while (this->idx < this->expression.size()) {
            if (this->expression[this->idx] == ' ' || this->expression[this->idx] == '\t' || this->expression[this->idx] == '\n') {
                this->idx++;
                continue;
            }

            if (this->expression[this->idx] == '0' || this->expression[this->idx] == '1') {
                tokens.push_back(Token(TokenType::BOOLEAN, std::string(1, this->expression[this->idx++])));
                continue;
            }

            if (('A' <= this->expression[this->idx] && this->expression[this->idx] <= 'Z') || ('a' <= this->expression[this->idx] && this->expression[this->idx] <= 'z')) {
                std::string variable_name = "";
                while (this->idx < this->expression.size() && (('A' <= this->expression[this->idx] && this->expression[this->idx] <= 'Z') || ('a' <= this->expression[this->idx] && this->expression[this->idx] <= 'z'))) {
                    variable_name += this->expression[this->idx++];
                }

                tokens.push_back(Token(TokenType::VARIABLE, variable_name));
                continue;
            }

            if (this->expression[this->idx] == '&') {
                tokens.push_back(Token(TokenType::AND, "&"));
                this->idx++;
                continue;
            }

            if (this->expression[this->idx] == '|') {
                tokens.push_back(Token(TokenType::OR, "|"));
                this->idx++;
                continue;
            }

            if (this->expression[this->idx] == '!') {
                tokens.push_back(Token(TokenType::NOT, "!"));
                this->idx++;
                continue;
            }

            if (this->expression[this->idx] == '(') {
                tokens.push_back(Token(TokenType::LPAREN, "("));
                this->idx++;
                continue;
            }

            if (this->expression[this->idx] == ')') {
                tokens.push_back(Token(TokenType::RPAREN, ")"));
                this->idx++;
                continue;
            }

            return result::LexerResult({}, result::SyntaxError("invalid character: '" + std::string(1, this->expression[this->idx]) + "'"));
        }

        tokens.push_back(Token(TokenType::END_OF_FILE, "EOF"));
        return result::LexerResult(tokens, result::NullError());
    }
}