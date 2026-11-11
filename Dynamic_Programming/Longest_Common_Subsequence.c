#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 1024

int main(void) {
    char X[MAX_LEN], Y[MAX_LEN];

    printf("Enter first string: ");
    if (scanf("%1023s", X) != 1) return 1;
    printf("Enter second string: ");
    if (scanf("%1023s", Y) != 1) return 1;

    int m = (int)strlen(X);
    int n = (int)strlen(Y);

    int **dp = (int **)malloc((size_t)(m + 1) * sizeof(int *));
    for (int i = 0; i <= m; i++) {
        dp[i] = (int *)calloc((size_t)(n + 1), sizeof(int));
    }

    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            if (X[i - 1] == Y[j - 1]) {
                dp[i][j] = dp[i - 1][j - 1] + 1;
            } else {
                dp[i][j] = (dp[i - 1][j] > dp[i][j - 1]) ? dp[i - 1][j] : dp[i][j - 1];
            }
        }
    }

    int len = dp[m][n];
    char *lcs = (char *)malloc((size_t)(len + 1) * sizeof(char));
    lcs[len] = '\0';

    int i = m, j = n, idx = len - 1;
    while (i > 0 && j > 0) {
        if (X[i - 1] == Y[j - 1]) {
            lcs[idx--] = X[i - 1];
            i--;
            j--;
        } else if (dp[i - 1][j] > dp[i][j - 1]) {
            i--;
        } else {
            j--;
        }
    }

    printf("\nLCS Length: %d\n", len);
    printf("LCS String: %s\n", lcs);

    free(lcs);
    for (int r = 0; r <= m; r++) free(dp[r]);
    free(dp);
    return 0;
}
