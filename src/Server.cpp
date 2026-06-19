#include "Server.h"

Server::Server(int id, int capacity, const std::string& label)
    : Node(id, NodeType::SERVER, label), capacity(capacity) {}

bool Server::isAvailable() const {
    return currentLoad < capacity;
}

double Server::getLoadFactor() const {
    return static_cast<double>(currentLoad) / capacity;
}

void Server::addClient(Client* client) {
    clients.insert(client);
    currentLoad++;
}

void Server::removeClient(Client* client) {
    if (clients.erase(client)) currentLoad--;
}

int Server::getCurrentLoad() const { return currentLoad; }
int Server::getCapacity() const { return capacity; }