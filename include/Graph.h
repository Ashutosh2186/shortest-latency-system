#pragma once
#include "Edge.h"
#include "Node.h"
#include <unordered_map>
#include <vector>

class Graph {
public:
    void addNode(Node* node);
    void addEdge(int from, int to, double weight);
    // returns shortest distances from source to all reachable nodes
    std::unordered_map<int, double> dijkstra(int source) const;
    Node* getNode(int id) const;

private:
    std::unordered_map<int, std::vector<Edge>> adjList;
    std::unordered_map<int, Node*> nodes;
};