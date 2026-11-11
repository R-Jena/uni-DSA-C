#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int u;
    int v;
    int weight;
} Edge;

static int compare_edges(const void *a, const void *b) {
    const Edge *e1 = (const Edge *)a;
    const Edge *e2 = (const Edge *)b;
    return e1->weight - e2->weight;
}

static int dsu_find(int *parent, int i) {
    if (parent[i] != i) {
        parent[i] = dsu_find(parent, parent[i]);
    }
    return parent[i];
}

static void dsu_union(int *parent, int *rank, int x, int y) {
    int rx = dsu_find(parent, x);
    int ry = dsu_find(parent, y);
    if (rx == ry) return;

    if (rank[rx] < rank[ry]) {
        parent[rx] = ry;
    } else if (rank[rx] > rank[ry]) {
        parent[ry] = rx;
    } else {
        parent[ry] = rx;
        rank[rx]++;
    }
}

int main(void) {
    int V, E;
    printf("Enter number of vertices and edges: ");
    if (scanf("%d %d", &V, &E) != 2 || V <= 0 || E < 0) {
        fprintf(stderr, "Invalid input.\n");
        return 1;
    }

    Edge *edges = (Edge *)malloc((size_t)E * sizeof(Edge));
    printf("Enter edges as (u v weight) with 0-indexed vertices:\n");
    for (int i = 0; i < E; i++) {
        scanf("%d %d %d", &edges[i].u, &edges[i].v, &edges[i].weight);
    }

    qsort(edges, (size_t)E, sizeof(Edge), compare_edges);

    int *parent = (int *)malloc((size_t)V * sizeof(int));
    int *rank = (int *)calloc((size_t)V, sizeof(int));
    for (int i = 0; i < V; i++) parent[i] = i;

    int total_cost = 0;
    int mst_edges = 0;

    printf("\nKruskal's MST Edges:\n");
    for (int i = 0; i < E && mst_edges < V - 1; i++) {
        int ru = dsu_find(parent, edges[i].u);
        int rv = dsu_find(parent, edges[i].v);

        if (ru != rv) {
            printf("  %d - %d (weight: %d)\n", edges[i].u, edges[i].v, edges[i].weight);
            total_cost += edges[i].weight;
            dsu_union(parent, rank, ru, rv);
            mst_edges++;
        }
    }

    if (mst_edges < V - 1) {
        printf("Warning: Graph is disconnected; computed Minimum Spanning Forest.\n");
    }
    printf("Total MST Cost: %d\n", total_cost);

    free(edges);
    free(parent);
    free(rank);
    return 0;
}
