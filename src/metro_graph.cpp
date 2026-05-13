#include "../include/metro_graph.h"
#include "../include/constants.h"

#include <queue>
#include <stack>
#include <vector>
#include <string>

using namespace std;

// ─── Line metadata (definitions) ────
const string LINE_NAMES[]  = { "Red Line", "Blue Line", "Green Line" };
const string LINE_COLORS[] = { RED, BLU, GRN };

// ─── MetroGraph ─────
MetroGraph::MetroGraph() : numStations(0) {}

int MetroGraph::addStation(const string& name, Line line, bool interchange) {
    int idx = numStations++;
    stations.push_back({name, line, interchange});
    adj.push_back({});
    nameToIdx[name] = idx;
    return idx;
}

void MetroGraph::addEdge(int u, int v, int stops, Line line) {
    adj[u].push_back({v, stops, line});
    adj[v].push_back({u, stops, line});
}

// ── Dijkstra (min-heap / priority_queue) ─────
pair<vector<int>, vector<int>> MetroGraph::dijkstra(int src) {
    vector<int> dist(numStations, INF);
    vector<int> prev(numStations, -1);

    // Min-heap stores (distance, node)
    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<>> pq;
    dist[src] = 0;
    pq.push({0, src});

    while (!pq.empty()) {
        auto [d, u] = pq.top(); pq.pop();
        if (d > dist[u]) continue;       // stale entry — skip
        for (auto& e : adj[u]) {
            int nd = dist[u] + e.stops;
            if (nd < dist[e.to]) {
                dist[e.to] = nd;
                prev[e.to] = u;
                pq.push({nd, e.to});
            }
        }
    }
    return {dist, prev};
}

// ── Stack-based path reconstruction ───────
vector<int> MetroGraph::getPath(const vector<int>& prev, int dst) {
    stack<int> s;
    for (int cur = dst; cur != -1; cur = prev[cur])
        s.push(cur);                     // push dst → src (reverse order)

    vector<int> path;
    while (!s.empty()) {
        path.push_back(s.top());
        s.pop();                         // pop gives src → dst order
    }
    return path;
}

// ── BFS connectivity check ────
bool MetroGraph::isConnected() {
    if (numStations == 0) return true;

    vector<bool> visited(numStations, false);
    queue<int> q;
    q.push(0);
    visited[0] = true;
    int cnt = 1;

    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (auto& e : adj[u]) {
            if (!visited[e.to]) {
                visited[e.to] = true;
                q.push(e.to);
                cnt++;
            }
        }
    }
    return cnt == numStations;
}

int MetroGraph::fare(int stops) {
    return FARE_BASE + stops * FARE_PER_STOP;
}

// ─── Network builder ───
//
//  RED LINE:   Airport ─ Central Park ─ City Hall ─ Old Market ─ Stadium
//  BLUE LINE:  University ─ City Hall ─ Tech Hub ─ Mall ─ Riverside
//  GREEN LINE: Central Park ─ Tech Hub ─ Museum ─ Harbor ─ Riverside
//
MetroGraph buildNetwork() {
    MetroGraph g;

    // ── Red Line ────
    int airport     = g.addStation("Airport",      RED_LINE);
    int centralPark = g.addStation("Central Park", RED_LINE, true);
    int cityHall    = g.addStation("City Hall",    RED_LINE, true);
    int oldMarket   = g.addStation("Old Market",   RED_LINE);
    int stadium     = g.addStation("Stadium",      RED_LINE);

    // ── Blue Line ──
    int university  = g.addStation("University",   BLUE_LINE);
    int techHub     = g.addStation("Tech Hub",     BLUE_LINE, true);
    int mall        = g.addStation("Mall",         BLUE_LINE);
    int riverside   = g.addStation("Riverside",    BLUE_LINE, true);

    // ── Green Line ──
    int museum      = g.addStation("Museum",       GREEN_LINE);
    int harbor      = g.addStation("Harbor",       GREEN_LINE);

    // ── Red Line edges ───
    g.addEdge(airport,     centralPark, 1, RED_LINE);
    g.addEdge(centralPark, cityHall,    1, RED_LINE);
    g.addEdge(cityHall,    oldMarket,   1, RED_LINE);
    g.addEdge(oldMarket,   stadium,     1, RED_LINE);

    // ── Blue Line edges ──
    g.addEdge(university,  cityHall,    1, BLUE_LINE);
    g.addEdge(cityHall,    techHub,     1, BLUE_LINE);
    g.addEdge(techHub,     mall,        1, BLUE_LINE);
    g.addEdge(mall,        riverside,   1, BLUE_LINE);

    // ── Green Line edges ───
    g.addEdge(centralPark, techHub,     1, GREEN_LINE);
    g.addEdge(techHub,     museum,      1, GREEN_LINE);
    g.addEdge(museum,      harbor,      1, GREEN_LINE);
    g.addEdge(harbor,      riverside,   1, GREEN_LINE);

    return g;
}
