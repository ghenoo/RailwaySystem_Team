//abdo men3em

#ifndef RAILWAY_GRAPH_H
#define RAILWAY_GRAPH_H

#include <string>
using namespace std;

// Adjacency list edge representing a bidirectional railway track segment.
struct EdgeNode {
    int destIndex;
    int distanceKm;
    EdgeNode* next;
};

// Vertex representing a railway station and its adjacency list of connections.
struct StationVertex {
    string name;
    EdgeNode* head;
};

// Weighted Undirected Graph implemented with manual dynamic arrays and linked adjacency lists.
// Supports BFS (fewest stops) and Dijkstra's algorithm (shortest distance in km).
class RailwayGraph {
private:
    StationVertex* stations;
    int stationCount;
    int capacity;

    void ensureCapacity();
    int findEdgeDistance(int u, int v) const;
    void addDirectedEdge(int u, int v, int distanceKm);

public:
    RailwayGraph();
    ~RailwayGraph();

    int getStationCount() const;
    int findStationIndex(const string& name) const;

    // Adds a station if it does not already exist; returns its vertex index.
    int addStation(const string& name);

    // Adds (or updates) an undirected weighted connection between two stations.
    // Automatically registers any unknown station names. Returns false if distance <= 0 or self-loop.
    bool addConnection(const string& from, const string& to, int distanceKm);

    // Displays every station and its adjacent connections.
    void displayNetwork() const;

    // Finds and prints the route with the fewest stops using Breadth-First Search (BFS).
    bool findRouteBFS(const string& from, const string& to) const;

    // Finds and prints the shortest route by distance (km) using Dijkstra's algorithm.
    bool findRouteDijkstra(const string& from, const string& to) const;
};

#endif // RAILWAY_GRAPH_H