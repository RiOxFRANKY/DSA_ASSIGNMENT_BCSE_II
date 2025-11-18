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
    tree->root = (node) malloc(sizeof(struct Node));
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

Btree insert(Btree tree, int data) {
    if (tree->root == NULL) tree->root = createNode(data);
    else if (data < tree->root->data) tree->root->left = insert(tree->root, data);
    else tree->root->right = insert(tree->root, data);
    return tree;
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
    int n = fscanf(fp, "%d", &n);
    for (int i = 0; i < n; i++) {
        int data = fscanf(fp, "%d", &data);
        tree = insert(tree, data);
    }
    clear(tree->root);
    clearTree(tree);
    return 0;

}