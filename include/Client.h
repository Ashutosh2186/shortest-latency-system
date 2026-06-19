#pragma once
#include "Node.h"

class Server; // forward declaration

class Client : public Node {
public:
    Client(int id, const std::string& label = "");
    void setAssignedServer(Server* server);
    Server* getAssignedServer() const;

private:
    Server* assignedServer = nullptr;
};