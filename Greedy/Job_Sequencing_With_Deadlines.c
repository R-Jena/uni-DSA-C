#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct {
    char id[16];
    int deadline;
    int profit;
} Job;

static int compare_jobs_desc(const void *a, const void *b) {
    const Job *j1 = (const Job *)a;
    const Job *j2 = (const Job *)b;
    return j2->profit - j1->profit;
}

int main(void) {
    int n;
    printf("Enter number of jobs: ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        fprintf(stderr, "Invalid number of jobs.\n");
        return 1;
    }

    Job *jobs = (Job *)malloc((size_t)n * sizeof(Job));
    if (!jobs) {
        fprintf(stderr, "Memory allocation failed.\n");
        return 1;
    }

    int max_deadline = 0;
    printf("Enter Job_ID Deadline Profit for each job:\n");
    for (int i = 0; i < n; i++) {
        scanf("%15s %d %d", jobs[i].id, &jobs[i].deadline, &jobs[i].profit);
        if (jobs[i].deadline > max_deadline) {
            max_deadline = jobs[i].deadline;
        }
    }

    qsort(jobs, (size_t)n, sizeof(Job), compare_jobs_desc);

    int *slot = (int *)malloc((size_t)max_deadline * sizeof(int));
    bool *occupied = (bool *)calloc((size_t)max_deadline, sizeof(bool));
    if (!slot || !occupied) {
        fprintf(stderr, "Memory allocation failed.\n");
        free(jobs);
        free(slot);
        free(occupied);
        return 1;
    }

    int total_profit = 0;
    int scheduled_count = 0;

    for (int i = 0; i < n; i++) {
        int limit = jobs[i].deadline < max_deadline ? jobs[i].deadline : max_deadline;
        for (int j = limit - 1; j >= 0; j--) {
            if (!occupied[j]) {
                occupied[j] = true;
                slot[j] = i;
                total_profit += jobs[i].profit;
                scheduled_count++;
                break;
            }
        }
    }

    printf("\nScheduled Jobs (%d): ", scheduled_count);
    for (int i = 0; i < max_deadline; i++) {
        if (occupied[i]) {
            printf("%s ", jobs[slot[i]].id);
        }
    }
    printf("\nMaximum Profit: %d\n", total_profit);

    free(jobs);
    free(slot);
    free(occupied);
    return 0;
}
