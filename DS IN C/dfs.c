#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_VERTICES 100
#define WHITE 0
#define GREY 1
#define BLACK 2

// Global time counter
int time_counter;

// Vertex structure
typedef struct Vertex {
    int color;
    int discoveryTime;  // d in pseudocode
    int finishTime;     // f in pseudocode
    int parent;
} Vertex;

// Graph structure (adjacency list representation)
typedef struct Node {
    int vertex;
    struct Node* next;
} Node;

typedef struct Graph {
    int numVertices;
    Node** adjLists;
    Vertex* vertices;
} Graph;

// Create graph
Graph* createGraph(int vertices) {
    Graph* graph = malloc(sizeof(Graph));
    graph->numVertices = vertices;
    graph->adjLists = malloc(vertices * sizeof(Node*));
    graph->vertices = malloc(vertices * sizeof(Vertex));
    
    for (int i = 0; i < vertices; i++) {
        graph->adjLists[i] = NULL;
        graph->vertices[i].color = WHITE;
        graph->vertices[i].discoveryTime = -1;
        graph->vertices[i].finishTime = -1;
        graph->vertices[i].parent = -1;
    }
    
    return graph;
}

// Add edge to graph
void addEdge(Graph* graph, int src, int dest) {
    // Add edge from src to dest
    Node* newNode = malloc(sizeof(Node));
    newNode->vertex = dest;
    newNode->next = graph->adjLists[src];
    graph->adjLists[src] = newNode;
    
    // For undirected graph, uncomment the following:
    /*
    newNode = malloc(sizeof(Node));
    newNode->vertex = src;
    newNode->next = graph->adjLists[dest];
    graph->adjLists[dest] = newNode;
    */
}

// DFS_Visit function - matches DFS_Visit(u) pseudocode
void DFS_Visit(Graph* graph, int u) {
    graph->vertices[u].color = GREY;        // u->color = GREY
    time_counter = time_counter + 1;        // time = time + 1
    graph->vertices[u].discoveryTime = time_counter;  // u->d = time
    
    printf("Discovered vertex %d at time %d\n", u, time_counter);
    
    // For each v ∈ u->Adj[]
    Node* temp = graph->adjLists[u];
    while (temp) {
        int v = temp->vertex;
        
        if (graph->vertices[v].color == WHITE) {  // if (v->color == WHITE)
            graph->vertices[v].parent = u;        // Set parent
            DFS_Visit(graph, v);                  // DFS_Visit(v)
        }
        temp = temp->next;
    }
    
    graph->vertices[u].color = BLACK;       // u->color = BLACK
    time_counter = time_counter + 1;        // time = time + 1
    graph->vertices[u].finishTime = time_counter;    // u->f = time
    
    printf("Finished vertex %d at time %d\n", u, time_counter);
}

// Main DFS function - matches DFS(G) pseudocode
void DFS(Graph* graph) {
    printf("Starting DFS traversal:\n");
    printf("======================\n");
    
    // Initialize all vertices - for each vertex u ∈ G->V
    for (int u = 0; u < graph->numVertices; u++) {
        graph->vertices[u].color = WHITE;  // u->color = WHITE
    }
    
    time_counter = 0;  // time = 0
    
    // For each vertex u ∈ G->V
    for (int u = 0; u < graph->numVertices; u++) {
        if (graph->vertices[u].color == WHITE) {  // if (u->color == WHITE)
            DFS_Visit(graph, u);  // DFS_Visit(u)
        }
    }
}

// Print results
void printResults(Graph* graph) {
    printf("\nDFS Results:\n");
    printf("============\n");
    printf("Vertex\tColor\tDiscovery\tFinish\tParent\n");
    printf("------\t-----\t---------\t------\t------\n");
    
    for (int i = 0; i < graph->numVertices; i++) {
        printf("%d\t", i);
        
        // Print color
        switch (graph->vertices[i].color) {
            case WHITE: printf("WHITE"); break;
            case GREY:  printf("GREY "); break;
            case BLACK: printf("BLACK"); break;
        }
        
        printf("\t%9d\t%6d\t", 
               graph->vertices[i].discoveryTime, 
               graph->vertices[i].finishTime);
        
        if (graph->vertices[i].parent == -1)
            printf("NIL");
        else
            printf("%d", graph->vertices[i].parent);
        
        printf("\n");
    }
}

// Print DFS forest
void printTree(Graph* graph, int vertex, int depth) {
    // Print indentation
    for (int i = 0; i < depth; i++) {
        printf("  ");
    }
    printf("└─ %d [%d/%d]\n", vertex, 
           graph->vertices[vertex].discoveryTime,
           graph->vertices[vertex].finishTime);
    
    // Print children
    for (int i = 0; i < graph->numVertices; i++) {
        if (graph->vertices[i].parent == vertex) {
            printTree(graph, i, depth + 1);
        }
    }
}

