//abdo men3em

#include "RailwayGraph.h"

#include <iostream>
#include <limits>
using namespace std;

RailwayGraph::RailwayGraph() : stations(nullptr), stationCount(0), capacity(8) {
    stations = new StationVertex[capacity];
    for (int i = 0; i < capacity; ++i) {
        stations[i].head = nullptr;
    }
}

RailwayGraph::~RailwayGraph() {
    for (int i = 0; i < stationCount; ++i) {
        EdgeNode* curr = stations[i].head;
        while (curr != nullptr) {
            EdgeNode* nextNode = curr->next;
            delete curr;
            curr = nextNode;
        }
        stations[i].head = nullptr;
    }
    delete[] stations;
    stations = nullptr;
    stationCount = 0;
    capacity = 0;
}

void RailwayGraph::ensureCapacity() {
    if (stationCount < capacity) {
        return;
    }
    int newCap = (capacity == 0) ? 8 : capacity * 2;
    StationVertex* nextArr = new StationVertex[newCap];
    for (int i = 0; i < stationCount; ++i) {
        nextArr[i].name = stations[i].name;
        nextArr[i].head = stations[i].head;
    }
    for (int i = stationCount; i < newCap; ++i) {
        nextArr[i].head = nullptr;
    }
    delete[] stations;
    stations = nextArr;
    capacity = newCap;
}

int RailwayGraph::getStationCount() const {
    return stationCount;
}

int RailwayGraph::findStationIndex(const string& name) const {
    for (int i = 0; i < stationCount; ++i) {
        if (stations[i].name == name) {
            return i;
        }
    }
    return -1;
}

int RailwayGraph::addStation(const string& name) {
    int existing = findStationIndex(name);
    if (existing != -1) {
        return existing;
    }
    ensureCapacity();
    int idx = stationCount++;
    stations[idx].name = name;
    stations[idx].head = nullptr;
    return idx;
}

int RailwayGraph::findEdgeDistance(int u, int v) const {
    EdgeNode* curr = stations[u].head;
    while (curr != nullptr) {
        if (curr->destIndex == v) {
            return curr->distanceKm;
        }
        curr = curr->next;
    }
    return -1;
}

void RailwayGraph::addDirectedEdge(int u, int v, int distanceKm) {
    EdgeNode* curr = stations[u].head;
    while (curr != nullptr) {
        if (curr->destIndex == v) {
            curr->distanceKm = distanceKm;
            return;
        }
        curr = curr->next;
    }
    EdgeNode* edge = new EdgeNode{v, distanceKm, stations[u].head};
    stations[u].head = edge;
}

bool RailwayGraph::addConnection(const string& from, const string& to, int distanceKm) {
    if (from.empty() || to.empty() || from == to || distanceKm <= 0) {
        return false;
    }
    int u = addStation(from);
    int v = addStation(to);
    addDirectedEdge(u, v, distanceKm);
    addDirectedEdge(v, u, distanceKm);
    return true;
}

void RailwayGraph::displayNetwork() const {
    if (stationCount == 0) {
        cout << "Railway network graph has no stations.\n";
        return;
    }

    cout << "\n--- Railway Network Adjacency List (" << stationCount << " stations) ---\n";
    for (int i = 0; i < stationCount; ++i) {
        cout << "  " << stations[i].name << " -> ";
        EdgeNode* curr = stations[i].head;
        if (curr == nullptr) {
            cout << "(isolated)";
        }
        while (curr != nullptr) {
            cout << stations[curr->destIndex].name << " (" << curr->distanceKm << " km)";
            if (curr->next != nullptr) {
                cout << ", ";
            }
            curr = curr->next;
        }
        cout << '\n';
    }
}

