/* lab5_qn3.cpp - Polynomial representation and addition using linked lists.
   Functions to create polynomials, add them, and display the result. */
#include <stdio.h>
#include <stdlib.h>

struct Node {
    int coeff;
    int exp;
    struct Node* next;
};

// Function to create a polynomial
struct Node* createPoly() {
    int n, coeff, exp;
    struct Node *head = NULL, *temp = NULL;

    printf("Enter the number of terms: ");
    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        struct Node* ptr = (struct Node*)malloc(sizeof(struct Node));
        printf("Enter coefficient and exponent of term %d: ", i + 1);
        scanf("%d %d", &coeff, &exp);

        ptr->coeff = coeff;
        ptr->exp = exp;
        ptr->next = NULL;

        if (head == NULL) {
            head = temp = ptr;
        } else {
            temp->next = ptr;
            temp = ptr;
        }
    }
    return head;
}

// Function to add two polynomials
struct Node* addPoly(struct Node* poly1, struct Node* poly2) {
    struct Node *result = NULL, *temp = NULL;

    while (poly1 && poly2) {
        struct Node* ptr = (struct Node*)malloc(sizeof(struct Node));
        ptr->next = NULL;

        if (poly1->exp == poly2->exp) {
            ptr->coeff = poly1->coeff + poly2->coeff;
            ptr->exp = poly1->exp;
            poly1 = poly1->next;
            poly2 = poly2->next;
        } else if (poly1->exp > poly2->exp) {
            ptr->coeff = poly1->coeff;
            ptr->exp = poly1->exp;
            poly1 = poly1->next;
        } else {
            ptr->coeff = poly2->coeff;
            ptr->exp = poly2->exp;
            poly2 = poly2->next;
        }

        if (result == NULL) {
            result = temp = ptr;
        } else {
            temp->next = ptr;
            temp = ptr;
        }
    }

    while (poly1) {
        struct Node* ptr = (struct Node*)malloc(sizeof(struct Node));
        ptr->coeff = poly1->coeff;
        ptr->exp = poly1->exp;
        ptr->next = NULL;
        temp->next = ptr;
        temp = ptr;
        poly1 = poly1->next;
    }

    while (poly2) {
        struct Node* ptr = (struct Node*)malloc(sizeof(struct Node));
        ptr->coeff = poly2->coeff;
        ptr->exp = poly2->exp;
        ptr->next = NULL;
        temp->next = ptr;
        temp = ptr;
        poly2 = poly2->next;
    }

    return result;
}

// Function to display a polynomial
void display(struct Node* poly) {
    struct Node* temp = poly;

    while (temp) {
        if (temp->exp == 0)
            printf("%d", temp->coeff);
        else
            printf("%dx^%d", temp->coeff, temp->exp);

        if (temp->next != NULL)
            printf(" + ");
        temp = temp->next;
    }
    printf("\n");
}

// Main function
int main() {
    printf("Create first polynomial:\n");
    struct Node* poly1 = createPoly();

    printf("Create second polynomial:\n");
    struct Node* poly2 = createPoly();

    printf("First Polynomial: ");
    display(poly1);

    printf("Second Polynomial: ");
    display(poly2);

    printf("Result of addition:\n");
    struct Node* result = addPoly(poly1, poly2);
    display(result);

    return 0;
}

