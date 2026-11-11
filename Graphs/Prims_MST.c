#include <stdio.h>
#include <stdbool.h>
#include <limits.h>

#define MAX_V 100

static int find_min_key(const int key[MAX_V], const bool in_mst[MAX_V], int V) {
    int min_val = INT_MAX;
    int min_idx = -1;
    for (int v = 0; v < V; v++) {
        if (!in_mst[v] && key[v] < min_val) {
            min_val = key[v];
            min_idx = v;
        }
    }
    return min_idx;
}

int main(void) {
    int V;
    int graph[MAX_V][MAX_V];
    int parent[MAX_V], key[MAX_V];
    bool in_mst[MAX_V];

    printf("Enter number of vertices (max %d): ", MAX_V);
    if (scanf("%d", &V) != 1 || V <= 0 || V > MAX_V) {
        fprintf(stderr, "Invalid number of vertices.\n");
        return 1;
    }

    printf("Enter weighted adjacency matrix (0 for no edge):\n");
    for (int i = 0; i < V; i++) {
        for (int j = 0; j < V; j++) {
            scanf("%d", &graph[i][j]);
        }
    }

    for (int i = 0; i < V; i++) {
        key[i] = INT_MAX;
        in_mst[i] = false;
        parent[i] = -1;
    }
    key[0] = 0;

    for (int count = 0; count < V - 1; count++) {
        int u = find_min_key(key, in_mst, V);
        if (u == -1) break;
        in_mst[u] = true;

        for (int v = 0; v < V; v++) {
            if (graph[u][v] > 0 && !in_mst[v] && graph[u][v] < key[v]) {
                parent[v] = u;
                key[v] = graph[u][v];
            }
        }
    }

    int total_cost = 0;
    printf("\nPrim's MST Edges:\n");
    for (int i = 1; i < V; i++) {
        if (parent[i] != -1) {
            printf("  %d - %d (weight: %d)\n", parent[i], i, graph[i][parent[i]]);
            total_cost += graph[i][parent[i]];
        }
    }
    printf("Total MST Cost: %d\n", total_cost);

    return 0;
}
