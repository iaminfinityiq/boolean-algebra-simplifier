#include "result.hpp"

namespace result {
    NullError::NullError() {
        this->error_type = "NULL";
        this->details = "";
    }

    SyntaxError::SyntaxError(const std::string details) {
        this->error_type = "Syntax Error";
        this->details = details;
    }

    LexerResult::LexerResult(const std::vector<lexer::Token> tokens, const Error error) {
        this->tokens = tokens;
        this->error = error;
    }

    ParserResult::ParserResult(const std::vector<std::shared_ptr<parser::Node>> ast, const Error error) {
        this->ast = ast;
        this->error = error;
    }
}