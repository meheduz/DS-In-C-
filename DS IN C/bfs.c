#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_VERTICES 100
#define WHITE 0
#define GREY 1
#define BLACK 2

// Vertex structure
typedef struct Vertex {
    int color;
    int distance;
    int parent;
} Vertex;

// Queue structure for BFS
typedef struct Queue {
    int items[MAX_VERTICES];
    int front;
    int rear;
} Queue;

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

// Queue operations
Queue* createQueue() {
    Queue* q = malloc(sizeof(Queue));
    q->front = -1;
    q->rear = -1;
    return q;
}

bool isEmpty(Queue* q) {
    return q->rear == -1;
}

void enqueue(Queue* q, int value) {
    if (q->rear == MAX_VERTICES - 1) {
        printf("Queue is full\n");
        return;
    }
    if (q->front == -1)
        q->front = 0;
    q->rear++;
    q->items[q->rear] = value;
}

int dequeue(Queue* q) {
    if (isEmpty(q)) {
        printf("Queue is empty\n");
        return -1;
    }
    int item = q->items[q->front];
    q->front++;
    if (q->front > q->rear) {
        q->front = q->rear = -1;
    }
    return item;
}

// Graph operations
Graph* createGraph(int vertices) {
    Graph* graph = malloc(sizeof(Graph));
    graph->numVertices = vertices;
    
    graph->adjLists = malloc(vertices * sizeof(Node*));
    graph->vertices = malloc(vertices * sizeof(Vertex));
    
    for (int i = 0; i < vertices; i++) {
        graph->adjLists[i] = NULL;
        graph->vertices[i].color = WHITE;
        graph->vertices[i].distance = -1;
        graph->vertices[i].parent = -1;
    }
    
    return graph;
}

void addEdge(Graph* graph, int src, int dest) {
    // Add edge from src to dest
    Node* newNode = malloc(sizeof(Node));
    newNode->vertex = dest;
    newNode->next = graph->adjLists[src];
    graph->adjLists[src] = newNode;
    
    // For undirected graph, add edge from dest to src
    newNode = malloc(sizeof(Node));
    newNode->vertex = src;
    newNode->next = graph->adjLists[dest];
    graph->adjLists[dest] = newNode;
}

// BFS Implementation
void BFS(Graph* graph, int startVertex) {
    // Initialize all vertices
    for (int i = 0; i < graph->numVertices; i++) {
        graph->vertices[i].color = WHITE;
        graph->vertices[i].distance = -1;
        graph->vertices[i].parent = -1;
    }
    
    // Initialize start vertex
    graph->vertices[startVertex].color = GREY;
    graph->vertices[startVertex].distance = 0;
    graph->vertices[startVertex].parent = -1;
    
    // Create queue and add start vertex
    Queue* q = createQueue();
    enqueue(q, startVertex);
    
    printf("BFS traversal starting from vertex %d:\n", startVertex);
    
    while (!isEmpty(q)) {
        int u = dequeue(q);
        printf("Visiting vertex %d (distance: %d)\n", u, graph->vertices[u].distance);
        
        // Check all adjacent vertices
        Node* temp = graph->adjLists[u];
        while (temp) {
            int v = temp->vertex;
            
            if (graph->vertices[v].color == WHITE) {
                graph->vertices[v].color = GREY;
                graph->vertices[v].distance = graph->vertices[u].distance + 1;
                graph->vertices[v].parent = u;
                enqueue(q, v);
            }
            temp = temp->next;
        }
        
        graph->vertices[u].color = BLACK;
    }
    
    free(q);
}

// Helper function to print shortest path
void printPath(Graph* graph, int start, int end) {
    if (graph->vertices[end].distance == -1) {
        printf("No path from %d to %d\n", start, end);
        return;
    }
    
    printf("Shortest path from %d to %d (distance %d): ", 
           start, end, graph->vertices[end].distance);
    
    // Reconstruct path using parent pointers
    int path[MAX_VERTICES];
    int pathLength = 0;
    int current = end;
    
    while (current != -1) {
        path[pathLength++] = current;
        current = graph->vertices[current].parent;
    }
    
    // Print path in reverse order
    for (int i = pathLength - 1; i >= 0; i--) {
        printf("%d", path[i]);
        if (i > 0) printf(" -> ");
    }
    printf("\n");
}

// Example usage
int main() {
    // Create a graph with 6 vertices
    Graph* graph = createGraph(6);
    
    // Add edges
    addEdge(graph, 0, 1);
    addEdge(graph, 0, 2);
    addEdge(graph, 1, 3);
    addEdge(graph, 1, 4);
    addEdge(graph, 2, 4);
    addEdge(graph, 3, 5);
    addEdge(graph, 4, 5);
    
    // Run BFS from vertex 0
    BFS(graph, 0);
    
    printf("\nShortest paths:\n");
    for (int i = 1; i < graph->numVertices; i++) {
        printPath(graph, 0, i);
    }
    
    // Free memory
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
    
    return 0;
}