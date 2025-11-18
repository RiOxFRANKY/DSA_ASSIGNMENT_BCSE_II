#include <stdio.h>
#include <stdlib.h>
#define MALLOC() (ListNode)malloc(sizeof(struct Node))

typedef struct Node {
    int data;
    struct Node* next;
} *ListNode ;

ListNode createNode(int data) {
    ListNode newNode = MALLOC();
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

ListNode create(ListNode head) {
    head = NULL;
    return head;
}

int Length(ListNode *head) {
    int length = 0;
    ListNode current = *head;
    while (current != NULL) {
        length++;
        current = current->next;
    }
    return length;
}

void PrintList(ListNode *head) {
    ListNode current = *head;
    while (current != NULL) {
        printf("%d -> ", current->data);
        current = current->next;
    }
    printf("NULL\n");
}

int Retrive(int i , ListNode* head){
    ListNode itr = *head;
    if (i < 0 || i >= Length(head)) {
        printf("Index out of bounds\n");
        return -1; 
    }
    
    for (int j = 0; j < i; j++) {
        itr = itr->next;
    }

    return itr->data;
    
}


void Store(int x, int i , ListNode* head) {
    ListNode itr = *head;
    if (i < 0 || i >= Length(head)) {
        printf("Index out of bounds\n");
        return; 
    }
    
    for (int j = 0; j < i; j++) {
        itr = itr->next;
    }

    itr->data = x;
}

void Insert(int x, int i , ListNode* head) {
    ListNode newNode = createNode(x);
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
    
    ListNode itr = *head;
    for (int j = 0; j < i - 1; j++) {
        itr = itr->next;
    }

    newNode->next = itr->next;
    itr->next = newNode;
}

void Delete(int i , ListNode* head) {
    if (i < 0 || i >= Length(head)) {
        printf("Index out of bounds\n");
        return; 
    }
    
    ListNode toDelete;
    if (i == 0) {
        toDelete = *head;
        *head = (*head)->next;
        free(toDelete);
        return;
    }
    
    ListNode itr = *head;
    for (int j = 0; j < i - 1; j++) {
        itr = itr->next;
    }

    toDelete = itr->next;
    itr->next = toDelete->next;
    free(toDelete);
}

int Search(int x , ListNode* head) {
    ListNode itr = *head;
    int index = 0;
    while (itr != NULL) {
        if (itr->data == x) {
            return index;
        }
        itr = itr->next;
        index++;
    }
    return -1; 
}

int main() {
    ListNode LL;
    LL = create(LL);
    FILE *file = fopen("input.txt", "r");
    int N ;
    fscanf(file, "%d", &N);
    for (int i = 0; i < N; i++) {
        int value;
        fscanf(file, "%d", &value);
        Insert(value, i, &LL);
    }
    fclose(file);
    printf("%d\n", Length(&LL));
    PrintList(&LL);
    return 0;
}