#include <stdio.h>
#include <stdlib.h>


void merge(int *arr, int l, int m, int r) {
    int n1 = m - l + 1;
    int n2 = r - m;
    int *arr1 = (int *) malloc(n1 * sizeof(int));
    int *arr2 = (int *) malloc(n2 * sizeof(int));
    for (int i = 0; i < n1; i++) arr1[i] = arr[l + i];
    for (int i = 0; i < n2; i++) arr2[i] = arr[m + i + 1];

    int i = 0, j = 0, k = l;
    while (i < n1 && j < n2) {
        if (arr1[i] < arr2[j]) {
            arr[k] = arr1[i];
            i++;
        }
        else {
            arr[k] = arr2[j];
            j++;
        }
        k++;
    }

    while (i < n1) {
        arr[k] = arr1[i];
        i++; k++;
    }

    while (j < n2) {
        arr[k] = arr2[j];
        j++; k++;
    }

    free(arr1);
    free(arr2);

}


void mergeSort(int *arr, int l, int r) {
    if (l < r) {
        int m = l + (r - l) / 2;
        mergeSort(arr, l, m);
        mergeSort(arr, m + 1, r);

        merge(arr, l, m, r);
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


    mergeSort(arr, 0, n - 1);


    printf("Sorted Array\n");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");


    free(arr);

    return 0;
}