void printDFSForest(Graph* graph) {
    printf("\nDFS Forest (Parent-Child relationships):\n");
    printf("========================================\n");
    
    for (int i = 0; i < graph->numVertices; i++) {
        if (graph->vertices[i].parent == -1) {
            printf("Tree rooted at vertex %d:\n", i);
            printTree(graph, i, 0);
            printf("\n");
        }
    }
}

// Edge classification
void classifyEdges(Graph* graph) {
    printf("\nEdge Classification:\n");
    printf("===================\n");
    
    for (int u = 0; u < graph->numVertices; u++) {
        Node* temp = graph->adjLists[u];
        while (temp) {
            int v = temp->vertex;
            printf("Edge (%d,%d): ", u, v);
            
            if (graph->vertices[v].parent == u) {
                printf("Tree Edge");
            } else if (graph->vertices[v].color == GREY) {
                printf("Back Edge");
            } else if (graph->vertices[v].discoveryTime > graph->vertices[u].discoveryTime) {
                printf("Forward Edge");
            } else {
                printf("Cross Edge");
            }
            printf("\n");
            temp = temp->next;
        }
    }
}

// Simple DFS for basic traversal (alternative implementation)
void simpleDFS(Graph* graph, int start, bool* visited) {
    visited[start] = true;
    printf("Visiting: %d ", start);
    
    Node* temp = graph->adjLists[start];
    while (temp) {
        int neighbor = temp->vertex;
        if (!visited[neighbor]) {
            simpleDFS(graph, neighbor, visited);
        }
        temp = temp->next;
    }
}

void simpleDFSTraversal(Graph* graph) {
    bool* visited = malloc(graph->numVertices * sizeof(bool));
    
    // Initialize visited array
    for (int i = 0; i < graph->numVertices; i++) {
        visited[i] = false;
    }
    
    printf("Simple DFS traversal: ");
    for (int i = 0; i < graph->numVertices; i++) {
        if (!visited[i]) {
            simpleDFS(graph, i, visited);
        }
    }
    printf("\n");
    
    free(visited);
}

// Check if graph has cycle (using DFS)
bool hasCycleDFS(Graph* graph, int vertex, bool* visited, bool* recStack) {
    visited[vertex] = true;
    recStack[vertex] = true;
    
    Node* temp = graph->adjLists[vertex];
    while (temp) {
        int neighbor = temp->vertex;
        
        if (!visited[neighbor] && hasCycleDFS(graph, neighbor, visited, recStack)) {
            return true;
        } else if (recStack[neighbor]) {
            return true;
        }
        temp = temp->next;
    }
    
    recStack[vertex] = false;
    return false;
}

bool hasCycle(Graph* graph) {
    bool* visited = malloc(graph->numVertices * sizeof(bool));
    bool* recStack = malloc(graph->numVertices * sizeof(bool));
    
    for (int i = 0; i < graph->numVertices; i++) {
        visited[i] = false;
        recStack[i] = false;
    }
    
    for (int i = 0; i < graph->numVertices; i++) {
        if (!visited[i] && hasCycleDFS(graph, i, visited, recStack)) {
            free(visited);
            free(recStack);
            return true;
        }
    }
    
    free(visited);
    free(recStack);
    return false;
}

// Free graph memory
void freeGraph(Graph* graph) {
    for (int i = 0; i < graph->numVertices; i++) {
        Node* temp = graph->adjLists[i];
        while (temp) {
            Node* toDelete = temp;
            temp = temp->next;
            free(toDelete);
        }
    }
    free(graph->adjLists);
    free(graph->vertices);
    free(graph);
}

int main() {
    // Example 1: Complete DFS implementation
    printf("=== Example 1: Complete DFS Implementation ===\n");
    Graph* graph = createGraph(6);
    
    // Create a directed graph
    addEdge(graph, 0, 1);
    addEdge(graph, 0, 2);
    addEdge(graph, 1, 3);
    addEdge(graph, 2, 1);
    addEdge(graph, 2, 4);
    addEdge(graph, 3, 5);
    addEdge(graph, 4, 3);
    addEdge(graph, 4, 5);
    
    DFS(graph);
    printResults(graph);
    printDFSForest(graph);
    classifyEdges(graph);
    
    // Example 2: Simple DFS
    printf("\n=== Example 2: Simple DFS Implementation ===\n");
    Graph* simpleGraph = createGraph(5);
    
    addEdge(simpleGraph, 0, 1);
    addEdge(simpleGraph, 0, 2);
    addEdge(simpleGraph, 1, 3);
    addEdge(simpleGraph, 2, 4);
    
    simpleDFSTraversal(simpleGraph);
    
    // Example 3: Cycle detection
    printf("\n=== Example 3: Cycle Detection ===\n");
    printf("Graph 1 has cycle: %s\n", hasCycle(graph) ? "Yes" : "No");
    printf("Graph 2 has cycle: %s\n", hasCycle(simpleGraph) ? "Yes" : "No");
    
    // Cleanup
    freeGraph(graph);
    freeGraph(simpleGraph);
    
    return 0;
}