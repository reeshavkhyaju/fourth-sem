/* lab6_qn3.cpp - Doubly linked list implementation with insert/delete at
#   beginning and end, plus forward and backward display functions. */
#include <stdio.h>
#include <stdlib.h>

// Define the structure
struct DNode {
    int data;
    struct DNode* prev;
    struct DNode* next;
};

struct DNode* head = NULL;

// Insert at beginning
void insertAtBeginning(int value) {
    struct DNode* newNode = (struct DNode*)malloc(sizeof(struct DNode));
    newNode->data = value;
    newNode->prev = NULL;
    newNode->next = head;

    if (head != NULL)
        head->prev = newNode;
    head = newNode;
}

// Insert at end
void insertAtEnd(int value) {
    struct DNode* newNode = (struct DNode*)malloc(sizeof(struct DNode));
    newNode->data = value;
    newNode->next = NULL;
    newNode->prev = NULL;

    if (head == NULL) {
        head = newNode;
    } else {
        struct DNode* temp = head;
        while (temp->next)
            temp = temp->next;
        temp->next = newNode;
        newNode->prev = temp;
    }
}

// Delete from beginning
void deleteFromBeginning() {
    if (head == NULL) {
        printf("List is empty.\n");
        return;
    }
    struct DNode* temp = head;
    head = head->next;
    if (head != NULL)
        head->prev = NULL;
    free(temp);
}

// Delete from end
void deleteFromEnd() {
    if (head == NULL) {
        printf("List is empty.\n");
        return;
    }

    struct DNode* temp = head;
    if (temp->next == NULL) {
        free(head);
        head = NULL;
        return;
    }

    while (temp->next != NULL)
        temp = temp->next;

    temp->prev->next = NULL;
    free(temp);
}

// Display forward
void displayForward() {
    struct DNode* temp = head;
    printf("Forward: ");
    while (temp) {
        printf("%d <-> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

// Display backward
void displayBackward() {
    if (head == NULL) {
        printf("Backward: NULL\n");
        return;
    }

    struct DNode* temp = head;
    while (temp->next)
        temp = temp->next;

    printf("Backward: ");
    while (temp) {
        printf("%d <-> ", temp->data);
        temp = temp->prev;
    }
    printf("NULL\n");
}

// Main function
int main() {
    // Insert nodes at beginning and end
    insertAtEnd(10);
    insertAtEnd(20);
    insertAtBeginning(5);
    insertAtEnd(30);
    insertAtBeginning(1);

    printf("After Insertions:\n");
    displayForward();
    displayBackward();

    // Delete from beginning
    printf("\nAfter deleting from beginning:\n");
    deleteFromBeginning();
    displayForward();
    displayBackward();

    // Delete from end
    printf("\nAfter deleting from end:\n");
    deleteFromEnd();
    displayForward();
    displayBackward();

    return 0;
}

