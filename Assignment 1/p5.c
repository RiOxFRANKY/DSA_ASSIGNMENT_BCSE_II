#include <stdio.h>
#include <stdlib.h>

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
            push(atoi(str[i]), &top);
        }

        else
        {
            int b = peek(top);
            pop(&top);
            int a = peek(top);
            pop(&top);
            int res;
            switch (str[i][0])
            {
            case '+':
                res = a + b;
                break;
            case '-':
                res = a - b;
                break;
            case '*':
                res = a * b;
                break;
            case '/':
                res = a / b;
                break;
            default:
                printf("Invalid operator\n");
                return -1;
            }
            push(res, &top);
        }
        
    }

    printf("Result: %d\n", peek(top));

    free(str);
    while (top != NULL) pop(&top);
    

    return 0;
}