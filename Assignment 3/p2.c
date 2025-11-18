#include <stdio.h>
#include <stdlib.h>


int swaps = 0;
void swap(int *a , int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
    swaps++;
}


void heapify(int* arr , int n , int i ) {
    int p = i;
    int c1 = 2 * i + 1 , c2 = 2 * i + 2;
    if (c1 < n && arr[c1] > arr[p]) p = c1;
    if (c2 < n && arr[c2] > arr[p]) p = c2;

    if (p != i) {
        swap(&arr[i], &arr[p]);
        heapify(arr , n , p);
    }

}

void heapsort(int *arr , int n ) {
    for (int i = n/2 - 1; i >= 0; i--) {
        heapify(arr , n , i);
    }

    for (int i = n-1; i >= 0; i--) {
        swap(&arr[i], &arr[0]);
        heapify(arr , i , 0);
    }
}

int main(int argc, char **argv) {
    if (argc > 2) {
        printf("Invalid number of arguments\n");
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    int n;
    fscanf(fp, "%d", &n);
    int *arr = (int *) malloc(n * sizeof(int));
    for (int i = 0; i < n; i++) {
        fscanf(fp, "%d", &arr[i]);
    }


    heapsort(arr , n);

    printf("Sorted Array\n");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    printf("The No. of Swaps : %d\n",swaps);

    free(arr);

    return 0;
}