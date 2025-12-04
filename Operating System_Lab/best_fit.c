#include <stdio.h>

struct process {
    int size;
    int flag;      // 1 if allocated, 0 otherwise
    int holeid;    // ID of hole where it is allocated
} p[10];

struct hole {
    int size;      // available size
    int actual;    // original size
} h[10];

void main() {
    int i, j, np, nh;

    printf("Enter the number of Holes: ");
    scanf("%d", &nh);
    for (i = 0; i < nh; i++) {
        printf("Enter size for hole H%d: ", i);
        scanf("%d", &h[i].size);
        h[i].actual = h[i].size;
    }

    printf("\nEnter number of processes: ");
    scanf("%d", &np);
    for (i = 0; i < np; i++) {
        printf("Enter the size of process P%d: ", i);
        scanf("%d", &p[i].size);
        p[i].flag = 0;
    }

    // Best Fit Allocation
    for (i = 0; i < np; i++) {
        int bestIndex = -1;
        for (j = 0; j < nh; j++) {
            if (p[i].size <= h[j].size) {
                if (bestIndex == -1 || h[j].size < h[bestIndex].size) {
                    bestIndex = j;
                }
            }
        }

        if (bestIndex != -1) {
            p[i].flag = 1;
            p[i].holeid = bestIndex;
            h[bestIndex].size -= p[i].size;
        }
    }

    printf("\n\tBest Fit Allocation Result\n");
    printf("\nProcess\tPSize\tHole");
    for (i = 0; i < np; i++) {
        if (p[i].flag != 1)
            printf("\nP%d\t%d\tNot Allocated", i, p[i].size);
        else
            printf("\nP%d\t%d\tH%d", i, p[i].size, p[i].holeid);
    }

    printf("\n\nHole\tActual\tAvailable");
    for (i = 0; i < nh; i++) {
        printf("\nH%d\t%d\t%d", i, h[i].actual, h[i].size);
    }

    printf("\n");
}
