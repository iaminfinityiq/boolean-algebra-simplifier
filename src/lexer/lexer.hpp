#pragma once
#include "../result/result.hpp"

namespace lexer {
    struct Lexer {
    public:
        Lexer(const std::string expression);
        std::string expression;
        result::LexerResult tokenize();
    private:
        size_t idx;
    };
}