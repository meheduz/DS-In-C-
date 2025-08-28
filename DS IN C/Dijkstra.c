#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>

#define MAX_VERTICES 100
#define INF INT_MAX

// Edge structure for weighted graph
typedef struct Edge {
    int destination;
    int weight;
    struct Edge* next;
} Edge;

// Graph structure
typedef struct Graph {
    int numVertices;
    Edge** adjLists;  // Array of adjacency lists
} Graph;

// Priority Queue (Min Heap) for Dijkstra
typedef struct MinHeapNode {
    int vertex;
    int distance;
} MinHeapNode;

typedef struct MinHeap {
    int size;
    int capacity;
    int* position;  // Position of vertices in heap
    MinHeapNode** array;
} MinHeap;

// Create a new min heap node
MinHeapNode* createMinHeapNode(int v, int dist) {
    MinHeapNode* node = malloc(sizeof(MinHeapNode));
    node->vertex = v;
    node->distance = dist;
    return node;
}

// Create a min heap
MinHeap* createMinHeap(int capacity) {
    MinHeap* minHeap = malloc(sizeof(MinHeap));
    minHeap->position = malloc(capacity * sizeof(int));
    minHeap->size = 0;
    minHeap->capacity = capacity;
    minHeap->array = malloc(capacity * sizeof(MinHeapNode*));
    return minHeap;
}

// Swap two nodes in min heap
void swapMinHeapNode(MinHeapNode** a, MinHeapNode** b) {
    MinHeapNode* t = *a;
    *a = *b;
    *b = t;
}

// Heapify function
void minHeapify(MinHeap* minHeap, int idx) {
    int smallest = idx;
    int left = 2 * idx + 1;
    int right = 2 * idx + 2;

    if (left < minHeap->size && 
        minHeap->array[left]->distance < minHeap->array[smallest]->distance)
        smallest = left;

    if (right < minHeap->size && 
        minHeap->array[right]->distance < minHeap->array[smallest]->distance)
        smallest = right;

    if (smallest != idx) {
        // Update positions
        minHeap->position[minHeap->array[smallest]->vertex] = idx;
        minHeap->position[minHeap->array[idx]->vertex] = smallest;

        // Swap nodes
        swapMinHeapNode(&minHeap->array[smallest], &minHeap->array[idx]);
        minHeapify(minHeap, smallest);
    }
}

// Check if heap is empty
bool isEmpty(MinHeap* minHeap) {
    return minHeap->size == 0;
}

// Extract minimum node from heap
MinHeapNode* extractMin(MinHeap* minHeap) {
    if (isEmpty(minHeap))
        return NULL;

    MinHeapNode* root = minHeap->array[0];
    MinHeapNode* lastNode = minHeap->array[minHeap->size - 1];
    minHeap->array[0] = lastNode;

    minHeap->position[root->vertex] = minHeap->size - 1;
    minHeap->position[lastNode->vertex] = 0;

    --minHeap->size;
    minHeapify(minHeap, 0);

    return root;
}

// Decrease key operation for priority queue
void decreaseKey(MinHeap* minHeap, int v, int dist) {
    int i = minHeap->position[v];
    minHeap->array[i]->distance = dist;

    // Fix the min heap property if it is violated
    while (i && minHeap->array[i]->distance < minHeap->array[(i - 1) / 2]->distance) {
        minHeap->position[minHeap->array[i]->vertex] = (i - 1) / 2;
        minHeap->position[minHeap->array[(i - 1) / 2]->vertex] = i;
        swapMinHeapNode(&minHeap->array[i], &minHeap->array[(i - 1) / 2]);
        i = (i - 1) / 2;
    }
}

// Check if a vertex is in min heap
bool isInMinHeap(MinHeap* minHeap, int v) {
    return minHeap->position[v] < minHeap->size;
}

// Create graph
Graph* createGraph(int vertices) {
    Graph* graph = malloc(sizeof(Graph));
    graph->numVertices = vertices;
    graph->adjLists = malloc(vertices * sizeof(Edge*));
    
    for (int i = 0; i < vertices; i++)
        graph->adjLists[i] = NULL;
    
    return graph;
}

