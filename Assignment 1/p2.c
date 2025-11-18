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
}

void Store(int x, int i , ListNode* head) {
    ListNode itr = *head;
    if (i < 0 || i >= Length(head)) {
        printf("Index out of bounds\n");
        return; 
    }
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
    ListNode L1, L2 , Union;
    L1 = NULL;
    L2 = NULL;
    Union = NULL;
    int n1, n2;
    printf("Enter number of elements in first linked list: ");
    scanf("%d", &n1);
    printf("Enter elements of first linked list:\n");
    for (int i = 0; i < n1; i++) {
        int val;
        scanf("%d", &val);
        Insert(val, i, &L1);
    }
    printf("Enter number of elements in second linked list: ");
    scanf("%d", &n2);
    printf("Enter elements of second linked list:\n");
    for (int i = 0; i < n2; i++) {
        int val;
        scanf("%d", &val);
        Insert(val, i, &L2);
    }

    while (L1 != NULL && L2 != NULL)
    {
        if (L1->data < L2->data)
        {
            Insert(L1->data, Length(&Union), &Union);
            L1 = L1->next;
        }
        else if (L1->data > L2->data)
        {
            Insert(L2->data, Length(&Union), &Union);
            L2 = L2->next;
        }
        else
        {
            Insert(L1->data, Length(&Union), &Union);
            L1 = L1->next;
            L2 = L2->next;
        }    
    }

    while (L1 != NULL)
    {
        Insert(L1->data, Length(&Union), &Union);
        L1 = L1->next;
    }

    while (L2 != NULL)
    {
        Insert(L2->data, Length(&Union), &Union);
        L2 = L2->next;
    }

    printf("Union of the two linked lists is:\n");
    PrintList(&Union);
    
    return 0;
}