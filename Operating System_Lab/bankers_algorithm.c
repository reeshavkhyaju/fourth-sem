#include <stdio.h>

struct process {
    int max[10];
    int allocated[10];
    int need[10];
    int before[10];
    int after[10];
    int finished;
};

int main() {
    int n, r, i, j, k, count = 0;
    printf("Enter number of processes: ");
    scanf("%d", &n);
    printf("Enter number of resources: ");
    scanf("%d", &r);
    
    struct process p[n];
    int available[r], total[r];
    
    for(i = 0; i < n; i++) {
        printf("\nProcess %d:\n", i+1);
        for(j = 0; j < r; j++) {
            printf("Maximum value for resource %d: ", j+1);
            scanf("%d", &p[i].max[j]);
        }
        for(j = 0; j < r; j++) {
            printf("Allocated from resource %d: ", j+1);
            scanf("%d", &p[i].allocated[j]);
            p[i].need[j] = p[i].max[j] - p[i].allocated[j];
        }
        p[i].finished = 0;
    }
    
    for(i = 0; i < r; i++) {
        printf("Enter total value of resource %d: ", i+1);
        scanf("%d", &total[i]);
    }
    
    // Calculate available resources
    for(i = 0; i < r; i++) {
        int sum = 0;
        for(j = 0; j < n; j++) {
            sum += p[j].allocated[i];
        }
        available[i] = total[i] - sum;
    }
    
    printf("\nProcess\tMax\tAllocated\tNeed\n");
    for(i = 0; i < n; i++) {
        printf("P%d\t", i+1);
        for(j = 0; j < r; j++) printf("%d ", p[i].max[j]);
        printf("\t");
        for(j = 0; j < r; j++) printf("%d ", p[i].allocated[j]);
        printf("\t");
        for(j = 0; j < r; j++) printf("%d ", p[i].need[j]);
        printf("\n");
    }
    
    printf("\nAvailable resources: ");
    for(i = 0; i < r; i++) printf("%d ", available[i]);
    printf("\n");
    
    printf("\nSafe Sequence: ");
    while(count < n) {
        int found = 0;
        for(i = 0; i < n; i++) {
            if(!p[i].finished) {
                int safe = 1;
                for(j = 0; j < r; j++) {
                    if(p[i].need[j] > available[j]) {
                        safe = 0;
                        break;
                    }
                }
                
                if(safe) {
                    printf("P%d ", i+1);
                    for(j = 0; j < r; j++) {
                        available[j] += p[i].allocated[j];
                    }
                    p[i].finished = 1;
                    found = 1;
                    count++;
                }
            }
        }
        
        if(!found) {
            printf("\nSystem is in unsafe state!\n");
            return 0;
        }
    }
    
    printf("\nSystem is in safe state!\n");
    return 0;
}
