#pragma once
#include "Client.h"
#include "Server.h"
#include <vector>
#include <unordered_map>

class LoadBalancer {
public:
    void registerServer(Server* server);
    Server* assignClient(Client* client,
                         const std::unordered_map<int, double>& distances);
    void unassignClient(Client* client);

private:
    std::vector<Server*> servers;
    std::unordered_map<int, int> assignments; // clientId -> serverId
};