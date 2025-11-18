#include <stdio.h>
#include <stdlib.h>
#include <time.h>
long swaps = 0;
long comps = 0;

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
    swaps++;
}

int medianOfThree(int* arr , int a , int b , int c) {
    comps+=3;
    if ((arr[a] > arr[b]) ^ (arr[a] > arr[c])) return a;
    else if ((arr[b] < arr[c]) ^ (arr[b] < arr[a])) return b;
    else return c;
}


int partition(int *arr, int l, int r , int pivotType) {

    int pI;
    if (pivotType == 1) pI = l;
    else if (pivotType == 2) pI = l + rand()%(r - l + 1);
    else pI = medianOfThree(arr , l , l + (r - l) / 2, r);

    swap(&arr[l] , &arr[pI]);


    int pivot = arr[l] , i = l - 1 , j = r + 1;
    while (i < j) {
        comps++;
        do i++; while (arr[i] <= pivot);
        do j--; while (arr[j] > pivot);
        if (i < j) swap(&arr[i], &arr[j]);
    }

    swap(&arr[l] , &arr[j]);
    return j;

}

void quicksort(int *arr, int l, int r , int pivotType) {
    if (l < r) {
        int pivot = partition(arr, l, r , pivotType);

        quicksort(arr, l, pivot , pivotType );
        quicksort(arr, pivot + 1, r , pivotType );
    }
}

int main(int argc, char **argv) {
    if (argc > 2) {
        printf("Invalid number of arguments\n");
        return 1;
    }
    srand(time(NULL));
    FILE *fp = fopen(argv[1], "r");
    int n;
    fscanf(fp, "%d", &n);
    int *arr = (int *) malloc(n * sizeof(int));
    for (int i = 0; i < n; i++) {
        fscanf(fp, "%d", &arr[i]);
    }

    printf("Enter PivotType \n1. First Element\n2. Random Element\n3. Median Of Three\n");
    int pivotType;
    scanf("%d", &pivotType);

    quicksort(arr, 0, n - 1, pivotType);

    printf("Sorted Array\n");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    printf("No. of Swaps : %d\n",swaps);
    printf("No. of Comps : %d\n",comps);

    free(arr);

    return 0;
}