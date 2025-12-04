/* lab10_qn3.cpp - Merge sort implementation that prints divide and merge
#   steps for each recursive call (trace of the algorithm). */
#include <stdio.h>
#include <conio.h>

#define MAX 10

int ct_merge = 1;
int ct_divide = 1;

int a[MAX] = {1, 8, 4, 6, 0, 3, 5, 2, 7, 9};
int b[MAX];

void display() {
    int i;
    printf("[ ");
    for (i = 0; i < MAX; i++) {
        printf("%d ", a[i]);
    }
    printf("]\n");
}

void merging(int low, int mid, int high) {
    int l1 = low, l2 = mid + 1, i = low;

    while (l1 <= mid && l2 <= high) {
        if (a[l1] <= a[l2])
            b[i++] = a[l1++];
        else
            b[i++] = a[l2++];
    }

    while (l1 <= mid)
        b[i++] = a[l1++];

    while (l2 <= high)
        b[i++] = a[l2++];

    printf("\nMerge %d: ", ct_merge++);
    for (i = low; i <= high; i++) {
        a[i] = b[i];
        printf("%d ", a[i]);
    }
    printf("\n");
}

void sort(int low, int high) {
    int mid, i;

    printf("\nDivide %d: ", ct_divide++);
    for (i = low; i <= high; i++)
        printf("%d ", a[i]);
    printf("\n");

    if (low < high) {
        mid = (low + high) / 2;
        sort(low, mid);
        sort(mid + 1, high);
        merging(low, mid, high);
    }
}

int main() {
//    clrscr();

    printf("\nList before sorting:\n");
    display();

    sort(0, MAX - 1);

    printf("\nList after sorting:\n");
    display();

    getch();
}

