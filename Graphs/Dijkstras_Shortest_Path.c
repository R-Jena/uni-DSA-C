#include <stdio.h>
#include <stdbool.h>
#include <limits.h>

#define MAX_V 100

static int min_distance_vertex(const int dist[MAX_V], const bool visited[MAX_V], int V) {
    int min_val = INT_MAX;
    int min_idx = -1;
    for (int v = 0; v < V; v++) {
        if (!visited[v] && dist[v] < min_val) {
            min_val = dist[v];
            min_idx = v;
        }
    }
    return min_idx;
}

int main(void) {
    int V, src;
    int graph[MAX_V][MAX_V];
    int dist[MAX_V];
    bool visited[MAX_V];

    printf("Enter number of vertices (max %d): ", MAX_V);
    if (scanf("%d", &V) != 1 || V <= 0 || V > MAX_V) {
        fprintf(stderr, "Invalid number of vertices.\n");
        return 1;
    }

    printf("Enter non-negative weighted adjacency matrix (0 for no edge):\n");
    for (int i = 0; i < V; i++) {
        for (int j = 0; j < V; j++) {
            scanf("%d", &graph[i][j]);
        }
    }

    printf("Enter source vertex (0 to %d): ", V - 1);
    if (scanf("%d", &src) != 1 || src < 0 || src >= V) {
        fprintf(stderr, "Invalid source vertex.\n");
        return 1;
    }

    for (int i = 0; i < V; i++) {
        dist[i] = INT_MAX;
        visited[i] = false;
    }
    dist[src] = 0;

    for (int count = 0; count < V - 1; count++) {
        int u = min_distance_vertex(dist, visited, V);
        if (u == -1) break;
        visited[u] = true;

        for (int v = 0; v < V; v++) {
            if (!visited[v] && graph[u][v] > 0 && dist[u] != INT_MAX &&
                dist[u] + graph[u][v] < dist[v]) {
                dist[v] = dist[u] + graph[u][v];
            }
        }
    }

    printf("\nShortest Distances from Source %d:\n", src);
    for (int i = 0; i < V; i++) {
        if (dist[i] == INT_MAX) {
            printf("  Vertex %d : INF\n", i);
        } else {
            printf("  Vertex %d : %d\n", i, dist[i]);
        }
    }

    return 0;
}
