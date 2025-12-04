/* lab7_qn1.cpp - Deque (double-ended queue) example with restricted input.
   Supports insert at rear, delete from front and rear, and display. */
//INPUT RESTRICTED
#include <stdio.h>
#include <stdlib.h>

// Node structure
struct node {
    int data;
    struct node* prev;
    struct node* next;
};

struct node* head = NULL;
struct node* tail = NULL;

// Insert at rear (only insertion allowed)
void insertRear(int data) {
    struct node* ptr = (struct node*)malloc(sizeof(struct node));
    ptr->data = data;
    ptr->prev = NULL;
    ptr->next = NULL;

    if (head == NULL) {
        head = tail = ptr;
    } else {
        ptr->prev = tail;
        tail->next = ptr;
        tail = ptr;
    }

    printf("Inserted (rear): %d\n", data);
}

// Delete from front
void deleteFront() {
    if (head == NULL) {
        printf("Underflow\n");
        return;
    }

    struct node* ptr = head;
    printf("Deleted (front): %d\n", head->data);
    head = head->next;

    if (head == NULL) {
        tail = NULL;
    } else {
        head->prev = NULL;
    }

    free(ptr);
}

// Delete from rear
void deleteRear() {
    if (head == NULL) {
        printf("Underflow\n");
        return;
    }

    struct node* ptr = tail;
    printf("Deleted (rear): %d\n", tail->data);
    tail = tail->prev;

    if (tail == NULL) {
        head = NULL;
    } else {
        tail->next = NULL;
    }

    free(ptr);
}

// Display deque
void display() {
    struct node* ptr = head;
    printf("Deque: ");
    while (ptr != NULL) {
        printf("%d ", ptr->data);
        ptr = ptr->next;
    }
    printf("\n");
}

// Main function
int main() {
    insertRear(10);
    insertRear(20);
    insertRear(30);
    display();

    deleteFront();
    deleteRear();
    display();

    return 0;
}

