#pragma once
#include "Node.h"
#include <unordered_set>

class Client; // forward declaration

class Server : public Node {
public:
    Server(int id, int capacity, const std::string& label = "");
    bool isAvailable() const;
    double getLoadFactor() const;
    void addClient(Client* client);
    void removeClient(Client* client);
    int getCurrentLoad() const;
    int getCapacity() const;

private:
    int capacity;
    int currentLoad = 0;
    std::unordered_set<Client*> clients;
};