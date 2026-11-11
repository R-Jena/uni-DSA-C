#include <stdio.h>
#include <limits.h>

#define MAX_M 100

static void print_parenthesization(int s[MAX_M][MAX_M], int i, int j) {
    if (i == j) {
        printf("A%d", i);
    } else {
        printf("(");
        print_parenthesization(s, i, s[i][j]);
        print_parenthesization(s, s[i][j] + 1, j);
        printf(")");
    }
}

int main(void) {
    int n;
    int p[MAX_M + 1];
    int m[MAX_M][MAX_M] = {{0}};
    int s[MAX_M][MAX_M] = {{0}};

    printf("Enter number of matrices (max %d): ", MAX_M - 1);
    if (scanf("%d", &n) != 1 || n <= 0 || n >= MAX_M) {
        fprintf(stderr, "Invalid input.\n");
        return 1;
    }

    printf("Enter %d dimensions (p0 p1 ... p%d):\n", n + 1, n);
    for (int i = 0; i <= n; i++) {
        scanf("%d", &p[i]);
    }

    for (int len = 2; len <= n; len++) {
        for (int i = 1; i <= n - len + 1; i++) {
            int j = i + len - 1;
            m[i][j] = INT_MAX;
            for (int k = i; k < j; k++) {
                int cost = m[i][k] + m[k + 1][j] + p[i - 1] * p[k] * p[j];
                if (cost < m[i][j]) {
                    m[i][j] = cost;
                    s[i][j] = k;
                }
            }
        }
    }

    printf("\nMinimum Scalar Multiplications: %d\n", m[1][n]);
    printf("Optimal Parenthesization: ");
    print_parenthesization(s, 1, n);
    printf("\n");

    return 0;
}
