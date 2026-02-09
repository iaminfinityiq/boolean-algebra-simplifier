#include <iostream>
#include "lexer/lexer.hpp"
#include "result/result.hpp"
#include "lexer/tokens.hpp"
#include "parser/ast.hpp"
#include "parser/parser.hpp"
#include <memory>
#include <fstream>
#include <sstream>

void debug(const std::shared_ptr<parser::Node> node) {
    if (node->node_type == parser::NodeType::LOGICAL_OPERATION) {
        std::shared_ptr<parser::LogicalOperation> nn = std::static_pointer_cast<parser::LogicalOperation>(node);
        std::cout << "(";
        debug(nn->lhs);
        std::cout << ") " << nn->op << " (";
        debug(nn->rhs);
        std::cout << ")";
        return;
    }

    if (node->node_type == parser::NodeType::UNARY_OPERATION) {
        std::shared_ptr<parser::UnaryOperation> nn = std::static_pointer_cast<parser::UnaryOperation>(node);
        std::cout << nn->op << "(";
        debug(nn->value);
        std::cout << ")";
        return;
    }

    if (node->node_type == parser::NodeType::VARIABLE) {
        std::cout << std::static_pointer_cast<parser::Variable>(node)->variable_name;
        return;
    }

    if (node->node_type == parser::NodeType::BOOLEAN) {
        std::cout << std::static_pointer_cast<parser::Boolean>(node)->value;
        return;
    }

    std::cout << "unexpected node";
}

int main(int argc, char* argv[]) {
    std::string fn = "";
    for (int i = 1; i < argc; i++) {
        fn += argv[i];
    }

    std::ifstream src(fn);
    if (!src) {
        std::cout << "File " << fn << " cannot be found!\n";
        return 0;
    }

    std::stringstream code;
    std::string line;
    while (src.is_open() && std::getline(src, line)) {
        code << line << "\n";
    }

    std::string real = code.str();
    if (real.size() > 0) {
        real.erase(std::prev(real.end())); // Remove the ending newline
    }

    std::string expression = real;

    std::cout << "EXPRESSION:\n" << expression << "\n\n";
    lexer::Lexer l = lexer::Lexer(expression);
    result::LexerResult tokens = l.tokenize();

    if (tokens.error.error_type == "NULL") {
        std::cout << "TOKENS:\n";
        for (const lexer::Token &token : tokens.tokens) {
            std::cout << static_cast<size_t>(token.token_type) << " " << token.value << "\n";
        }

        std::cout << "\n";
    } else {
        std::cout << tokens.error.error_type << ": " << tokens.error.details << "\n";
        return 1;
    }

    parser::Parser p = parser::Parser(tokens.tokens);
    result::ParserResult ast = p.parse();

    if (ast.error.error_type == "NULL") {
        std::cout << "AST:\n";
        for (size_t i = 0; i < ast.ast.size(); i++) {
            std::cout << i+1 << " || ";
            debug(ast.ast[i]);
            std::cout << "\n";
        }
    } else {
        std::cout << ast.error.error_type << ": " << ast.error.details << "\n";
        return 1;
    }

    return 0;
}