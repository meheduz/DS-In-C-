#include <iostream>
#include <vector>
#include <queue>
#include <limits>
#include <algorithm>

using namespace std;

const int INF = numeric_limits<int>::max();

// Edge structure for weighted graph
struct Edge {
    int destination;
    int weight;
    
    Edge(int dest, int w) : destination(dest), weight(w) {}
};

// Graph class using adjacency list
class Graph {
private:
    int numVertices;
    vector<vector<Edge>> adjList;
    
public:
    Graph(int vertices) : numVertices(vertices) {
        adjList.resize(vertices);
    }
    
    void addEdge(int src, int dest, int weight) {
        adjList[src].emplace_back(dest, weight);
        // For undirected graph, add reverse edge
        adjList[dest].emplace_back(src, weight);
    }
    
    // Dijkstra's Algorithm Implementation
    void dijkstra(int src) {
        // d[v] and p[v] from pseudocode
        vector<int> dist(numVertices, INF);
        vector<int> parent(numVertices, -1);
        
        // Priority queue (min-heap): {distance, vertex}
        // Q in pseudocode - using STL priority_queue
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
        
        // Initialize source
        dist[src] = 0;        // d[s] = 0
        parent[src] = -1;     // p[s] = -1
        pq.push({0, src});    // Add to queue
        
        cout << "Dijkstra's algorithm starting from vertex " << src << ":\n";
        
        // Main algorithm loop - while Q not empty
        while (!pq.empty()) {
            // u = ExtractMin(Q)
            int u = pq.top().second;
            int currentDist = pq.top().first;
            pq.pop();
            
            // Skip if we've already found a better path
            if (currentDist > dist[u]) continue;
            
            cout << "Processing vertex " << u << " (distance: " << dist[u] << ")\n";
            
            // For each v in u->adj
            for (const Edge& edge : adjList[u]) {
                int v = edge.destination;
                int weight = edge.weight;
                
                // If d[v] > d[u] + w(u,v)
                if (dist[u] != INF && dist[u] + weight < dist[v]) {
                    // d[v] = d[u] + w(u,v)
                    dist[v] = dist[u] + weight;
                    
                    // p[v] = u
                    parent[v] = u;
                    
                    // Add to queue (equivalent to decrease key)
                    pq.push({dist[v], v});
                }
            }
        }
        
        // Print results
        printResults(src, dist, parent);
    }
    
private:
    void printResults(int src, const vector<int>& dist, const vector<int>& parent) {
        cout << "\nShortest distances from source " << src << ":\n";
        cout << "Vertex\tDistance\tPath\n";
        cout << "------\t--------\t----\n";
        
        for (int i = 0; i < numVertices; i++) {
            cout << i << "\t";
            if (dist[i] == INF) {
                cout << "INF\t\tNo path\n";
            } else {
                cout << dist[i] << "\t\t";
                printPath(parent, i);
                cout << "\n";
            }
        }
    }
    
    void printPath(const vector<int>& parent, int vertex) {
        if (parent[vertex] == -1) {
            cout << vertex;
            return;
        }
        printPath(parent, parent[vertex]);
        cout << " -> " << vertex;
    }
};

// Alternative implementation using struct for cleaner syntax
struct DijkstraResult {
    vector<int> distances;
    vector<int> parents;
    
    void printPath(int vertex) const {
        vector<int> path;
        int current = vertex;
        
        while (current != -1) {
            path.push_back(current);
            current = parents[current];
        }
        
        reverse(path.begin(), path.end());
        
        for (size_t i = 0; i < path.size(); i++) {
            cout << path[i];
            if (i < path.size() - 1) cout << " -> ";
        }
    }
};

// Simplified Dijkstra function returning results
DijkstraResult dijkstraSimple(const vector<vector<pair<int, int>>>& graph, int src) {
    int n = graph.size();
    DijkstraResult result;
    result.distances.assign(n, INF);
    result.parents.assign(n, -1);
    
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> pq;
    
    result.distances[src] = 0;
    pq.push({0, src});
    
    while (!pq.empty()) {
        auto [currentDist, u] = pq.top();  // C++17 structured binding
        pq.pop();
        
        if (currentDist > result.distances[u]) continue;
        
        for (auto [v, weight] : graph[u]) {
            if (result.distances[u] + weight < result.distances[v]) {
                result.distances[v] = result.distances[u] + weight;
                result.parents[v] = u;
                pq.push({result.distances[v], v});
            }
        }
    }
    
    return result;
}

int main() {
    // Example 1: Using Graph class
    cout << "=== Example 1: Graph Class Implementation ===\n";
    Graph graph(6);
    
    // Add weighted edges
    graph.addEdge(0, 1, 4);
    graph.addEdge(0, 2, 2);
    graph.addEdge(1, 2, 1);
    graph.addEdge(1, 3, 5);
    graph.addEdge(2, 3, 8);
    graph.addEdge(2, 4, 10);
    graph.addEdge(3, 4, 2);
    graph.addEdge(3, 5, 6);
    graph.addEdge(4, 5, 3);
    
    graph.dijkstra(0);
    
    // Example 2: Using simplified function
    cout << "\n=== Example 2: Simplified Implementation ===\n";
    vector<vector<pair<int, int>>> adjGraph(6);
    
    // Build adjacency list: {destination, weight}
    adjGraph[0] = {{1, 4}, {2, 2}};
    adjGraph[1] = {{0, 4}, {2, 1}, {3, 5}};
    adjGraph[2] = {{0, 2}, {1, 1}, {3, 8}, {4, 10}};
    adjGraph[3] = {{1, 5}, {2, 8}, {4, 2}, {5, 6}};
    adjGraph[4] = {{2, 10}, {3, 2}, {5, 3}};
    adjGraph[5] = {{3, 6}, {4, 3}};
    
    auto result = dijkstraSimple(adjGraph, 0);
    
    cout << "Distances from vertex 0:\n";
    for (int i = 0; i < 6; i++) {
        cout << "Vertex " << i << ": distance = " << result.distances[i] << ", path = ";
        result.printPath(i);
        cout << "\n";
    }
    
    return 0;
}