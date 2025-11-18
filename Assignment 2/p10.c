#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int val;
    struct Node *left , *right;
    int height;
} *node;

int max(int a, int b) {
    return (a > b) ? a : b;
}

int height(node x) {
    if (x == NULL) return 0;
    return x->height;
}

node createNode(int val) {
    node temp = (node)malloc(sizeof(struct Node));
    temp->val = val;
    temp->left = temp->right = NULL;
    temp->height = 1;
    return temp;
}

int getBalance(node x) {
    if (x == NULL) return 0;
    return height(x->left) - height(x->right);
}

node rightRotate(node y) {
    node x = y->left;
    node t2 = x->right;

    x->right = y;
    y->left = t2;

    y->height = max(height(y->left), height(y->right)) + 1;
    x->height = max(height(x->left), height(x->right)) + 1;

    return x;
}

node leftRotate(node x) {
    node y = x->right;
    node t2 = y->left;

    y->left = x;
    x->right = t2;

    x->height = max(height(x->left), height(x->right)) + 1;
    y->height = max(height(y->left), height(y->right)) + 1;

    return y;
}

node minNode(node root) {
    node itr = root;
    while (itr->left != NULL) itr = itr->left;
    return itr;
}

node insert(node root, int val) {
    if (root == NULL) root = createNode(val);

    else if (val < root->val) root->left = insert(root->left, val);
    else if (val > root->val) root->right = insert(root->right, val);
    else return root;

    root->height = 1 + max(height(root->left), height(root->right));

    int bal = getBalance(root);

    if (bal > 1 && val < root->left->val) return (rightRotate(root));
    if (bal < -1 && val > root->right->val) return (leftRotate(root));
    if (bal > 1 && val > root->left->val) {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }
    if (bal < -1 && val < root->right->val) {
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}

node delete(node root , int val) {
    if (root == NULL) return root;
    else if (val < root->val) {
        root->left = delete(root->left, val);
    }
    else if (val > root->val) {
        root->right = delete(root->right, val);
    }
    else {
        if (root->left == NULL) {
            node temp = root->right;
            free(root);
            return temp;
        }
        if (root->right == NULL) {
            node temp = root->left;
            free(root);
            return temp;
        }

        node temp = minNode(root->right);
        root->val = temp->val;
        root->right = delete(root->right, temp->val);
    }

    root->height = 1 + max(height(root->left), height(root->right));

    int bal = getBalance(root);

    if (bal > 1 && val < root->left->val) return (rightRotate(root));
    if (bal < -1 && val > root->right->val) return (leftRotate(root));
    if (bal > 1 && val > root->left->val) {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }
    if (bal < -1 && val < root->right->val) {
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;

}


void preOrder(node root) {
    if (root == NULL) return;
    printf("%d ", root->val);
    preOrder(root->left);
    preOrder(root->right);
}

void inOrder(node root) {
    if (root == NULL) return;
    inOrder(root->left);
    printf("%d ", root->val);
    inOrder(root->right);
}

void postOrder(node root) {
    if (root == NULL) return;
    postOrder(root->left);
    postOrder(root->right);
    printf("%d ", root->val);
}

void clear(node root) {
    if (root == NULL) return;
    clear(root->left);
    clear(root->right);
    free(root);
}

int main(int argc, char const *argv[]) {
    if (argc > 2) {
        printf("Too many arguments.\n");
        return 1;
    }
    FILE *fp = fopen(argv[1], "r");
    node avlRoot = NULL;
    int n;
    fscanf(fp, "%d", &n);
    for (int i = 0; i < n; i++) {
        int val;
        fscanf(fp, "%d", &val);
        avlRoot = insert(avlRoot, val);
    }

    printf("\nIN-ORDER\n");
    inOrder(avlRoot);

    avlRoot = delete(avlRoot, 11);
    avlRoot = delete(avlRoot, 29);
    avlRoot = delete(avlRoot, 34);
    avlRoot = delete(avlRoot, 19);

    printf("\nIN-ORDER\n");
    inOrder(avlRoot);
    printf("\n");

    clear(avlRoot);
    return 0;
}