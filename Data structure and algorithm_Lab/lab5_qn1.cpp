/* lab5_qn1.cpp - Stack implementation using a linked list (push, pop, peek, display).
   Demonstrates pushing and popping values in main. */
#include <stdio.h>
#include <stdlib.h>
// Define structure for a node
struct Node {
	int data;
	struct Node* next;
};
// Global top pointer
struct Node* top = NULL;
// Push operation
void push(int value) {
	struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
	if (newNode == NULL) {
		printf("Stack Overflow\n");
		return;
	}
	newNode->data = value;
	newNode->next = top;
	top = newNode;
	printf("%d pushed to stack.\n", value);
}
// Pop operation
void pop() {
	if (top == NULL) {
		printf("Stack Underflow\n");
		return;
	}
	struct Node* temp = top;
	printf("%d popped from stack.\n", top->data);
	top = top->next;
	free(temp);
}

// Peek operation
void peek() {
	if (top == NULL)
		printf("Stack is empty.\n");
	else
		printf("Top element: %d\n", top->data);
}
// Display operation
void display() {
	struct Node* temp = top;
	if (top == NULL) {
		printf("Stack is empty.\n");
		return;
	}
	printf("Stack elements: ");
	while (temp != NULL) {
		printf("%d ", temp->data);
		temp = temp->next;
	}
	printf("\n");
}
// Main function with sample usage
int main() {
	push(10);
	push(20);
	push(30);
	display(); // Output: 30 20 10
	pop(); // Output: 30 popped
	peek(); // Output: 20
	display(); // Output: 20 10
	return 0;
}
