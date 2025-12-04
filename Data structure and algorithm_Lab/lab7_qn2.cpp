/* lab7_qn2.cpp - Deque implementation supporting insert at front and rear,
   delete from front, and display. Includes small demo in main. */
//OUTPUT RESTRICTED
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

// Insert at front
void insertFront(int data) {
    struct node* ptr = (struct node*)malloc(sizeof(struct node));
    ptr->data = data;
    ptr->prev = NULL;
    ptr->next = head;

    if (head == NULL) {
        head = tail = ptr;
    } else {
        head->prev = ptr;
        head = ptr;
    }

    printf("Inserted (front): %d\n", data);
}

// Insert at rear
void insertRear(int data) {
    struct node* ptr = (struct node*)malloc(sizeof(struct node));
    ptr->data = data;
    ptr->next = NULL;
    ptr->prev = tail;

    if (tail == NULL) {
        head = tail = ptr;
    } else {
        tail->next = ptr;
        tail = ptr;
    }

    printf("Inserted (rear): %d\n", data);
}

// Delete from front (only allowed deletion)
void deleteFront() {
    if (head == NULL) {
        printf("Underflow\n");
        return;
    }

    struct node* ptr = head;
    printf("Deleted (front): %d\n", ptr->data);
    head = head->next;

    if (head == NULL) {
        tail = NULL;
    } else {
        head->prev = NULL;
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

    insertFront(40);
    display();
    deleteFront();
    display();

    return 0;
}

