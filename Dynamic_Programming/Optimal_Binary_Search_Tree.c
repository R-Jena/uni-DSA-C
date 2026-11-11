#include <stdio.h>
#include <limits.h>

#define MAX_N 100

static void print_obst_structure(int root[MAX_N][MAX_N], const int keys[MAX_N], int i, int j, int parent, const char *side) {
    if (i > j) return;
    int r = root[i][j];
    if (parent == -1) {
        printf("  Key %d is the Root\n", keys[r]);
    } else {
        printf("  Key %d is the %s child of %d\n", keys[r], side, keys[parent]);
    }
    print_obst_structure(root, keys, i, r - 1, r, "left");
    print_obst_structure(root, keys, r + 1, j, r, "right");
}

int main(void) {
    int n;
    int keys[MAX_N], freq[MAX_N], prefix[MAX_N + 1] = {0};
    int cost[MAX_N][MAX_N] = {{0}};
    int root[MAX_N][MAX_N] = {{0}};

    printf("Enter number of keys (max %d): ", MAX_N);
    if (scanf("%d", &n) != 1 || n <= 0 || n > MAX_N) {
        fprintf(stderr, "Invalid number of keys.\n");
        return 1;
    }

    printf("Enter sorted keys:\n");
    for (int i = 0; i < n; i++) {
        scanf("%d", &keys[i]);
    }

    printf("Enter search frequencies for each key:\n");
    for (int i = 0; i < n; i++) {
        scanf("%d", &freq[i]);
        prefix[i + 1] = prefix[i] + freq[i];
    }

    for (int i = 0; i < n; i++) {
        cost[i][i] = freq[i];
        root[i][i] = i;
    }

    for (int len = 2; len <= n; len++) {
        for (int i = 0; i <= n - len; i++) {
            int j = i + len - 1;
            cost[i][j] = INT_MAX;
            int freq_sum = prefix[j + 1] - prefix[i];

            for (int r = i; r <= j; r++) {
                int left_cost = (r > i) ? cost[i][r - 1] : 0;
                int right_cost = (r < j) ? cost[r + 1][j] : 0;
                int total = left_cost + right_cost + freq_sum;

                if (total < cost[i][j]) {
                    cost[i][j] = total;
                    root[i][j] = r;
                }
            }
        }
    }

    printf("\nMinimum Optimal BST Search Cost: %d\n", cost[0][n - 1]);
    printf("Optimal BST Structure:\n");
    print_obst_structure(root, keys, 0, n - 1, -1, "");

    return 0;
}
