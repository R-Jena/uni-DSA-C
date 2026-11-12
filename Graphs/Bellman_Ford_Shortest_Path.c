#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>

typedef struct {
    int u;
    int v;
    int weight;
} Edge;

int main(void) {
    int V, E, src;
    printf("Enter number of vertices and directed edges: ");
    if (scanf("%d %d", &V, &E) != 2 || V <= 0 || E < 0) {
        fprintf(stderr, "Invalid input.\n");
        return 1;
    }

    Edge *edges = (Edge *)malloc((size_t)E * sizeof(Edge));
    printf("Enter directed edges as (u v weight):\n");
    for (int i = 0; i < E; i++) {
        scanf("%d %d %d", &edges[i].u, &edges[i].v, &edges[i].weight);
    }

    printf("Enter source vertex (0 to %d): ", V - 1);
    if (scanf("%d", &src) != 1 || src < 0 || src >= V) {
        fprintf(stderr, "Invalid source vertex.\n");
        free(edges);
        return 1;
    }

    int *dist = (int *)malloc((size_t)V * sizeof(int));
    for (int i = 0; i < V; i++) dist[i] = INT_MAX;
    dist[src] = 0;

    for (int i = 1; i <= V - 1; i++) {
        bool updated = false;
        for (int j = 0; j < E; j++) {
            int u = edges[j].u;
            int v = edges[j].v;
            int w = edges[j].weight;
            if (dist[u] != INT_MAX && dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                updated = true;
            }
        }
        if (!updated) break;
    }

    for (int j = 0; j < E; j++) {
        int u = edges[j].u;
        int v = edges[j].v;
        int w = edges[j].weight;
        if (dist[u] != INT_MAX && dist[u] + w < dist[v]) {
            printf("\nGraph contains a negative-weight cycle reachable from source %d.\n", src);
            free(edges);
            free(dist);
            return 0;
        }
    }

    printf("\nShortest Distances from Source %d (Bellman-Ford):\n", src);
    for (int i = 0; i < V; i++) {
        if (dist[i] == INT_MAX) {
            printf("  Vertex %d : INF\n", i);
        } else {
            printf("  Vertex %d : %d\n", i, dist[i]);
        }
    }

    free(edges);
    free(dist);
    return 0;
}
