#include <stdio.h>
#include <stdlib.h>
typedef struct node{
    int data;
    struct node *right;
    struct node *left;
}Node;

Node* insert(Node* root, int data){
    if (root == NULL){
        Node* new_node = (Node*)malloc(sizeof(Node));
        new_node->data = data;
        new_node->left = new_node->right = NULL;
        return new_node;
    }
    if (data < root->data){
        root->left = insert(root->left, data);
    } else {
        root->right = insert(root->right, data);
    }
    return root;
}
Node* search(Node* root, int data){
    if (root == NULL || root->data == data){
        return root;
    }
    if (data < root->data){
        return search(root->left, data);
    }
    return search(root->right, data);
}
Node* delete(Node* root, int data){
    if (root == NULL) return NULL;
    if (data < root->data){
        root->left = delete(root->left, data);
    } else if (data > root->data){
        root->right = delete(root->right, data);
    } else {
        // Node with only one child or no child
        if (root->left == NULL){
            Node* temp = root->right;
            free(root);
            return temp;
        } else if (root->right == NULL){
            Node* temp = root->left;
            free(root);
            return temp;
        }
        // Node with two children: Get the inorder successor (smallest in the right subtree)
        Node* temp = root->right;
        while (temp && temp->left != NULL) temp = temp->left;
        root->data = temp->data;
        root->right = delete(root->right, temp->data);
    }
    return root;
}