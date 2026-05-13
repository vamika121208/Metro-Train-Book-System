#pragma once

#include "types.h"
#include <vector>
#include <string>
#include <unordered_map>

// ─── MetroGraph ─────
// Adjacency-list graph representing the metro network.
// Internally uses:
//   - vector<vector<Edge>>        : adjacency list
//   - unordered_map<string, int>  : O(1) station name lookup
//   - priority_queue (min-heap)   : Dijkstra shortest path
//   - stack<int>                  : path reconstruction
//   - queue<int>                  : BFS connectivity check


class MetroGraph {
public:
    int                             numStations;
    std::vector<Station>            stations;
    std::vector<std::vector<Edge>>  adj;
    std::unordered_map<std::string, int> nameToIdx;

    MetroGraph();

    // Add a station; returns its index
    int  addStation(const std::string& name, Line line, bool interchange = false);

    // Add an undirected weighted edge between two stations
    void addEdge(int u, int v, int stops, Line line);

    // Dijkstra from src — returns {dist[], prev[]}
    std::pair<std::vector<int>, std::vector<int>> dijkstra(int src);

    // Reconstruct ordered path from prev[] using a Stack
    std::vector<int> getPath(const std::vector<int>& prev, int dst);

    // BFS connectivity check — returns true if all stations are reachable
    bool isConnected();

    // Fare formula: base + stops * multiplier
    int fare(int stops);
};

// Build and return the full metro network
MetroGraph buildNetwork();
