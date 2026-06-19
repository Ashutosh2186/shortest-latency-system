#include "NetworkManager.h"
#include "Client.h"
#include "Server.h"
#include "Node.h"
#include<iostream>

int main() {
    NetworkManager nm;

    // Servers: id, capacity
    Server s1(1, 2, "S1"), s2(2, 2, "S2"), s3(3, 2, "S3");
    nm.addServer(&s1);
    nm.addServer(&s2);
    nm.addServer(&s3);

    // Router nodes (intermediate)
    Node r1(10, NodeType::ROUTER, "R1");
    Node r2(11, NodeType::ROUTER, "R2");
    nm.addNode(&r1);
    nm.addNode(&r2);

    // Edges (from, to, latency ms)
    nm.addEdge(10, 1, 10.0); // R1 -> S1
    nm.addEdge(10, 2, 30.0); // R1 -> S2
    nm.addEdge(11, 2, 10.0); // R2 -> S2
    nm.addEdge(11, 3, 15.0); // R2 -> S3
    nm.addEdge(10, 11, 5.0); // R1 -> R2

    // Clients join
    Client c1(101, "C1"), c2(102, "C2"), c3(103, "C3"),
           c4(104, "C4"), c5(105, "C5");

    nm.addEdge(101, 10, 5.0);  // C1 near R1
    nm.addEdge(102, 10, 8.0);  // C2 near R1
    nm.addEdge(103, 11, 6.0);  // C3 near R2
    nm.addEdge(104, 11, 4.0);  // C4 near R2
    nm.addEdge(105, 10, 12.0); // C5 near R1

    std::cout << "=== Clients Joining ===\n";
    nm.onClientJoin(&c1);
    nm.onClientJoin(&c2);
    nm.onClientJoin(&c3);
    nm.onClientJoin(&c4);
    nm.onClientJoin(&c5);

    nm.printAssignments();
    return 0;
}