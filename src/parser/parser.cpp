#include "parser.hpp"
#include <memory>
#include "../lexer/tokens.hpp"
#include <iostream>

namespace parser {
    Parser::Parser(const std::vector<lexer::Token> tokens) {
        this->tokens = tokens;
        this->idx = 0;
    }

    result::ParserResult Parser::parse() {
        std::vector<std::shared_ptr<Node>> ast = {};
        while (this->idx < this->tokens.size() && this->tokens[this->idx].token_type != lexer::TokenType::END_OF_FILE) {
            result::ParserResult expr = this->expression();
            if (expr.error.error_type != "NULL") {
                return expr;
            }

            for (const std::shared_ptr<Node> &e : expr.ast) {
                ast.push_back(e);
            }
        }

        return result::ParserResult(ast, result::NullError());
    }

    result::ParserResult Parser::expression() {
        return this->or_();
    }

    result::ParserResult Parser::or_() {
        result::ParserResult lhs = this->and_();
        if (lhs.error.error_type != "NULL") {
            return lhs;
        }

        while (this->idx < this->tokens.size() && this->tokens[this->idx].token_type == lexer::TokenType::OR) {
            this->idx++;
            result::ParserResult rhs = this->and_();
            if (rhs.error.error_type != "NULL") {
                return rhs;
            }

            lhs = result::ParserResult({std::make_shared<LogicalOperation>(lhs.ast[0], "|", rhs.ast[0])}, result::NullError());
        }

        return lhs;
    }

    result::ParserResult Parser::and_() {
        result::ParserResult lhs = this->not_();
        if (lhs.error.error_type != "NULL") {
            return lhs;
        }

        while (this->idx < this->tokens.size() && this->tokens[this->idx].token_type == lexer::TokenType::AND) {
            this->idx++;
            result::ParserResult rhs = this->not_();
            if (rhs.error.error_type != "NULL") {
                return rhs;
            }

            lhs = result::ParserResult({std::make_shared<LogicalOperation>(lhs.ast[0], "&", rhs.ast[0])}, result::NullError());
        }

        return lhs;
    }

    result::ParserResult Parser::not_() {
        if (this->tokens[this->idx].token_type == lexer::TokenType::NOT) {
            std::string op = this->tokens[this->idx++].value;
            result::ParserResult value = this->primary();

            if (value.error.error_type != "NULL") {
                return value;
            }

            return result::ParserResult({std::make_shared<UnaryOperation>(op, value.ast[0])}, result::NullError());
        }

        return this->primary();
    }

    result::ParserResult Parser::primary() {
        if (this->tokens[this->idx].token_type == lexer::TokenType::VARIABLE) {
            std::string variable_name = this->tokens[this->idx++].value;
            return result::ParserResult({std::make_shared<Variable>(variable_name)}, result::NullError());
        }

        if (this->tokens[this->idx].token_type == lexer::TokenType::BOOLEAN) {
            bool value = this->tokens[this->idx++].value == "1";
            return result::ParserResult({std::make_shared<Boolean>(value)}, result::NullError());
        }

        if (this->tokens[this->idx].token_type == lexer::TokenType::LPAREN) {
            this->idx++;
            result::ParserResult expr = this->expression();
            if (expr.error.error_type != "NULL") {
                return expr;
            }

            if (this->idx >= this->tokens.size() || this->tokens[this->idx].token_type != lexer::TokenType::RPAREN) {
                return result::ParserResult({nullptr}, result::SyntaxError("expected ')'"));
            }

            this->idx++;
            return expr;
        }

        return result::ParserResult({nullptr}, result::SyntaxError("invalid syntax"));
    }
}