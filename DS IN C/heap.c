#include <stdio.h>
#include <stdlib.h>

int left(int i){
    return 2*i;
}
int right(int i){
    return 2*i+1;
}
int parent(int i){
    return i/2;
}

int is_max_heap( int H[], int heap_size){
    int i, p;
    for( i = heap_size; i > 1; i--){
        p = parent(i);
        printf("i = %d, p = %d\tH[i] = %d, H[p] = %d\n", i, p, H[i], H[p]);
        if( H[p] < H[i]) return 0;
    }
}

void max_heapify( int heap[], int i, int heap_size){
    int l = left(i);
    int r = right(i);
    int largest;
    if( l <= heap_size && heap[l] > heap[i]) largest = l;
    else largest = i;
    if( r <= heap_size && heap[r] > heap[largest]) largest = r;
    if( largest != i){
        // swap heap[i] and heap[largest]
        int temp = heap[i];
        heap[i] = heap[largest];
        heap[largest] = temp;
        max_heapify(heap, largest, heap_size);

        // We can write like this 

        // if (largest == i){
        //     return;
        // }
        // temp = heap[i];
        // heap[i] = heap[largest];
        // heap[largest] = temp;
        // max_heapify(heap, largest, heap_size);
    }
}

void print_heap(int heap[], int heap_size) {
    for (int i = 1; i <= heap_size; i++) {
        printf("%d ", heap[i]);
    }
    printf("\n");
}

void build_max_heap(int heap[], int heap_size){
    for( int i = heap_size/2; i >= 1; i--){
        max_heapify(heap, i, heap_size);
    }
}


void heap_sort(int heap[], int heap_size){
    int i, t;
    for (i = heap_size; i > 1; i--) {
        // Swap heap[1] and heap[i]
        t = heap[1];
        heap[1] = heap[i];
        heap[i] = t;
        max_heapify(heap, 1, i - 1);
    }
}


int main(){
    int heap[] = {0, 10, 20, 30, 25, 5, 40, 22, 35}; // Example heap
    int heap_size = 8;

    printf("Heap elements: ");
    print_heap(heap, heap_size);

    printf("Is max heap: %d\n", is_max_heap(heap, heap_size));

    max_heapify(heap, 3, heap_size);    

    printf("Heap elements after max_heapify: ");
    print_heap(heap, heap_size);

    return 0;
}
