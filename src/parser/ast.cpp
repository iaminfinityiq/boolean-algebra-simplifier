#include "ast.hpp"

namespace parser {
    LogicalOperation::LogicalOperation(const std::shared_ptr<Node> lhs, const std::string op, const std::shared_ptr<Node> rhs) {
        this->node_type = NodeType::LOGICAL_OPERATION;
        this->lhs = lhs;
        this->op = op;
        this->rhs = rhs;
    }

    UnaryOperation::UnaryOperation(const std::string op, const std::shared_ptr<Node> value) {
        this->node_type = NodeType::UNARY_OPERATION;
        this->op = op;
        this->value = value;
    }

    Variable::Variable(const std::string variable_name) {
        this->node_type = NodeType::VARIABLE;
        this->variable_name = variable_name;
    }

    Boolean::Boolean(const bool value) {
        this->node_type = NodeType::BOOLEAN;
        this->value = value;
    }
}