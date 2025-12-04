/* lab10_qn1.cpp - Bubble sort demonstration that prints comparisons, swaps,
   and array state after each iteration for educational tracing. */
#include <stdio.h>
#define MAX 10

int list[MAX] = {1, 8, 4, 6, 0, 3, 5, 2, 7, 9};

void display() {
    int i;
    printf("[ ");
    for (i = 0; i < MAX; i++) {
        printf("%d ", list[i]);
    }
    printf("]\n");
}

void bubbleSort() {
    int temp, i, j;

    for (i = 0; i < MAX - 1; i++) {
        printf("Iteration %d:\n", i + 1);
        for (j = 0; j < MAX - 1 - i; j++) {
            printf(" Items compared: [ %d, %d ] ", list[j], list[j + 1]);

            if (list[j] > list[j + 1]) {
                temp = list[j];
                list[j] = list[j + 1];
                list[j + 1] = temp;
                printf("=> swapped [%d, %d]\n", list[j], list[j + 1]);
            } else {
                printf("=> not swapped\n");
            }
        }

        printf("After Iteration %d: ", i + 1);
        display();
        printf("\n");
    }
}

int main() {
    printf("Input Array:\n\t");
    display();
    printf("\n");

    bubbleSort();

    printf("\nSorted Output Array:\n\t");
    display();

    return 0;
}

