#include "Graph.h"
#include <queue>
#include <limits>

void Graph::addNode(Node* node) {
    nodes[node->getId()] = node;
    adjList[node->getId()]; // initialize empty list
}

void Graph::addEdge(int from, int to, double weight) {
    adjList[from].emplace_back(from, to, weight);
    adjList[to].emplace_back(to, from, weight); // undirected
}

std::unordered_map<int, double> Graph::dijkstra(int source) const {
    const double INF = std::numeric_limits<double>::infinity();
    std::unordered_map<int, double> dist;

    for (auto& [id, _] : nodes) dist[id] = INF;
    dist[source] = 0.0;

    // min-heap: {distance, nodeId}
    using P = std::pair<double, int>;
    std::priority_queue<P, std::vector<P>, std::greater<P>> pq;
    pq.push({0.0, source});

    while (!pq.empty()) {
        auto [d, u] = pq.top(); pq.pop();
        if (d > dist[u]) continue; // stale entry

        for (auto& edge : adjList.at(u)) {
            double newDist = dist[u] + edge.weight;
            if (newDist < dist[edge.to]) {
                dist[edge.to] = newDist;
                pq.push({newDist, edge.to});
            }
        }
    }
    return dist;
}

Node* Graph::getNode(int id) const {
    auto it = nodes.find(id);
    return (it != nodes.end()) ? it->second : nullptr;
}