#include "Node.h"

Node::Node(int id, NodeType type, const std::string& label)
    : id(id), type(type), label(label) {}

int Node::getId() const { return id; }
NodeType Node::getType() const { return type; }
std::string Node::getLabel() const { return label; }