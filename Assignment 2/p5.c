#include <stdio.h>
#include <stdlib.h>


int* push(int val , int *n , int *heap , int size) {
    int i = ++(*n);
    while (i != 1 && val > heap[i/2]) {
        heap[i] = heap[i/2];
        i /= 2;
    }

    heap[i] = val;

    return heap;
}

void print(int *heap , int size) {
    printf("Max Heap\n");
    for (int i = 0; i < size; i++) printf("%d ", heap[i]);
}


int main(int argc, char const *argv[]) {
    int *heap , n;
    if (argc > 2) printf("Too many arguments\n");
    FILE *fp = fopen(argv[1], "r");
    fscanf(fp , "%d" , &n);
    int k = 0;
    heap=(int*)malloc(sizeof(int) * (n+1));
    for (int i = 0; i < n; i++) {
        int val;
        fscanf(fp , "%d", &val);
        heap = push(val , &k , heap , n);
    }
    print(heap , k);
    printf("\n");
    free(heap);
    fclose(fp);
    return 0;
}