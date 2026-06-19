#include "Client.h"

Client::Client(int id, const std::string& label)
    : Node(id, NodeType::CLIENT, label) {}

void Client::setAssignedServer(Server* server) {
    assignedServer = server;
}

Server* Client::getAssignedServer() const {
    return assignedServer;
}