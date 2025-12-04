/* lab5_qn2.cpp - Queue implementation using a linked list (enqueue, dequeue, display).
   Demonstrates basic queue operations in main. */
#include <stdio.h>
#include <stdlib.h>

// Define a Node
struct Node {
    int data;
    struct Node* next;
};

// Front and Rear pointers for the queue
struct Node* front = NULL;
struct Node* rear = NULL;

// Function to enqueue an element
void enqueue(int data) {
    struct Node* ptr = (struct Node*) malloc(sizeof(struct Node));
    ptr->data = data;
    ptr->next = NULL;

    if (front == NULL) {
        front = rear = ptr;
    } else {
        rear->next = ptr;
        rear = ptr;
    }
}

// Function to dequeue an element
void dequeue() {
    if (front == NULL) {
        printf("Queue underflow!\n");
        return;
    }

    struct Node* temp = front;
    int item = temp->data;
    front = front->next;

    // If the queue becomes empty after dequeue
    if (front == NULL) {
        rear = NULL;
    }

    free(temp);
    printf("Dequeued: %d\n", item);
}

// Function to display the queue
void display() {
    struct Node* temp = front;
    if (temp == NULL) {
        printf("Queue is empty\n");
        return;
    }

    printf("Queue elements: ");
    while (temp != NULL) {
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");
}

// Main function
int main() {
    enqueue(10);
    enqueue(20);
    enqueue(30);
    display();      // Should print: Queue elements: 10 20 30
    dequeue();      // Should print: Dequeued: 10
    display();      // Should print: Queue elements: 20 30
    return 0;
}

