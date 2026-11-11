#include <stdio.h>
#include <stdbool.h>

#define MAX_V 50

static bool is_safe(int v, int V, int graph[MAX_V][MAX_V], const int color[MAX_V], int c) {
    for (int i = 0; i < V; i++) {
        if (graph[v][i] && color[i] == c) {
            return false;
        }
    }
    return true;
}

static bool solve_graph_coloring(int v, int V, int m, int graph[MAX_V][MAX_V], int color[MAX_V]) {
    if (v == V) {
        return true;
    }

    for (int c = 1; c <= m; c++) {
        if (is_safe(v, V, graph, color, c)) {
            color[v] = c;
            if (solve_graph_coloring(v + 1, V, m, graph, color)) {
                return true;
            }
            color[v] = 0;
        }
    }
    return false;
}

int main(void) {
    int V, m;
    int graph[MAX_V][MAX_V];
    int color[MAX_V] = {0};

    printf("Enter number of vertices (max %d): ", MAX_V);
    if (scanf("%d", &V) != 1 || V <= 0 || V > MAX_V) {
        fprintf(stderr, "Invalid number of vertices.\n");
        return 1;
    }

    printf("Enter adjacency matrix (%d x %d):\n", V, V);
    for (int i = 0; i < V; i++) {
        for (int j = 0; j < V; j++) {
            scanf("%d", &graph[i][j]);
        }
    }

    printf("Enter number of colors (m): ");
    if (scanf("%d", &m) != 1 || m <= 0) {
        fprintf(stderr, "Invalid number of colors.\n");
        return 1;
    }

    if (solve_graph_coloring(0, V, m, graph, color)) {
        printf("\nColor assignment exists:\n");
        for (int i = 0; i < V; i++) {
            printf("  Vertex %d -> Color %d\n", i, color[i]);
        }
    } else {
        printf("\nNo valid %d-coloring exists for this graph.\n", m);
    }

    return 0;
}
