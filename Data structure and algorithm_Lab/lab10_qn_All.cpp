/* lab10_qn_All.cpp - Collection of sorting and searching algorithm implementations
    (bubble, insertion, quick, merge, radix, heap, shell, selection, linear, binary)
    and utility functions used by a menu-driven demo. */
#include <stdio.h>
#define MAX 10

int arr[MAX] = {1, 8, 4, 6, 0, 3, 5, 2, 7, 9};

void display(int a[], int n) {
    for (int i = 0; i < n; i++)
        printf("%d ", a[i]);
    printf("\n");
}

// Bubble Sort
void bubbleSort(int a[], int n) {
    int temp;
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - 1 - i; j++)
            if (a[j] > a[j + 1]) {
                temp = a[j];
                a[j] = a[j + 1];
                a[j + 1] = temp;
            }
}

// Insertion Sort
void insertionSort(int a[], int n) {
    int key, j;
    for (int i = 1; i < n; i++) {
        key = a[i];
        j = i - 1;
        while (j >= 0 && a[j] > key) {
            a[j + 1] = a[j];
            j--;
        }
        a[j + 1] = key;
    }
}

// Quick Sort (no helper)
void quickSort(int a[], int low, int high) {
    if (low < high) {
        int pivot = a[high];
        int i = low - 1, temp;

        for (int j = low; j < high; j++) {
            if (a[j] <= pivot) {
                i++;
                temp = a[i];
                a[i] = a[j];
                a[j] = temp;
            }
        }

        temp = a[i + 1];
        a[i + 1] = a[high];
        a[high] = temp;

        int pi = i + 1;

        quickSort(a, low, pi - 1);
        quickSort(a, pi + 1, high);
    }
}

// Merge Sort (all inline)
void mergeSort(int a[], int low, int high) {
    if (low < high) {
        int mid = (low + high) / 2;
        mergeSort(a, low, mid);
        mergeSort(a, mid + 1, high);

        // Inline merge process
        int i = low, j = mid + 1, k = 0;
        int temp[high - low + 1];

        while (i <= mid && j <= high) {
            if (a[i] < a[j])
                temp[k++] = a[i++];
            else
                temp[k++] = a[j++];
        }

        while (i <= mid) temp[k++] = a[i++];
        while (j <= high) temp[k++] = a[j++];

        for (i = low, k = 0; i <= high; i++, k++)
            a[i] = temp[k];
    }
}

// Radix Sort (all inline)
void radixSort(int a[], int n) {
    // Find max
    int max = a[0];
    for (int i = 1; i < n; i++)
        if (a[i] > max) max = a[i];

    // Count sort inline by digit
    for (int exp = 1; max / exp > 0; exp *= 10) {
        int output[n];
        int count[10] = {0};

        for (int i = 0; i < n; i++)
            count[(a[i] / exp) % 10]++;

        for (int i = 1; i < 10; i++)
            count[i] += count[i - 1];

        for (int i = n - 1; i >= 0; i--) {
            output[count[(a[i] / exp) % 10] - 1] = a[i];
            count[(a[i] / exp) % 10]--;
        }

        for (int i = 0; i < n; i++)
            a[i] = output[i];
    }
}

// Heap Sort (no helper)
void heapSort(int a[], int n) {
    int temp;

    // Build heap
    for (int i = n / 2 - 1; i >= 0; i--) {
        int largest = i;
        while (1) {
            int l = 2 * largest + 1;
            int r = 2 * largest + 2;
            int prevLargest = largest;

            if (l < n && a[l] > a[largest])
                largest = l;
            if (r < n && a[r] > a[largest])
                largest = r;

            if (largest != prevLargest) {
                temp = a[largest];
                a[largest] = a[prevLargest];
                a[prevLargest] = temp;
                prevLargest = largest;
            } else break;
        }
    }

    // Extract elements
    for (int i = n - 1; i > 0; i--) {
        temp = a[0];
        a[0] = a[i];
        a[i] = temp;

        int largest = 0, size = i;
        while (1) {
            int l = 2 * largest + 1;
            int r = 2 * largest + 2;
            int prevLargest = largest;

            if (l < size && a[l] > a[largest])
                largest = l;
            if (r < size && a[r] > a[largest])
                largest = r;

            if (largest != prevLargest) {
                temp = a[largest];
                a[largest] = a[prevLargest];
                a[prevLargest] = temp;
                prevLargest = largest;
            } else break;
        }
    }
}

