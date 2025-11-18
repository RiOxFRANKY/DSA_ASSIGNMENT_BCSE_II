#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct Node {
    int val ; 
    struct Node* next;
} *Queue;

Queue createNode(int val) {
    Queue newNode = (Queue)malloc(sizeof(struct Node));
    newNode->val = val;
    newNode->next = NULL;
    return newNode;
}

void enqueue(int val , Queue* front , Queue* rear) {
    Queue newNode = createNode(val);
    if (*rear == NULL) {
        *front = *rear = newNode;
        return;
    }
    (*rear)->next = newNode;
    *rear = newNode;
}

void dequeue(Queue* front , Queue* rear) {
    if (*front == NULL) {
        printf("Queue underflow\n");
        return;
    }
    Queue temp = *front;
    *front = (*front)->next;
    if (*front == NULL) {
        *rear = NULL;
    }
    free(temp);
}

int peek(Queue front) {
    if (front == NULL) {
        printf("Queue is empty\n");
        return -1; 
    }
    return front->val;
}

int isEmpty(Queue front) {
    return front == NULL;
}

void printQueue(Queue front) {
    Queue current = front;
    while (current != NULL) {
        printf("%d ", current->val);
        current = current->next;
    }
    printf("\n");
}

int main(int argc , char** argv) {
    if (argc < 2) {
        printf("Usage: %s <number_of_elements>\n", argv[0]);
        return 1;
    }
    
    FILE *f = fopen(argv[1], "r");
    srand(time(NULL));
    Queue front = NULL , rear = NULL;
    int n;
    fscanf(f, "%d", &n);
    for(int i = 0 ; i < n ; i++){
        int val;
        fscanf(f , "%d" , &val);
        int c = rand() % 2;
        if(c == 0) enqueue(val , &front , &rear);
        else if(!isEmpty(front)) dequeue(&front , &rear);
    }

    printf("Final Queue: ");
    printQueue(front);  
    
    return 0;
}