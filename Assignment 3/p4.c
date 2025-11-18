#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int val;
    struct Node *next;
} *node;

node createNode(int val) {
    node temp = malloc(sizeof(struct Node));
    temp->val = val;
    temp->next = NULL;
    return temp;
}

// ---------------- SEPARATE CHAINING ----------------

node HASH_TABLE[10];

void insertChain(int x) {
    int i = x % 10;
    if (HASH_TABLE[i] == NULL) {
        HASH_TABLE[i] = createNode(x);
    } else {
        node itr = HASH_TABLE[i];
        while (itr->next != NULL)
            itr = itr->next;
        itr->next = createNode(x);
    }
}

// ---------------- LINEAR PROBING ----------------

int Linear[10];

void insertLinear(int x) {
    int idx = x % 10;
    int i = 0;

    while (Linear[(idx + i) % 10] != -1)
        i++;

    Linear[(idx + i) % 10] = x;
}

// ---------------- QUADRATIC PROBING ----------------

int Quadratic[10];

void insertQuadratic(int x) {
    int idx = x % 10;
    int i = 0;

    while (Quadratic[(idx + i * i) % 10] != -1)
        i++;

    Quadratic[(idx + i * i) % 10] = x;
}

// ---------------- DOUBLE HASHING ----------------

int Dhash[10];

void insertDhash(int x) {
    int idx = x % 10;
    int step = 7 - (x % 7);

    int i = 0;
    while (Dhash[(idx + i * step) % 10] != -1)
        i++;

    Dhash[(idx + i * step) % 10] = x;
}

// ---------------- PRINTING ----------------

void printChain(node table[]) {
    for (int i = 0; i < 10; i++) {
        printf("Key %d : ", i);
        node temp = table[i];
        while (temp != NULL) {
            printf("%d -> ", temp->val);
            temp = temp->next;
        }
        printf("NULL\n");
    }
}

void printArray(int table[]) {
    for (int i = 0; i < 10; i++) {
        if (table[i] == -1)
            printf("Key %d : EMPTY\n", i);
        else
            printf("Key %d : %d\n", i, table[i]);
    }
}

// ---------------- CLEAR MEMORY ----------------

void clearChain(node table[]) {
    for (int i = 0; i < 10; i++) {
        node temp = table[i];
        while (temp != NULL) {
            node t = temp;
            temp = temp->next;
            free(t);
        }
        table[i] = NULL;
    }
}

int main(int argc, char *argv[]) {

    if (argc != 2) {
        printf("Usage: %s <inputfile>\n", argv[0]);
        return 1;
    }


    for (int i = 0; i < 10; i++) HASH_TABLE[i] = NULL;
    for (int i = 0; i < 10; i++) Linear[i] = -1;
    for (int i = 0; i < 10; i++) Quadratic[i] = -1;
    for (int i = 0; i < 10; i++) Dhash[i] = -1;

    FILE *fp = fopen(argv[1], "r");
    if (!fp) {
        printf("Error opening file!\n");
        return 1;
    }

    int n;
    fscanf(fp, "%d", &n);

    for (int i = 0; i < n; i++) {
        int val;
        fscanf(fp, "%d", &val);

        insertChain(val);
        insertLinear(val);
        insertQuadratic(val);
        insertDhash(val);
    }

    fclose(fp);

    printf("\nSeparate Chaining:\n");
    printChain(HASH_TABLE);

    printf("\nLinear Probing:\n");
    printArray(Linear);

    printf("\nQuadratic Probing:\n");
    printArray(Quadratic);

    printf("\nDouble Hashing:\n");
    printArray(Dhash);

    clearChain(HASH_TABLE);
    return 0;
}
