/* lab10_qn.cpp - Menu-driven suite demonstrating various sorting and searching
    algorithms (bubble, insertion, merge, quick, shell, selection, linear, binary). */
#include <stdio.h>
#define MAX 10

int arr[MAX] = {1, 8, 4, 6, 0, 3, 5, 2, 7, 9};

void display(int a[], int n) {
    for (int i = 0; i < n; i++)
        printf("%d ", a[i]);
    printf("\n");
}
//Bubble sort
void bubbleSort(int a[], int n) {
    int temp;
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - 1 - i; j++)
            if (a[j] > a[j + 1]) {
                temp = a[j]; a[j] = a[j + 1]; a[j + 1] = temp;
            }
}
//Insertion sort
void insertionSort(int a[], int n) {
    for (int i = 1; i < n; i++) {
        int key = a[i], j = i - 1;
        while (j >= 0 && a[j] > key) {
            a[j + 1] = a[j];
            j--;
        }
        a[j + 1] = key;
    }
}

// Merge Sort with inline merge
void mergeSort(int a[], int low, int high) {
    if (low < high) {
        int mid = (low + high) / 2;
        mergeSort(a, low, mid);
        mergeSort(a, mid + 1, high);

        int i = low, j = mid + 1, k = 0;
        int temp[high - low + 1];
        while (i <= mid && j <= high)
            temp[k++] = (a[i] < a[j]) ? a[i++] : a[j++];
        while (i <= mid) temp[k++] = a[i++];
        while (j <= high) temp[k++] = a[j++];
        for (i = low, k = 0; i <= high; i++, k++)
            a[i] = temp[k];
    }
}

// Quick Sort concise
void quickSort(int a[], int low, int high) {
    if (low < high) {
        int pivot = a[high], i = low - 1, temp;
        for (int j = low; j < high; j++) {
            if (a[j] <= pivot) {
                i++;
                temp = a[i]; a[i] = a[j]; a[j] = temp;
            }
        }
        temp = a[i+1]; a[i+1] = a[high]; a[high] = temp;
        int pi = i + 1;
        quickSort(a, low, pi - 1);
        quickSort(a, pi + 1, high);
    }
}

// Shell Sort concise
void shellSort(int a[], int n) {
    for (int gap = n/2; gap > 0; gap /= 2) {
        for (int i = gap; i < n; i++) {
            int temp = a[i], j;
            for (j = i; j >= gap && a[j-gap] > temp; j -= gap)
                a[j] = a[j-gap];
            a[j] = temp;
        }
    }
}

// Selection Sort concise
void selectionSort(int a[], int n) {
    int min_idx, temp;
    for (int i = 0; i < n-1; i++) {
        min_idx = i;
        for (int j = i+1; j < n; j++)
            if (a[j] < a[min_idx]) min_idx = j;
        temp = a[min_idx]; a[min_idx] = a[i]; a[i] = temp;
    }
}
//Linear search
int linearSearch(int a[], int n, int key) {
    for (int i = 0; i < n; i++)
        if (a[i] == key) return i;
    return -1;
}
//binary search
int binarySearch(int a[], int n, int key) {
    int low = 0, high = n - 1, mid;
    while (low <= high) {
        mid = (low + high) / 2;
        if (a[mid] == key) return mid;
        else if (a[mid] < key) low = mid + 1;
        else high = mid - 1;
    }
    return -1;
}

int main() {
    int choice, key, result;
    int a[MAX];

    do {
        printf("\n====== MENU ======\n");
        printf("1. Bubble Sort\n");
        printf("2. Insertion Sort\n");
        printf("3. Merge Sort\n");
        printf("4. Quick Sort\n");
        printf("5. Shell Sort\n");
        printf("6. Selection Sort\n");
        printf("7. Linear Search\n");
        printf("8. Binary Search\n");
        printf("9. Display Array\n");
        printf("0. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        for (int i = 0; i < MAX; i++) a[i] = arr[i]; // copy original

        switch (choice) {
            case 1:
                printf("Original array: "); display(a, MAX);
                bubbleSort(a, MAX);
                printf("Sorted (Bubble): "); display(a, MAX);
                break;

            case 2:
                printf("Original array: "); display(a, MAX);
                insertionSort(a, MAX);
                printf("Sorted (Insertion): "); display(a, MAX);
                break;

            case 3:
                printf("Original array: "); display(a, MAX);
                mergeSort(a, 0, MAX-1);
                printf("Sorted (Merge): "); display(a, MAX);
                break;

            case 4:
                printf("Original array: "); display(a, MAX);
                quickSort(a, 0, MAX-1);
                printf("Sorted (Quick): "); display(a, MAX);
                break;

            case 5:
                printf("Original array: "); display(a, MAX);
                shellSort(a, MAX);
                printf("Sorted (Shell): "); display(a, MAX);
                break;

            case 6:
                printf("Original array: "); display(a, MAX);
                selectionSort(a, MAX);
                printf("Sorted (Selection): "); display(a, MAX);
                break;

            case 7:
                printf("Enter element to search (Linear): ");
                scanf("%d", &key);
                result = linearSearch(a, MAX, key);
                if (result != -1)
                    printf("Found at index %d.\n", result);
                else
                    printf("Not found.\n");
                break;

            case 8:
                insertionSort(a, MAX); // binary search needs sorted
                printf("Sorted array (for Binary Search): "); display(a, MAX);
                printf("Enter element to search (Binary): ");
                scanf("%d", &key);
                result = binarySearch(a, MAX, key);
                if (result != -1)
                    printf("Found at index %d.\n", result);
                else
                    printf("Not found.\n");
                break;

            case 9:
                printf("Original array: "); display(arr, MAX);
                break;

            case 0:
                printf("Exiting.\n");
                break;

            default:
                printf("Invalid choice.\n");
        }

    } while (choice != 0);

    return 0;
}
