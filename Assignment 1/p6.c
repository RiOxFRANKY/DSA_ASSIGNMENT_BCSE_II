#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    char* val ; 
    struct Node* next;
} *Stack;

Stack createNode(char* val) {
    Stack newNode = (Stack)malloc(sizeof(struct Node));
    newNode->val = val;
    newNode->next = NULL;
    return newNode;
}

void push(char* val , Stack* top) {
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

char* peek(Stack top) {
    if (top == NULL) {
        printf("Stack is empty\n");
        return NULL; 
    }
    return top->val;
}

void printStack(Stack top) {
    Stack current = top;
    while (current != NULL) {
        printf("%s ", current->val);
        current = current->next;
    }
    printf("\n");
}

int main(){

    int n ;
    printf("Enter number of terms: ");
    scanf("%d", &n);
    char** str = (char**)malloc(n * sizeof(char*));
    printf("Enter the terms in postfix expression: \n");
    for(int i = 0 ; i < n ; i++){
        str[i] = (char*)malloc(1 * sizeof(char));
        scanf("%s", str[i]);
    }

    Stack top = NULL;

    for (int i = 0; i < n; i++)
    {
        if (str[i][0] != '+' && str[i][0] != '-' && str[i][0] != '*' && str[i][0] != '/')
        {
            push(str[i], &top);
        }

        else
        {
            char* val2 = peek(top);
            pop(&top);
            char* val1 = peek(top);
            pop(&top);
            char* newVal = (char*)malloc((15) * sizeof(char));
            sprintf(newVal, "(%s %c %s)", val1, str[i][0], val2);
            push(newVal, &top);
        }
        
    }

    printf("Result: %s\n", peek(top));

    free(str);
    while (top != NULL) pop(&top);
    

    return 0;
}