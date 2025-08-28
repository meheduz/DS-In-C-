// Min Heap implementation in C

#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define MAX_SIZE 100

int heap[MAX_SIZE];
int heap_size = 0;

// ===== Helper functions =====
int parent(int i) { return (i - 1) / 2; }
int leftChild(int i) { return 2 * i + 1; }
int rightChild(int i) { return 2 * i + 2; }

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// ===== Shift Up (Reheapify Upwards) =====
void shiftUp(int i) {
    while (i > 0 && heap[parent(i)] > heap[i]) { // parent > child
        swap(&heap[parent(i)], &heap[i]);
        i = parent(i);
    }
}

// ===== Shift Down (Reheapify Downwards) =====
void shiftDown(int i) {
    int minIndex = i;
    int l = leftChild(i);
    if (l < heap_size && heap[l] < heap[minIndex])
        minIndex = l;
    int r = rightChild(i);
    if (r < heap_size && heap[r] < heap[minIndex])
        minIndex = r;

    if (i != minIndex) {
        swap(&heap[i], &heap[minIndex]);
        shiftDown(minIndex);
    }
}

// ===== Insert a Node =====
void insert(int value) {
    if (heap_size == MAX_SIZE) {
        printf("Heap is full!\n");
        return;
    }
    heap[heap_size] = value;
    heap_size++;
    shiftUp(heap_size - 1);
}

// ===== Extract Min (Remove root) =====
int extractMin() {
    if (heap_size == 0) {
        printf("Heap is empty!\n");
        return -1;
    }
    int result = heap[0];
    heap[0] = heap[heap_size - 1];
    heap_size--;
    shiftDown(0);
    return result;
}

// ===== Increase Key =====
void increaseKey(int i, int new_val) {
    heap[i] = new_val;
    shiftDown(i);  // bigger value goes down
}

// ===== Decrease Key =====
void decreaseKey(int i, int new_val) {
    heap[i] = new_val;
    shiftUp(i);    // smaller value goes up
}

// ===== Remove from Arbitrary Index =====
void removeAtIndex(int i) {
    decreaseKey(i, INT_MIN); // smallest value goes to root
    extractMin();
}

// ===== Build Heap from Array =====
void buildHeap(int arr[], int n) {
    heap_size = n;
    for (int i = 0; i < n; i++)
        heap[i] = arr[i];
    for (int i = heap_size / 2 - 1; i >= 0; i--)
        shiftDown(i);
}

// ===== Heap Sort (Ascending order) =====
void heapSort(int arr[], int n) {
    buildHeap(arr, n);
    for (int i = 0; i < n; i++) {
        arr[i] = extractMin();
    }
}

// ===== Print Heap =====
void printHeap() {
    for (int i = 0; i < heap_size; i++)
        printf("%d ", heap[i]);
    printf("\n");
}

// ===== Main function for demo =====
int main() {
    printf("=== Insert Elements ===\n");
    insert(19);
    insert(42);
    insert(35);
    insert(23);
    insert(45);
    insert(27);
    printHeap();

    printf("\n=== Extract Min ===\n");
    printf("Extracted: %d\n", extractMin());
    printHeap();

    printf("\n=== Increase Key (index 1 -> 50) ===\n");
    increaseKey(1, 50);
    printHeap();

    printf("\n=== Decrease Key (index 2 -> 10) ===\n");
    decreaseKey(2, 10);
    printHeap();

    printf("\n=== Remove at Index 1 ===\n");
    removeAtIndex(1);
    printHeap();

    printf("\n=== Heap Sort ===\n");
    int arr[] = {3, 5, 1, 10, 2, 7};
    int n = sizeof(arr)/sizeof(arr[0]);
    heapSort(arr, n);
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n");

    return 0;
}