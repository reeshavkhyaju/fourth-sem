/* lab8_qn2.cpp - Interactive binary tree builder with traversal functions.
#   Lets user build a tree, then prints inorder, preorder, postorder, node count and height. */
#include <stdio.h>
#include <stdlib.h>

// Node structure
struct Node {
    int data;
    struct Node* left;
    struct Node* right;
};

// Create new node
struct Node* createNode(int value) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = value;
    newNode->left = newNode->right = NULL;
    return newNode;
}

// Task 1: Build tree from user input
struct Node* buildTree() {
    int value;
    printf("Enter node value (-1 for no node): ");
    scanf("%d", &value);

    if (value == -1)
        return NULL;

    struct Node* node = createNode(value);

    char choice;
    printf("Add left child of %d? (y/n): ", value);
    scanf(" %c", &choice);
    if (choice == 'y' || choice == 'Y')
        node->left = buildTree();

    printf("Add right child of %d? (y/n): ", value);
    scanf(" %c", &choice);
    if (choice == 'y' || choice == 'Y')
        node->right = buildTree();

    return node;
}

// Inorder traversal
void inorder(struct Node* root) {
    if (root == NULL) return;
    inorder(root->left);
    printf("%d ", root->data);
    inorder(root->right);
}

// Preorder traversal
void preorder(struct Node* root) {
    if (root == NULL) return;
    printf("%d ", root->data);
    preorder(root->left);
    preorder(root->right);
}

// Postorder traversal
void postorder(struct Node* root) {
    if (root == NULL) return;
    postorder(root->left);
    postorder(root->right);
    printf("%d ", root->data);
}

// Task 2: Count number of nodes
int countNodes(struct Node* root) {
    if (root == NULL) return 0;
    return 1 + countNodes(root->left) + countNodes(root->right);
}

// Task 3: Compute height of tree
int height(struct Node* root) {
    if (root == NULL) return 0;
    int leftHeight = height(root->left);
    int rightHeight = height(root->right);
    return 1 + (leftHeight > rightHeight ? leftHeight : rightHeight);
}

// Main function
int main() {
    struct Node* root = buildTree();

    printf("\nInorder traversal: ");
    inorder(root);

    printf("\nPreorder traversal: ");
    preorder(root);

    printf("\nPostorder traversal: ");
    postorder(root);

    printf("\n\nNumber of nodes: %d", countNodes(root));
    printf("\nHeight of tree: %d\n", height(root));

    return 0;
}

