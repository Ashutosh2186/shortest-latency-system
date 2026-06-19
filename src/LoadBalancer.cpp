#include "LoadBalancer.h"
#include <limits>

void LoadBalancer::registerServer(Server* server) {
    servers.push_back(server);
}

Server* LoadBalancer::assignClient(Client* client,
    const std::unordered_map<int, double>& distances) {

    const double alpha = 0.7; // latency weight
    const double beta  = 0.3; // load weight

    Server* best = nullptr;
    double bestScore = std::numeric_limits<double>::infinity();

    for (Server* s : servers) {
        if (!s->isAvailable()) continue;

        auto it = distances.find(s->getId());
        if (it == distances.end()) continue;

        double latency = it->second;
        double load    = s->getLoadFactor();
        double score   = alpha * latency + beta * load;

        if (score < bestScore) {
            bestScore = score;
            best = s;
        }
    }

    if (best) {
        best->addClient(client);
        client->setAssignedServer(best);
        assignments[client->getId()] = best->getId();
    }
    return best;
}

void LoadBalancer::unassignClient(Client* client) {
    Server* s = client->getAssignedServer();
    if (s) {
        s->removeClient(client);
        client->setAssignedServer(nullptr);
        assignments.erase(client->getId());
    }
}