// Add weighted edge to graph
void addEdge(Graph* graph, int src, int dest, int weight) {
    Edge* newEdge = malloc(sizeof(Edge));
    newEdge->destination = dest;
    newEdge->weight = weight;
    newEdge->next = graph->adjLists[src];
    graph->adjLists[src] = newEdge;
    
    // For undirected graph, add reverse edge
    newEdge = malloc(sizeof(Edge));
    newEdge->destination = src;
    newEdge->weight = weight;
    newEdge->next = graph->adjLists[dest];
    graph->adjLists[dest] = newEdge;
}

// Dijkstra's Algorithm Implementation
void dijkstra(Graph* graph, int src) {
    int V = graph->numVertices;
    int* dist = malloc(V * sizeof(int));      // d[v] in pseudocode
    int* parent = malloc(V * sizeof(int));    // p[v] in pseudocode
    
    // Create min heap (Q in pseudocode)
    MinHeap* minHeap = createMinHeap(V);
    
    // Initialize distances and parents
    for (int v = 0; v < V; v++) {
        dist[v] = INF;           // d[v] = ∞
        parent[v] = -1;          // p[v] = ∞ (using -1 instead)
        minHeap->array[v] = createMinHeapNode(v, dist[v]);
        minHeap->position[v] = v;
    }
    
    // Set source distance and parent
    dist[src] = 0;               // d[s] = 0
    parent[src] = -1;            // p[s] = -1
    decreaseKey(minHeap, src, dist[src]);
    minHeap->size = V;
    
    printf("Dijkstra's algorithm starting from vertex %d:\n", src);
    
    // Main algorithm loop
    while (!isEmpty(minHeap)) {
        // u = ExtractMin(Q)
        MinHeapNode* minHeapNode = extractMin(minHeap);
        int u = minHeapNode->vertex;
        
        printf("Processing vertex %d (distance: %d)\n", u, dist[u]);
        
        // S = S ∪ {u} (implicitly done by removing from Q)
        
        // For each v ∈ u->adj
        Edge* crawl = graph->adjLists[u];
        while (crawl != NULL) {
            int v = crawl->destination;
            int weight = crawl->weight;
            
            // If v is still in Q and distance can be shortened
            if (isInMinHeap(minHeap, v) && dist[u] != INF && 
                weight + dist[u] < dist[v]) {
                
                // d[v] = d[u] + w(u,v)
                dist[v] = dist[u] + weight;
                
                // p[v] = u
                parent[v] = u;
                
                // Update priority in queue (decrease key)
                decreaseKey(minHeap, v, dist[v]);
            }
            crawl = crawl->next;
        }
        free(minHeapNode);
    }
    
    // Print results
    printf("\nShortest distances from source %d:\n", src);
    printf("Vertex\tDistance\tPath\n");
    for (int i = 0; i < V; i++) {
        printf("%d\t", i);
        if (dist[i] == INF)
            printf("INF\t\tNo path\n");
        else {
            printf("%d\t\t", dist[i]);
            printPath(parent, i);
        }
    }
    
    // Cleanup
    free(dist);
    free(parent);
    free(minHeap->position);
    free(minHeap->array);
    free(minHeap);
}

// Helper function to print path
void printPath(int parent[], int j) {
    if (parent[j] == -1) {
        printf("%d", j);
        return;
    }
    printPath(parent, parent[j]);
    printf(" -> %d", j);
}

// Example usage
int main() {
    // Create a graph with 6 vertices
    Graph* graph = createGraph(6);
    
    // Add weighted edges
    addEdge(graph, 0, 1, 4);
    addEdge(graph, 0, 2, 2);
    addEdge(graph, 1, 2, 1);
    addEdge(graph, 1, 3, 5);
    addEdge(graph, 2, 3, 8);
    addEdge(graph, 2, 4, 10);
    addEdge(graph, 3, 4, 2);
    addEdge(graph, 3, 5, 6);
    addEdge(graph, 4, 5, 3);
    
    // Run Dijkstra from vertex 0
    dijkstra(graph, 0);
    
    // Cleanup
    for (int i = 0; i < graph->numVertices; i++) {
        Edge* temp = graph->adjLists[i];
        while (temp) {
            Edge* toDelete = temp;
            temp = temp->next;
            free(toDelete);
        }
    }
    free(graph->adjLists);
    free(graph);
    
    return 0;
}