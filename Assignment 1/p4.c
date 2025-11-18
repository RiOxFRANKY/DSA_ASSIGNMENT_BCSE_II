#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MALLOC() (PolyNode)malloc(sizeof(struct Node))

typedef struct Node {
    int coeff;
    int exp;
    struct Node* next;
} *PolyNode ;

PolyNode createNode(int coeff, int exp) {
    PolyNode newNode = MALLOC();
    newNode->coeff = coeff;
    newNode->exp = exp;
    newNode->next = NULL;
    return newNode;
}

int Length(PolyNode *head) {
    int length = 0;
    PolyNode current = *head;
    while (current != NULL) {
        length++;
        current = current->next;
    }
    return length;
}

void PrintList(PolyNode *head) {
    PolyNode current = *head;
    while (current != NULL) {
        if (current->next == NULL) printf("%dx**%d\n", current->coeff, current->exp);
        else printf("%dx**%d + ", current->coeff, current->exp);
        current = current->next;
    }
}

int Retrive(int i , PolyNode* head){
    PolyNode itr = *head;
    if (i < 0 || i >= Length(head)) {
        printf("Index out of bounds\n");
        return -1; 
    }
}

void Store(int x, int i , PolyNode* head) {
    PolyNode itr = *head;
    if (i < 0 || i >= Length(head)) {
        printf("Index out of bounds\n");
        return; 
    }
}

void Insert(int coeff, int exp, int i , PolyNode* head) {
    PolyNode newNode = createNode(coeff, exp);
    if (i < 0 || i > Length(head)) {
        printf("Index out of bounds\n");
        free(newNode);
        return; 
    }
    
    if (i == 0) {
        newNode->next = *head;
        *head = newNode;
        return;
    }
    
    PolyNode itr = *head;
    for (int j = 0; j < i - 1; j++) {
        itr = itr->next;
    }

    newNode->next = itr->next;
    itr->next = newNode;
}

void Delete(int i , PolyNode* head) {
    if (i < 0 || i >= Length(head)) {
        printf("Index out of bounds\n");
        return; 
    }
    
    PolyNode toDelete;
    if (i == 0) {
        toDelete = *head;
        *head = (*head)->next;
        free(toDelete);
        return;
    }
    
    PolyNode itr = *head;
    for (int j = 0; j < i - 1; j++) {
        itr = itr->next;
    }

    toDelete = itr->next;
    itr->next = toDelete->next;
    free(toDelete);
}





int main() {
    PolyNode L1, L2 , L3;
    L1 = NULL;
    L2 = NULL;
    L3 = NULL;
    int n1, n2;
    printf("Enter number of elements in first linked list: ");
    scanf("%d", &n1);
    printf("Enter elements of first linked list:\n");
    for (int i = 0; i < n1; i++) {
        int val , exp;

        scanf("%d", &val);
        scanf("%d", &exp);
        Insert(val, exp, i, &L1);
    }
    printf("Enter number of elements in second linked list: ");
    scanf("%d", &n2);
    printf("Enter elements of second linked list:\n");
    for (int i = 0; i < n2; i++) {
        int val , exp;

        scanf("%d", &val);
        scanf("%d", &exp);
        Insert(val, exp, i, &L2);
    }

    while (L1 != NULL && L2 != NULL)
    {
        if (L1->exp < L2->exp)
        {
            Insert(L2->coeff, L2->exp, Length(&L3), &L3);
            L2 = L2->next;
        }
        else if (L2->exp < L1->exp)
        {
            Insert(L1->coeff, L1->exp, Length(&L3), &L3);
            L1 = L1->next;
        }
        else if (L1->exp == L2->exp)
        {

            if(L1->coeff + L2->coeff != 0) Insert(L1->coeff + L2->coeff, L1->exp, Length(&L3), &L3);
            L1 = L1->next;
            L2 = L2->next;
        }
        
          
    }

    while (L1 != NULL)
    {
        Insert(L1->coeff, L1->exp, Length(&L3), &L3);
        L1 = L1->next;
    }
    
    
    while (L2 != NULL)
    {
        Insert(L2->coeff, L2->exp, Length(&L3), &L3);
        L2 = L2->next;
    }



    printf("Union of the two linked lists is:\n");
    PrintList(&L3);
    
    return 0;
}