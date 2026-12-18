#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *left, *right;
};

struct Node* createNode(int x) {
    struct Node* n = malloc(sizeof(struct Node));
    n->data = x;
    n->left = n->right = NULL;
    return n;
}

struct Node* insert(struct Node* root, int x) {
    if (root == NULL) return createNode(x);
    if (x < root->data) root->left = insert(root->left, x);
    else if (x > root->data) root->right = insert(root->right, x);
    return root;
}

struct Node* search(struct Node* root, int x) {
    if (root == NULL || root->data == x) return root;
    if (x < root->data) return search(root->left, x);
    return search(root->right, x);
}

struct Node* findMin(struct Node* root) {
    while (root->left != NULL) root = root->left;
    return root;
}

struct Node* deleteNode(struct Node* root, int x) {
    if (root == NULL) return NULL;
    if (x < root->data) root->left = deleteNode(root->left, x);
    else if (x > root->data) root->right = deleteNode(root->right, x);
    else {
        if (root->left == NULL) {
            struct Node* t = root->right;
            free(root);
            return t;
        }
        if (root->right == NULL) {
            struct Node* t = root->left;
            free(root);
            return t;
        }
        struct Node* t = findMin(root->right);
        root->data = t->data;
        root->right = deleteNode(root->right, t->data);
    }
    return root;
}

void inorder(struct Node* root) {
    if (root == NULL) return;
    inorder(root->left);
    printf("%d ", root->data);
    inorder(root->right);
}

int main() {
    struct Node* root = NULL;
    int n, i, x, key;

    printf("Enter number of nodes: ");
    scanf("%d", &n);

    printf("Enter node values: ");
    for (i = 0; i < n; i++) {
        scanf("%d", &x);
        root = insert(root, x);
    }

    printf("Inorder Traversal: ");
    inorder(root);

    printf("\nEnter element to search: ");
    scanf("%d", &key);
    if (search(root, key) != NULL)
        printf("%d found in BST\n", key);
    else
        printf("%d not found in BST\n", key);

    printf("Enter element to delete: ");
    scanf("%d", &key);
    root = deleteNode(root, key);

    printf("Inorder after deletion: ");
    inorder(root);
    printf("\n");
    return 0;
}