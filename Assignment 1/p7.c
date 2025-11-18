#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct Node {
    int val ; 
    struct Node* next;
} *Stack;

Stack createNode(int val) {
    Stack newNode = (Stack)malloc(sizeof(struct Node));
    newNode->val = val;
    newNode->next = NULL;
    return newNode;
}

void push(int val , Stack* top) {
    Stack newNode = createNode(val);
    newNode->next = *top;
    *top = newNode;
}

void pop(Stack* top) {
    if (*top == NULL) {
        printf("Stack underflow\n");
        return;
    }
    Stack temp = *top;
    *top = (*top)->next;
    free(temp);
}

int peek(Stack top) {
    if (top == NULL) {
        printf("Stack is empty\n");
        return -1; 
    }
    return top->val;
}

void printStack(Stack top) {
    Stack current = top;
    while (current != NULL) {
        printf("%d ", current->val);
        current = current->next;
    }
    printf("\n");
}

int main(){

    FILE *f = fopen("input.txt", "r");
    int n;
    fscanf(f, "%d", &n);
    srand(time(NULL));
    
    

    Stack st1 = NULL , st2 = NULL , st3 = NULL;
    for(int i = 0 ; i < n ; i++){
        int val;
        fscanf(f , "%d" , &val);
        int c = rand() % 3 ;
        if(c == 0) push(val , &st1);
        else if(c == 1) push(val , &st2);
        else push(val , &st3);
    }
    fclose(f);
    
    printf("Stack 1: ");
    printStack(st1);
    printf("Stack 2: ");
    printStack(st2);
    printf("Stack 3: ");
    printStack(st3);
    
    

    return 0;
}