/* lab8_qn1.cpp - Binary tree creation and traversal examples.
   Demonstrates inorder, preorder, and postorder traversals on a sample tree. */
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

// Main program
int main() {
	// Creating a sample tree
	struct Node* root = createNode(1);
	root->left = createNode(2);
	root->right = createNode(3);
	root->left->left = createNode(4);
	root->left->right = createNode(5);
	printf("\nInorder traversal: ");
	inorder(root);
	printf("\nPreorder traversal: ");
	preorder(root);
	printf("\nPostorder traversal: ");
	postorder(root);
	printf("\n");
	return 0;
}
