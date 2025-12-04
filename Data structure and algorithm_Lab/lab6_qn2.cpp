/* lab6_qn2.cpp - Singly linked list operations: insert at end/beginning/position,
#   delete at beginning/end/position, and display. */
#include <stdio.h>
#include <stdlib.h>

// Define node structure
struct Node {
    int data;
    struct Node* next;
};

struct Node* head = NULL;

// Insert at end
void insertAtEnd(int value) {
    struct Node* newNode = (struct Node*) malloc(sizeof(struct Node));
    newNode->data = value;
    newNode->next = NULL;

    if (head == NULL) {
        head = newNode;
    } else {
        struct Node* temp = head;
        while (temp->next)
            temp = temp->next;
        temp->next = newNode;
    }
}

// Insert at beginning
void insertAtBeginning(int value) {
    struct Node* newNode = (struct Node*) malloc(sizeof(struct Node));
    newNode->data = value;
    newNode->next = head;
    head = newNode;
}

// Insert at specific position
void insertAtPosition(int pos, int value) {
    if (pos == 0) {
        insertAtBeginning(value);
        return;
    }

    struct Node* temp = head;
    for (int i = 0; i < pos - 1 && temp != NULL; i++) {
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("Invalid position!\n");
        return;
    }

    struct Node* newNode = (struct Node*) malloc(sizeof(struct Node));
    newNode->data = value;
    newNode->next = temp->next;
    temp->next = newNode;
}

// Delete at beginning
void deleteAtBeginning() {
    if (head == NULL) {
        printf("List is empty\n");
        return;
    }
    struct Node* temp = head;
    head = head->next;
    free(temp);
}

// Delete at end
void deleteAtEnd() {
    if (head == NULL) {
        printf("List is empty\n");
        return;
    }
    if (head->next == NULL) {
        free(head);
        head = NULL;
        return;
    }
    struct Node* temp = head;
    while (temp->next->next != NULL) {
        temp = temp->next;
    }
    free(temp->next);
    temp->next = NULL;
}

// Delete at specific position
void deleteAtPosition(int pos) {
    if (head == NULL) {
        printf("List is empty\n");
        return;
    }
    if (pos == 0) {
        deleteAtBeginning();
        return;
    }

    struct Node* temp = head;
    for (int i = 0; i < pos - 1 && temp->next != NULL; i++) {
        temp = temp->next;
    }

    if (temp->next == NULL) {
        printf("Invalid position!\n");
        return;
    }

    struct Node* toDelete = temp->next;
    temp->next = toDelete->next;
    free(toDelete);
}

// Display list
void displayList() {
    struct Node* temp = head;
    printf("Singly Linked List: ");
    while (temp) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

// Main
int main() {
    // Create list with 5 elements
    insertAtEnd(10);
    insertAtEnd(20);
    insertAtEnd(30);
    insertAtEnd(40);
    insertAtEnd(50);
    printf("Initial list with 5 elements:\n");
    displayList();

    // Insert at beginning
    printf("\nInsert 5 at beginning:\n");
    insertAtBeginning(5);
    displayList();

    // Insert at position 3
    printf("\nInsert 25 at position 3:\n");
    insertAtPosition(3, 25);
    displayList();

    // Insert at end
    printf("\nInsert 60 at end:\n");
    insertAtEnd(60);
    displayList();

    // Delete at beginning
    printf("\nDelete at beginning:\n");
    deleteAtBeginning();
    displayList();

    // Delete at position 4
    printf("\nDelete at position 4:\n");
    deleteAtPosition(4);
    displayList();

    // Delete at end
    printf("\nDelete at end:\n");
    deleteAtEnd();
    displayList();

    return 0;
}