// Shell Sort
void shellSort(int a[], int n) {
    for (int gap = n / 2; gap > 0; gap /= 2) {
        for (int i = gap; i < n; i++) {
            int temp = a[i], j;
            for (j = i; j >= gap && a[j - gap] > temp; j -= gap)
                a[j] = a[j - gap];
            a[j] = temp;
        }
    }
}

// Selection Sort
void selectionSort(int a[], int n) {
    int min_idx, temp;
    for (int i = 0; i < n - 1; i++) {
        min_idx = i;
        for (int j = i + 1; j < n; j++)
            if (a[j] < a[min_idx])
                min_idx = j;
        temp = a[min_idx];
        a[min_idx] = a[i];
        a[i] = temp;
    }
}

// Linear Search
int linearSearch(int a[], int n, int key) {
    for (int i = 0; i < n; i++)
        if (a[i] == key)
            return i;
    return -1;
}

// Binary Search (array must be sorted)
int binarySearch(int a[], int n, int key) {
    int low = 0, high = n - 1, mid;
    while (low <= high) {
        mid = (low + high) / 2;
        if (a[mid] == key)
            return mid;
        else if (a[mid] < key)
            low = mid + 1;
        else
            high = mid - 1;
    }
    return -1;
}

// Copy array inline (simple loop)
void copyArray(int src[], int dest[], int n) {
    for (int i = 0; i < n; i++)
        dest[i] = src[i];
}

int main() {
    int choice, key, result;
    int a[MAX];

    do {
        printf("\n=== Sorting & Searching Menu ===\n");
        printf("1. Bubble Sort\n");
        printf("2. Insertion Sort\n");
        printf("3. Quick Sort\n");
        printf("4. Merge Sort\n");
        printf("5. Radix Sort\n");
        printf("6. Heap Sort\n");
        printf("7. Shell Sort\n");
        printf("8. Selection Sort\n");
        printf("9. Linear Search\n");
        printf("10. Binary Search\n");
        printf("11. Display Original Array\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        // Copy original array before sorting/searching
        copyArray(arr, a, MAX);

        switch (choice) {
            case 1:
                printf("Original Array:\n");
                display(a, MAX);
                bubbleSort(a, MAX);
                printf("Sorted Array (Bubble Sort):\n");
                display(a, MAX);
                break;
            case 2:
                printf("Original Array:\n");
                display(a, MAX);
                insertionSort(a, MAX);
                printf("Sorted Array (Insertion Sort):\n");
                display(a, MAX);
                break;
            case 3:
                printf("Original Array:\n");
                display(a, MAX);
                quickSort(a, 0, MAX - 1);
                printf("Sorted Array (Quick Sort):\n");
                display(a, MAX);
                break;
            case 4:
                printf("Original Array:\n");
                display(a, MAX);
                mergeSort(a, 0, MAX - 1);
                printf("Sorted Array (Merge Sort):\n");
                display(a, MAX);
                break;
            case 5:
                printf("Original Array:\n");
                display(a, MAX);
                radixSort(a, MAX);
                printf("Sorted Array (Radix Sort):\n");
                display(a, MAX);
                break;
            case 6:
                printf("Original Array:\n");
                display(a, MAX);
                heapSort(a, MAX);
                printf("Sorted Array (Heap Sort):\n");
                display(a, MAX);
                break;
            case 7:
                printf("Original Array:\n");
                display(a, MAX);
                shellSort(a, MAX);
                printf("Sorted Array (Shell Sort):\n");
                display(a, MAX);
                break;
            case 8:
                printf("Original Array:\n");
                display(a, MAX);
                selectionSort(a, MAX);
                printf("Sorted Array (Selection Sort):\n");
                display(a, MAX);
                break;
            case 9:
                printf("Enter element to search (Linear Search): ");
                scanf("%d", &key);
                result = linearSearch(a, MAX, key);
                if (result != -1)
                    printf("Element found at index %d.\n", result);
                else
                    printf("Element not found.\n");
                break;
            case 10:
                insertionSort(a, MAX); // Sort first for binary search
                printf("Sorted Array for Binary Search:\n");
                display(a, MAX);
                printf("Enter element to search (Binary Search): ");
                scanf("%d", &key);
                result = binarySearch(a, MAX, key);
                if (result != -1)
                    printf("Element found at index %d.\n", result);
                else
                    printf("Element not found.\n");
                break;
            case 11:
                printf("Original Array:\n");
                display(arr, MAX);
                break;
            case 0:
                printf("Exiting program.\n");
                break;
            default:
                printf("Invalid choice! Try again.\n");
        }

    } while (choice != 0);

    return 0;
}

