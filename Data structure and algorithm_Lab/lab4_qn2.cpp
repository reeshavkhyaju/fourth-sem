/* lab4_qn2.cpp - Circular queue implementation using a dynamically allocated array.
#   Supports enqueue, dequeue, display, peek, isEmpty and reverse display. */
#include <stdio.h>
#include <stdlib.h>

int *queue;                // Dynamic queue array
int front = -1;           // Front index
int rear = -1;            // Rear index
int size;                 // Dynamic queue size

// Function to add element to the queue
void enqueue(int value) {
    if ((rear + 1) % size == front) {
        printf("Queue is full!\n");
        return;
    }
    
    if (front == -1) {
        front = rear = 0;
    } else {
        rear = (rear + 1) % size;
    }
    
    queue[rear] = value;
    printf("Inserted: %d\n", value);
}

// Function to remove element from the front
void dequeue() {
    if (front == -1) {
        printf("Queue is empty!\n");
        return;
    }
    
    printf("Deleted: %d\n", queue[front]);
    
    if (front == rear) {
        front = rear = -1;
    } else {
        front = (front + 1) % size;
    }
}

// Function to display queue contents
void display() {
    if (front == -1) {
        printf("Queue is empty!\n");
        return;
    }
    
    printf("Queue: ");
    int i = front;
    while (1) {
        printf("%d ", queue[i]);
        if (i == rear) {
            break;
        }
        i = (i + 1) % size;
    }
    printf("\n");
}

// Function to peek at the front element
void peek() {
    if (front == -1) {
        printf("Queue is empty!\n");
        return;
    }
    printf("Peeked: %d\n", queue[front]);
}

// Function to check if the queue is empty
void isEmpty() {
    if (front == -1) {
        printf("Queue is empty!\n");
    } else {
        printf("Queue is not empty!\n");
    }
}

// Function to display queue in reverse order
void rev_display() {
    if (front == -1) {
        printf("Queue is empty!\n");
        return;
    }
    
    printf("Reversed Queue: ");
    int i = rear;
    while (1) {
        printf("%d ", queue[i]);
        if (i == front) {
            break;
        }
        i = (i - 1 + size) % size; // Move backward in circular manner
    }
    printf("\n");
}

int main() {
    // Get queue size from user
    printf("Enter the no. of Elements: ");
    scanf("%d", &size);
    
    // Allocate memory for queue
    queue = (int *)malloc(size * sizeof(int));
    if (queue == NULL) {
        printf("Memory allocation failed!\n");
        return 1;
    }
    
    // Perform queue operations
    enqueue(10);
    enqueue(20);
    enqueue(30);
    enqueue(40);
    display();
    dequeue();
    enqueue(50);
    peek();
    rev_display();
    isEmpty();
    
    free(queue); // Free allocated memory
    return 0;
}
