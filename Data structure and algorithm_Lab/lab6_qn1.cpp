/* lab6_qn1.cpp - Array-based list demonstration with insert, delete and display
#   operations. Shows insert at beginning/end/position and deletion examples. */
#include <stdio.h>

#define SIZE 100
int list[SIZE];
int n = 0;  // current size of the list

void insert(int pos, int value) {
    if (pos < 0 || pos > n || n == SIZE) {
        printf("Invalid position or overflow.\n");
        return;
    }
    for (int i = n; i > pos; i--) {
        list[i] = list[i - 1];
    }
    list[pos] = value;
    n++;
}

void deleteAt(int pos) {
    if (pos < 0 || pos >= n) {
        printf("Invalid position.\n");
        return;
    }
    for (int i = pos; i < n - 1; i++) {
        list[i] = list[i + 1];
    }
    n--;
}

void display() {
    printf("List: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", list[i]);
    }
    printf("\n");
}

int main() {
    printf("Initial empty list:\n");
    display();

    // Insert at beginning
    printf("\nInsert 10 at beginning (position 0):\n");
    insert(0, 10);
    display();

    // Insert at end
    printf("\nInsert 30 at end (position %d):\n", n);
    insert(n, 30);
    display();

    // Insert at specific position
    printf("\nInsert 20 at position 1:\n");
    insert(1, 20);
    display();

    // Delete at beginning
    printf("\nDelete at beginning (position 0):\n");
    deleteAt(0);
    display();

    // Delete at end
    printf("\nDelete at end (position %d):\n", n - 1);
    deleteAt(n - 1);
    display();

    // Delete at specific position
    printf("\nDelete at position 0:\n");
    deleteAt(0);
    display();

    return 0;
}

