#pragma once
#include "Graph.h"
#include "LoadBalancer.h"
#include "Client.h"
#include "Server.h"
#include <unordered_map>

class NetworkManager {
public:
    void addServer(Server* server);
    void addNode(Node* node);
    void addEdge(int from, int to, double weight);
    void onClientJoin(Client* client);
    void onClientLeave(Client* client);
    void printAssignments() const;

private:
    Graph graph;
    LoadBalancer loadBalancer;
    std::unordered_map<int, Client*> clients;
    std::unordered_map<int, Server*> servers;
};