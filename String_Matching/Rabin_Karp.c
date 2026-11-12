#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#define MAX_TEXT 4096
#define MAX_PAT 1024
#define BASE 256
#define MOD 101

static void strip_newline(char *s) {
    size_t len = strlen(s);
    while (len > 0 && (s[len - 1] == '\n' || s[len - 1] == '\r')) {
        s[--len] = '\0';
    }
}

int main(void) {
    char text[MAX_TEXT], pattern[MAX_PAT];

    printf("Enter text: ");
    if (!fgets(text, sizeof(text), stdin)) return 1;
    strip_newline(text);

    printf("Enter pattern: ");
    if (!fgets(pattern, sizeof(pattern), stdin)) return 1;
    strip_newline(pattern);

    int n = (int)strlen(text);
    int m = (int)strlen(pattern);

    if (m == 0 || m > n) {
        printf("No matches possible.\n");
        return 0;
    }

    int h = 1;
    for (int i = 0; i < m - 1; i++) {
        h = (h * BASE) % MOD;
    }

    int p_hash = 0;
    int t_hash = 0;
    for (int i = 0; i < m; i++) {
        p_hash = (BASE * p_hash + (unsigned char)pattern[i]) % MOD;
        t_hash = (BASE * t_hash + (unsigned char)text[i]) % MOD;
    }

    int matches = 0;
    int spurious_hits = 0;

    printf("\nMatch Positions (0-indexed):\n");
    for (int i = 0; i <= n - m; i++) {
        if (p_hash == t_hash) {
            bool match = true;
            for (int j = 0; j < m; j++) {
                if (text[i + j] != pattern[j]) {
                    match = false;
                    break;
                }
            }
            if (match) {
                printf("  Pattern found at index %d\n", i);
                matches++;
            } else {
                spurious_hits++;
            }
        }

        if (i < n - m) {
            t_hash = (BASE * (t_hash - (unsigned char)text[i] * h) + (unsigned char)text[i + m]) % MOD;
            if (t_hash < 0) {
                t_hash += MOD;
            }
        }
    }

    if (matches == 0) {
        printf("  None\n");
    }
    printf("Total Matches: %d | Spurious Hash Hits: %d\n", matches, spurious_hits);

    return 0;
}
