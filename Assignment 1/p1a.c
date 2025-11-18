#include <stdio.h>
#include <stdlib.h>

typedef struct{
    int *A;
    int length;
    int capacity;
} Array ;

Array* createArray(int capacity) {
    Array* arr = (Array*)malloc(sizeof(Array));
    arr->A = (int*)malloc(capacity * sizeof(int));
    arr->length = 0;
    arr->capacity = capacity;
    return arr;
}

Array create(Array* arr) {
    arr = createArray(2);
    return *arr;
}

int Length(Array* arr) {
    return arr->length;
}

void PrintArray(Array* arr) {
    for (int i = 0; i < arr->length; i++) {
        printf("%d ", arr->A[i]);
    }
    printf("\n");
}

int Retrive(int i , Array* arr){
    if (i < 0 || i >= arr->length) {
        printf("Index out of bounds\n");
        return -1; 
    }
    return arr->A[i];
}

Array* resize(Array *arr){
    if (Length(arr) == arr->capacity) {
        arr->capacity *= 2;
        arr->A = (int*)realloc(arr->A, arr->capacity * sizeof(int));
    }
    return arr;    
}

void Store(int x, int i , Array* arr) {
    if (i < 0 || i >= arr->length) {
        printf("Index out of bounds\n");
        return; 
    }
    arr->A[i] = x;

    resize(arr);
    
}

void Insert(int x, int i , Array* arr) {
    if (i < 0 || i > arr->length) {
        printf("Index out of bounds\n");
        return; 
    }
    if (arr->length == arr->capacity) {
        printf("Array is full\n");
        return; 
    }
    for (int j = arr->length; j > i; j--) {
        arr->A[j] = arr->A[j - 1];
    }
    arr->A[i] = x;
    arr->length++;
    resize(arr);
}

void Delete(int i , Array* arr) {
    if (i < 0 || i >= arr->length) {
        printf("Index out of bounds\n");
        return; 
    }
    for (int j = i; j < arr->length - 1; j++) {
        arr->A[j] = arr->A[j + 1];
    }
    arr->length--;
}

int Search(int x , Array* arr) {
    for (int i = 0; i < arr->length; i++) {
        if (arr->A[i] == x) {
            return i;
        }
    }
    return -1; 
}

int main() {
    Array arr;
    arr = create(&arr);
    FILE *file = fopen("input.txt", "r");
    int N ;
    fscanf(file, "%d", &N);
    for (int i = 0; i < N; i++) {
        int value;
        fscanf(file, "%d", &value);
        Insert(value, i, &arr);
    }
    printf("%d\n", Length(&arr));
    PrintArray(&arr);
    return 0;
}