bool RailwayGraph::findRouteBFS(const string& from, const string& to) const {
    int src = findStationIndex(from);
    int dst = findStationIndex(to);
    if (src == -1 || dst == -1) {
        cout << "Unknown station name(s). Please check station spelling.\n";
        return false;
    }

    if (src == dst) {
        cout << "\n[BFS Fewest Stops] Origin and destination are the same: " << from << " (0 stops, 0 km)\n";
        return true;
    }

    bool* visited = new bool[stationCount];
    int* parent = new int[stationCount];
    int* queue = new int[stationCount];

    for (int i = 0; i < stationCount; ++i) {
        visited[i] = false;
        parent[i] = -1;
    }

    int qFront = 0;
    int qBack = 0;
    visited[src] = true;
    queue[qBack++] = src;

    bool found = false;
    while (qFront < qBack) {
        int u = queue[qFront++];
        if (u == dst) {
            found = true;
            break;
        }
        EdgeNode* curr = stations[u].head;
        while (curr != nullptr) {
            int v = curr->destIndex;
            if (!visited[v]) {
                visited[v] = true;
                parent[v] = u;
                queue[qBack++] = v;
            }
            curr = curr->next;
        }
    }

    if (!found) {
        cout << "\n[BFS] No railway path exists between " << from << " and " << to << ".\n";
        delete[] visited;
        delete[] parent;
        delete[] queue;
        return false;
    }

    int* path = new int[stationCount];
    int pathLen = 0;
    for (int cur = dst; cur != -1; cur = parent[cur]) {
        path[pathLen++] = cur;
    }

    int totalKm = 0;
    cout << "\n[BFS - Fewest Stops Route] " << from << " -> " << to << "\n  Path: ";
    for (int i = pathLen - 1; i >= 0; --i) {
        cout << stations[path[i]].name;
        if (i > 0) {
            int seg = findEdgeDistance(path[i], path[i - 1]);
            totalKm += seg;
            cout << " --(" << seg << " km)--> ";
        }
    }
    cout << "\n  Total Hops/Segments: " << (pathLen - 1)
              << " | Total Distance: " << totalKm << " km\n";

    delete[] path;
    delete[] visited;
    delete[] parent;
    delete[] queue;
    return true;
}

bool RailwayGraph::findRouteDijkstra(const string& from, const string& to) const {
    int src = findStationIndex(from);
    int dst = findStationIndex(to);
    if (src == -1 || dst == -1) {
        cout << "Unknown station name(s). Please check station spelling.\n";
        return false;
    }

    if (src == dst) {
        cout << "\n[Dijkstra Shortest Distance] Origin and destination are the same: " << from << " (0 km)\n";
        return true;
    }

    const int INF = numeric_limits<int>::max();
    int* dist = new int[stationCount];
    bool* visited = new bool[stationCount];
    int* parent = new int[stationCount];

    for (int i = 0; i < stationCount; ++i) {
        dist[i] = INF;
        visited[i] = false;
        parent[i] = -1;
    }
    dist[src] = 0;

    for (int iter = 0; iter < stationCount; ++iter) {
        int u = -1;
        int best = INF;
        for (int i = 0; i < stationCount; ++i) {
            if (!visited[i] && dist[i] < best) {
                best = dist[i];
                u = i;
            }
        }
        if (u == -1 || u == dst) {
            break;
        }
        visited[u] = true;

        EdgeNode* curr = stations[u].head;
        while (curr != nullptr) {
            int v = curr->destIndex;
            if (!visited[v] && dist[u] != INF) {
                int candidate = dist[u] + curr->distanceKm;
                if (candidate < dist[v]) {
                    dist[v] = candidate;
                    parent[v] = u;
                }
            }
            curr = curr->next;
        }
    }

    if (dist[dst] == INF) {
        cout << "\n[Dijkstra] No railway path exists between " << from << " and " << to << ".\n";
        delete[] dist;
        delete[] visited;
        delete[] parent;
        return false;
    }

    int* path = new int[stationCount];
    int pathLen = 0;
    for (int cur = dst; cur != -1; cur = parent[cur]) {
        path[pathLen++] = cur;
    }

    cout << "\n[Dijkstra - Shortest Distance Route] " << from << " -> " << to << "\n  Path: ";
    for (int i = pathLen - 1; i >= 0; --i) {
        cout << stations[path[i]].name;
        if (i > 0) {
            int seg = findEdgeDistance(path[i], path[i - 1]);
            cout << " --(" << seg << " km)--> ";
        }
    }
    cout << "\n  Total Distance: " << dist[dst]
              << " km | Total Hops/Segments: " << (pathLen - 1) << '\n';

    delete[] path;
    delete[] dist;
    delete[] visited;
    delete[] parent;
    return true;
}