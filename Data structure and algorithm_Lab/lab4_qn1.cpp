/* lab4_qn1.cpp - Simple dynamic linear queue using a dynamically allocated array.
#   Provides enqueue, dequeue, display, peek, count, reversed display and isEmpty. */
#include <stdio.h>
#include <stdlib.h>

int SIZE, counter = 0;
int *queue;
int front = -1, rear = -1;

void enqueue(int value) {
    if (rear == SIZE - 1) {
        printf("Queue is full\n");
    } else {
        rear++;
        if (front == -1) front = 0;
        queue[rear] = value;
        printf("Inserted %d\n", value);
        counter++;
    }
}

void dequeue() {
    if (front == -1 || front > rear) {
        printf("Queue is empty\n");
    } else {
        printf("Deleted: %d\n", queue[front]);
        front++;
        counter--;
        if (front > rear) {
            front = rear = -1; // Reset queue when empty
        }
    }
}

void display() {
    if (front == -1 || front > rear) {
        printf("Queue is empty\n");
    } else {
        printf("Queue: ");
        for (int i = front; i <= rear; i++) {
            printf("%d ", queue[i]);
        }
        printf("\n");
    }
}

void peek() {
    if (front == -1 || front > rear) {
        printf("Queue is empty\n");
    } else {
        printf("Peeked: %d\n", queue[front]);
    }
}

void count() {
    printf("Count: %d\n", counter);
}

void isEmpty() {
    if (front == -1 || front > rear) {
        printf("Queue is empty\n");
    } else {
        printf("Queue is not empty\n");
    }
}

void rev_display() {
    if (front == -1 || front > rear) {
        printf("Queue is empty\n");
    } else {
        printf("Reversed Queue: ");
        for (int i = rear; i >= front; i--) {
            printf("%d ", queue[i]);
        }
        printf("\n");
    }
}

int main() {
    printf("Enter the no of elements: ");
    scanf("%d", &SIZE);
    queue = (int*)malloc(SIZE * sizeof(int));
    
    if (queue == NULL) {
        printf("Memory allocation failed!\n");
        return 1;
    }
    
    enqueue(10);
    enqueue(20);
    enqueue(30);
    
    display();
    dequeue();
    peek();
    count();
    rev_display();
    isEmpty();
    
    free(queue);
    return 0;
}
