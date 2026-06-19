#pragma once
#include <string>

enum class NodeType { CLIENT, SERVER, ROUTER };

class Node {
public:
    Node(int id, NodeType type, const std::string& label = "");
    int getId() const;
    NodeType getType() const;
    std::string getLabel() const;

private:
    int id;
    NodeType type;
    std::string label;
};