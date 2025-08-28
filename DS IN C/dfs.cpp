#include <iostream>
#include <vector>
#include <iomanip>

using namespace std;

// Color constants
enum Color { WHITE, GREY, BLACK };

// Vertex structure
struct Vertex {
    Color color;
    int discoveryTime;  // d in pseudocode
    int finishTime;     // f in pseudocode
    int parent;
    
    Vertex() : color(WHITE), discoveryTime(-1), finishTime(-1), parent(-1) {}
};

// Graph class for DFS
class Graph {
private:
    int numVertices;
    vector<vector<int>> adjList;
    vector<Vertex> vertices;
    int time;  // Global time counter
    
public:
    Graph(int vertices) : numVertices(vertices), time(0) {
        adjList.resize(vertices);
        this->vertices.resize(vertices);
    }
    
    void addEdge(int src, int dest) {
        adjList[src].push_back(dest);
        // For undirected graph, uncomment the next line:
        // adjList[dest].push_back(src);
    }
    
    // Main DFS function - matches DFS(G) pseudocode
    void DFS() {
        cout << "Starting DFS traversal:\n";
        cout << "======================\n";
        
        // Initialize all vertices - for each vertex u ∈ G->V
        for (int u = 0; u < numVertices; u++) {
            vertices[u].color = WHITE;  // u->color = WHITE
        }
        
        time = 0;  // time = 0
        
        // For each vertex u ∈ G->V
        for (int u = 0; u < numVertices; u++) {
            if (vertices[u].color == WHITE) {  // if (u->color == WHITE)
                DFS_Visit(u);  // DFS_Visit(u)
            }
        }
        
        printResults();
    }
    
private:
    // DFS_Visit function - matches DFS_Visit(u) pseudocode
    void DFS_Visit(int u) {
        vertices[u].color = GREY;     // u->color = GREY
        time = time + 1;              // time = time + 1
        vertices[u].discoveryTime = time;  // u->d = time
        
        cout << "Discovered vertex " << u << " at time " << time << endl;
        
        // For each v ∈ u->Adj[]
        for (int v : adjList[u]) {
            if (vertices[v].color == WHITE) {  // if (v->color == WHITE)
                vertices[v].parent = u;        // Set parent (implicit in pseudocode)
                DFS_Visit(v);                  // DFS_Visit(v)
            }
        }
        
        vertices[u].color = BLACK;    // u->color = BLACK
        time = time + 1;              // time = time + 1
        vertices[u].finishTime = time;     // u->f = time
        
        cout << "Finished vertex " << u << " at time " << time << endl;
    }
    
    void printResults() {
        cout << "\nDFS Results:\n";
        cout << "============\n";
        cout << "Vertex\tColor\tDiscovery\tFinish\tParent\n";
        cout << "------\t-----\t---------\t------\t------\n";
        
        for (int i = 0; i < numVertices; i++) {
            cout << i << "\t";
            
            // Print color
            switch (vertices[i].color) {
                case WHITE: cout << "WHITE"; break;
                case GREY:  cout << "GREY";  break;
                case BLACK: cout << "BLACK"; break;
            }
            
            cout << "\t" << setw(9) << vertices[i].discoveryTime;
            cout << "\t" << setw(6) << vertices[i].finishTime;
            cout << "\t" << setw(6);
            
            if (vertices[i].parent == -1)
                cout << "NIL";
            else
                cout << vertices[i].parent;
            
            cout << endl;
        }
    }
    
public:
    // Helper function to print DFS forest
    void printDFSForest() {
        cout << "\nDFS Forest (Parent-Child relationships):\n";
        cout << "========================================\n";
        
        for (int i = 0; i < numVertices; i++) {
            if (vertices[i].parent == -1) {
                cout << "Tree rooted at vertex " << i << ":\n";
                printTree(i, 0);
                cout << endl;
            }
        }
    }
    
private:
    void printTree(int vertex, int depth) {
        // Print indentation
        for (int i = 0; i < depth; i++) {
            cout << "  ";
        }
        cout << "└─ " << vertex << " [" << vertices[vertex].discoveryTime 
             << "/" << vertices[vertex].finishTime << "]\n";
        
        // Print children
        for (int i = 0; i < numVertices; i++) {
            if (vertices[i].parent == vertex) {
                printTree(i, depth + 1);
            }
        }
    }
    
public:
    // Edge classification based on DFS
    void classifyEdges() {
        cout << "\nEdge Classification:\n";
        cout << "===================\n";
        
        for (int u = 0; u < numVertices; u++) {
            for (int v : adjList[u]) {
                cout << "Edge (" << u << "," << v << "): ";
                
                if (vertices[v].parent == u) {
                    cout << "Tree Edge";
                } else if (vertices[v].color == GREY) {
                    cout << "Back Edge";
                } else if (vertices[v].discoveryTime > vertices[u].discoveryTime) {
                    cout << "Forward Edge";
                } else {
                    cout << "Cross Edge";
                }
                cout << endl;
            }
        }
    }
};

// Alternative recursive DFS implementation with different interface
class SimpleDFS {
private:
    vector<vector<int>> graph;
    vector<bool> visited;
    vector<int> visitOrder;
    
public:
    SimpleDFS(int vertices) : graph(vertices), visited(vertices, false) {}
    
    void addEdge(int src, int dest) {
        graph[src].push_back(dest);
    }
    
    void dfs(int start) {
        visited[start] = true;
        visitOrder.push_back(start);
        cout << "Visiting: " << start << " ";
        
        for (int neighbor : graph[start]) {
            if (!visited[neighbor]) {
                dfs(neighbor);
            }
        }
    }
    
    void dfsAll() {
        cout << "Simple DFS traversal: ";
        for (int i = 0; i < graph.size(); i++) {
            if (!visited[i]) {
                dfs(i);
            }
        }
        cout << endl;
    }
    
    vector<int> getVisitOrder() const {
        return visitOrder;
    }
};

int main() {
    // Example 1: Full DFS implementation with timing
    cout << "=== Example 1: Complete DFS Implementation ===\n";
    Graph graph(6);
    
    // Create a directed graph
    graph.addEdge(0, 1);
    graph.addEdge(0, 2);
    graph.addEdge(1, 3);
    graph.addEdge(2, 1);
    graph.addEdge(2, 4);
    graph.addEdge(3, 5);
    graph.addEdge(4, 3);
    graph.addEdge(4, 5);
    
    graph.DFS();
    graph.printDFSForest();
    graph.classifyEdges();
    
    // Example 2: Simple DFS
    cout << "\n=== Example 2: Simple DFS Implementation ===\n";
    SimpleDFS simpleDFS(5);
    
    simpleDFS.addEdge(0, 1);
    simpleDFS.addEdge(0, 2);
    simpleDFS.addEdge(1, 3);
    simpleDFS.addEdge(2, 4);
    
    simpleDFS.dfsAll();
    
    auto order = simpleDFS.getVisitOrder();
    cout << "Visit order: ";
    for (int vertex : order) {
        cout << vertex << " ";
    }
    cout << endl;
    
    return 0;
}