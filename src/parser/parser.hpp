#pragma once
#include "ast.hpp"
#include <vector>
#include "../lexer/tokens.hpp"
#include "../result/result.hpp"

namespace parser {
    struct Parser {
    public:
        Parser(const std::vector<lexer::Token> tokens);
        result::ParserResult parse();
    private:
        std::vector<lexer::Token> tokens;
        size_t idx;

        result::ParserResult expression();
        result::ParserResult or_();
        result::ParserResult and_();
        result::ParserResult not_();
        result::ParserResult primary();
    };
};