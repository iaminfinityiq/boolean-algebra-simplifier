#pragma once
#include <memory>
#include <string>

namespace parser {
    enum struct NodeType {
        LOGICAL_OPERATION,
        UNARY_OPERATION,
        VARIABLE,
        BOOLEAN
    };

    struct Node {
        NodeType node_type;
    };

    struct LogicalOperation : public Node {
        std::shared_ptr<Node> lhs;
        std::string op;
        std::shared_ptr<Node> rhs;

        LogicalOperation(const std::shared_ptr<Node> lhs, const std::string op, const std::shared_ptr<Node> rhs);
    };

    struct UnaryOperation : public Node {
        std::string op;
        std::shared_ptr<Node> value;

        UnaryOperation(const std::string op, const std::shared_ptr<Node> value);
    };

    struct Variable : public Node {
        std::string variable_name;

        Variable(const std::string variable_name);
    };

    struct Boolean : public Node {
        bool value;

        Boolean(const bool value);
    };
}