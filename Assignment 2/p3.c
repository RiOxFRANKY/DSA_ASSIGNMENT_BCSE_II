#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *left, *right;
} *node;


node createNode(int data) {
    node temp = (node)malloc(sizeof(struct Node));
    temp->data = data;
    temp->left = temp->right = NULL;
    return temp;
}

int search(int inorder[] , int start , int end , int val) {
    for (int i = start; i <= end; i++) if (inorder[i] == val) return i;
    return -1;
}

node buildTree(int inorder[] , int preorder[] ,int start, int end , int* pre) {
    if (start > end) return NULL;

    node new = createNode(preorder[*pre]);
    (*pre)++;

    if (start == end) return new;

    int mid = search(inorder , start , end , new->data);

    new->left = buildTree(inorder , preorder , start , mid - 1, pre);
    new->right = buildTree(inorder , preorder , mid + 1, end , pre);

    return new;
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

void clear(node root) {
    if (root == NULL) return;
    clear(root->left);
    clear(root->right);
    free(root);
}

int main() {
    node root = NULL;
    int n;
    printf("Enter the number of nodes you want to enter: ");
    scanf("%d", &n);
    int preorder[n] , inorder[n];
    printf("Preorder Traversal: \n");
    for (int i = 0; i < n; i++) scanf("%d", &preorder[i]);
    printf("Inorder Traversal: \n");
    for (int i = 0; i < n; i++) scanf("%d", &inorder[i]);
    int pre = 0;
    root = buildTree(inorder , preorder , 0,n - 1, &pre);
    printf("Postorder Traversal: \n");
    postOrder(root);
    printf("\n");
    clear(root);
    return 0;

}