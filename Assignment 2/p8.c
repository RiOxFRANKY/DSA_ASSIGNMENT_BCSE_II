#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *left, *right;
} *node;

typedef struct binarytree {
    node root;
} *Btree;

Btree createTree() {
    Btree tree;
    tree = (Btree) malloc(sizeof(struct binarytree));
    tree->root = NULL;
    return tree;
}

node createNode(int data) {
    node temp = (node) malloc(sizeof(struct Node));
    temp->data = data;
    temp->left = NULL;
    temp->right = NULL;
    return temp;
}

node insert(node root, int data) {
    if (root == NULL) return createNode(data);
    if (data < root->data) root->left = insert(root->left, data);
    else root->right = insert(root->right, data);
    return root;
}

void preOrder(node root) {
    if (root == NULL) return;
    printf("%d ", root->data);
    preOrder(root->left);
    preOrder(root->right);
}

void inOrder(node root) {
    if (root == NULL) return;
    inOrder(root->left);
    printf("%d ", root->data);
    inOrder(root->right);
}

void postOrder(node root) {
    if (root == NULL) return;
    postOrder(root->left);
    postOrder(root->right);
    printf("%d ", root->data);
}

void inOrderDesc(node root) {
    if (root == NULL) return;
    inOrderDesc(root->right);
    printf("%d ", root->data);
    inOrderDesc(root->left);
}

void clear(node root) {
    if (root == NULL) return;
    clear(root->left);
    clear(root->right);
    free(root);
}

void clearTree(Btree tree) {
    free(tree);
}

int main(int argc, char const *argv[]) {
    if (argc != 2) printf("Wrong number of arguments\n");
    FILE *fp = fopen(argv[1], "r");
    Btree tree = createTree();
    int n ;
    fscanf(fp, "%d", &n);
    for (int i = 0; i < n; i++) {
        int data;
        fscanf(fp, "%d", &data);
        tree->root = insert(tree->root, data);
    }

    printf("Descending order\n");
    inOrderDesc(tree->root);
    printf("\n");

    clear(tree->root);
    clearTree(tree);
    return 0;

}