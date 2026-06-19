#include "NetworkManager.h"
#include <iostream>

void NetworkManager::addServer(Server* server) {
    servers[server->getId()] = server;
    loadBalancer.registerServer(server);
    graph.addNode(server);
}

void NetworkManager::addNode(Node* node) {
    graph.addNode(node);
}

void NetworkManager::addEdge(int from, int to, double weight) {
    graph.addEdge(from, to, weight);
}

void NetworkManager::onClientJoin(Client* client) {
    clients[client->getId()] = client;
    graph.addNode(client);

    // run Dijkstra from this client to find distances to all servers
    auto distances = graph.dijkstra(client->getId());
    Server* assigned = loadBalancer.assignClient(client, distances);

    if (assigned)
        std::cout << "Client " << client->getId()
                  << " -> Server " << assigned->getId()
                  << " (latency: " << distances.at(assigned->getId()) << "ms)\n";
    else
        std::cout << "Client " << client->getId() << " could not be assigned.\n";
}

void NetworkManager::onClientLeave(Client* client) {
    loadBalancer.unassignClient(client);
    clients.erase(client->getId());
}

void NetworkManager::printAssignments() const {
    std::cout << "\n=== Current Assignments ===\n";
    for (auto& [id, client] : clients) {
        Server* s = client->getAssignedServer();
        std::cout << "  Client " << id << " -> ";
        if (s) std::cout << "Server " << s->getId()
                         << " (load: " << s->getCurrentLoad()
                         << "/" << s->getCapacity() << ")\n";
        else std::cout << "unassigned\n";
    }
}