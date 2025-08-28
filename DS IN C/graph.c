#include <stdio.h>
#include <stdlib.h>
typedef struct node {
    int data;
    struct node *next;
} Node;
void insert(Node* G[], int N, int u, int v){
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = v;
    newNode->next = G[u];
    G[u] = newNode;
}
void delete(Node* G[], int N, int u, int v){
    Node* temp = G[u];
    Node* prev = NULL;
    while (temp != NULL && temp->data != v){
        prev = temp;
        temp = temp->next;
    }
    if (temp == NULL) return; // Vertex v not found
    if (prev == NULL) {
        // Deleting the first node
        G[u] = temp->next;
    } else {
        prev->next = temp->next;
    }
    free(temp);
}