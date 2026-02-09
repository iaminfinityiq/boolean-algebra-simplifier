#pragma once
#include <vector>
#include "../lexer/tokens.hpp"
#include <memory>
#include "../parser/ast.hpp"

namespace result {
    struct Error {
        std::string error_type;
        std::string details;
    };

    struct NullError : public Error {
        NullError();
    };

    struct SyntaxError : public Error {
        SyntaxError(const std::string details);
    };

    struct LexerResult {
        std::vector<lexer::Token> tokens;
        Error error;

        LexerResult(const std::vector<lexer::Token> tokens, const Error error);
    };

    struct ParserResult {
        std::vector<std::shared_ptr<parser::Node>> ast;
        Error error;

        ParserResult(const std::vector<std::shared_ptr<parser::Node>> ast, const Error error);
    };
};