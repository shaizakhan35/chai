#pragma once
#include <memory>
#include <sstream>
#include <string>

// Only two kinds of nodes for now. Variables, if, while etc. come later.
enum class NodeType { Number, BinaryOp };

// One box in the tree.
// Numbers just use `value`. Operations use `op`, `left` and `right`.
struct Node {
    NodeType type;
    double value = 0;            // e.g. 42
    std::string op;              // "+", "-", "*" or "/"
    std::unique_ptr<Node> left;  // what's on the left of the op
    std::unique_ptr<Node> right; // what's on the right
};

// Shortcut so I don't have to fill in a Node by hand every time
inline std::unique_ptr<Node> makeNumber(double value) {
    auto node = std::make_unique<Node>();
    node->type = NodeType::Number;
    node->value = value;
    return node;
}

// Same idea for operations. std::move hands the children over to the new node,
// since a unique_ptr can only have one owner.
inline std::unique_ptr<Node> makeBinary(const std::string& op,
                                        std::unique_ptr<Node> left,
                                        std::unique_ptr<Node> right) {
    auto node = std::make_unique<Node>();
    node->type = NodeType::BinaryOp;
    node->op = op;
    node->left = std::move(left);
    node->right = std::move(right);
    return node;
}

// Prints the tree with brackets around every op, so I can check the order is right.
// Calls itself on both sides (recursion), because each side is its own smaller tree.
inline std::string toString(const Node& node) {
    if (node.type == NodeType::Number) {
        std::ostringstream out;
        out << node.value;   // ostringstream prints 2 instead of 2.000000
        return out.str();
    }
    return "(" + toString(*node.left) + " " + node.op + " " + toString(*node.right) + ")";
}