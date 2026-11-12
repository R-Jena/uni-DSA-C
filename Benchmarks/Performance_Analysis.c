#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <limits.h>
#include <time.h>

/* ---------------- Sorting Benchmarks (Merge Sort vs Quick Sort) ---------------- */

static void merge_range(int *arr, int *tmp, int l, int m, int r) {
    int i = l, j = m + 1, k = l;
    while (i <= m && j <= r) {
        tmp[k++] = (arr[i] <= arr[j]) ? arr[i++] : arr[j++];
    }
    while (i <= m) tmp[k++] = arr[i++];
    while (j <= r) tmp[k++] = arr[j++];
    for (i = l; i <= r; i++) arr[i] = tmp[i];
}

static void merge_sort_rec(int *arr, int *tmp, int l, int r) {
    if (l >= r) return;
    int m = l + (r - l) / 2;
    merge_sort_rec(arr, tmp, l, m);
    merge_sort_rec(arr, tmp, m + 1, r);
    merge_range(arr, tmp, l, m, r);
}

static void merge_sort(int *arr, int n) {
    int *tmp = (int *)malloc((size_t)n * sizeof(int));
    merge_sort_rec(arr, tmp, 0, n - 1);
    free(tmp);
}

static int partition(int *arr, int low, int high) {
    int mid = low + (high - low) / 2;
    int t = arr[mid]; arr[mid] = arr[high]; arr[high] = t;

    int pivot = arr[high];
    int i = low - 1;
    for (int j = low; j < high; j++) {
        if (arr[j] <= pivot) {
            i++;
            t = arr[i]; arr[i] = arr[j]; arr[j] = t;
        }
    }
    t = arr[i + 1]; arr[i + 1] = arr[high]; arr[high] = t;
    return i + 1;
}

static void quick_sort_rec(int *arr, int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quick_sort_rec(arr, low, pi - 1);
        quick_sort_rec(arr, pi + 1, high);
    }
}

/* ---------------- Searching Benchmarks (Linear vs Binary Search) ---------------- */

static int linear_search(const int *arr, int n, int target) {
    for (int i = 0; i < n; i++) {
        if (arr[i] == target) return i;
    }
    return -1;
}

static int binary_search(const int *arr, int n, int target) {
    int l = 0, r = n - 1;
    while (l <= r) {
        int m = l + (r - l) / 2;
        if (arr[m] == target) return m;
        if (arr[m] < target) l = m + 1;
        else r = m - 1;
    }
    return -1;
}

/* ---------------- MST Benchmarks (Prim's vs Kruskal's) ---------------- */

typedef struct {
    int u, v, w;
} Edge;

static int cmp_edge(const void *a, const void *b) {
    return ((const Edge *)a)->w - ((const Edge *)b)->w;
}

static int dsu_find(int *parent, int x) {
    while (parent[x] != x) {
        parent[x] = parent[parent[x]];
        x = parent[x];
    }
    return x;
}

static int run_prims(const int *adj, int V) {
    int *key = (int *)malloc((size_t)V * sizeof(int));
    bool *in_mst = (bool *)calloc((size_t)V, sizeof(bool));
    for (int i = 0; i < V; i++) key[i] = INT_MAX;
    key[0] = 0;

    int total = 0;
    for (int c = 0; c < V; c++) {
        int u = -1, min_k = INT_MAX;
        for (int v = 0; v < V; v++) {
            if (!in_mst[v] && key[v] < min_k) {
                min_k = key[v];
                u = v;
            }
        }
        if (u == -1) break;
        in_mst[u] = true;
        total += key[u];

        for (int v = 0; v < V; v++) {
            int w = adj[u * V + v];
            if (w > 0 && !in_mst[v] && w < key[v]) {
                key[v] = w;
            }
        }
    }

    free(key);
    free(in_mst);
    return total;
}

static int run_kruskals(const Edge *src_edges, int V, int E) {
    Edge *edges = (Edge *)malloc((size_t)E * sizeof(Edge));
    memcpy(edges, src_edges, (size_t)E * sizeof(Edge));
    qsort(edges, (size_t)E, sizeof(Edge), cmp_edge);

    int *parent = (int *)malloc((size_t)V * sizeof(int));
    int *rank = (int *)calloc((size_t)V, sizeof(int));
    for (int i = 0; i < V; i++) parent[i] = i;

    int total = 0, used = 0;
    for (int i = 0; i < E && used < V - 1; i++) {
        int ru = dsu_find(parent, edges[i].u);
        int rv = dsu_find(parent, edges[i].v);
        if (ru != rv) {
            total += edges[i].w;
            if (rank[ru] < rank[rv]) parent[ru] = rv;
            else if (rank[ru] > rank[rv]) parent[rv] = ru;
            else { parent[rv] = ru; rank[ru]++; }
            used++;
        }
    }

    free(edges);
    free(parent);
    free(rank);
    return total;
}

static double elapsed_ms(clock_t start, clock_t end) {
    return ((double)(end - start) * 1000.0) / (double)CLOCKS_PER_SEC;
}

int main(void) {
    srand(42);

    /* 1. Merge Sort vs Quick Sort */
    const int sort_sizes[] = {5000, 20000, 50000, 100000};
    printf("=== 1. Sorting Comparison: Merge Sort vs Quick Sort ===\n");
    printf("%-10s | %-16s | %-16s | %-12s\n", "N", "Merge Sort (ms)", "Quick Sort (ms)", "Aux Space");
    printf("---------------------------------------------------------------\n");

    for (size_t s = 0; s < sizeof(sort_sizes) / sizeof(sort_sizes[0]); s++) {
        int n = sort_sizes[s];
        int *base = (int *)malloc((size_t)n * sizeof(int));
        int *a1 = (int *)malloc((size_t)n * sizeof(int));
        int *a2 = (int *)malloc((size_t)n * sizeof(int));

        for (int i = 0; i < n; i++) base[i] = rand();
        memcpy(a1, base, (size_t)n * sizeof(int));
        memcpy(a2, base, (size_t)n * sizeof(int));

        clock_t t0 = clock();
        merge_sort(a1, n);
        clock_t t1 = clock();

        clock_t t2 = clock();
        quick_sort_rec(a2, 0, n - 1);
        clock_t t3 = clock();

        printf("%-10d | %-16.3f | %-16.3f | O(n) / O(log n)\n",
               n, elapsed_ms(t0, t1), elapsed_ms(t2, t3));

        free(base);
        free(a1);
        free(a2);
    }

    /* 2. Linear Search vs Binary Search */
    const int search_sizes[] = {10000, 100000, 500000};
    const int queries = 2000;
    printf("\n=== 2. Searching Comparison (%d queries): Linear vs Binary ===\n", queries);
    printf("%-10s | %-18s | %-18s\n", "N", "Linear Search (ms)", "Binary Search (ms)");
    printf("------------------------------------------------------\n");

    for (size_t s = 0; s < sizeof(search_sizes) / sizeof(search_sizes[0]); s++) {
        int n = search_sizes[s];
        int *arr = (int *)malloc((size_t)n * sizeof(int));
        for (int i = 0; i < n; i++) arr[i] = i * 2;

        volatile int sink = 0;
        clock_t t0 = clock();
        for (int q = 0; q < queries; q++) {
            sink += linear_search(arr, n, (q * 997 % n) * 2);
        }
        clock_t t1 = clock();

        clock_t t2 = clock();
        for (int q = 0; q < queries; q++) {
            sink += binary_search(arr, n, (q * 997 % n) * 2);
        }
        clock_t t3 = clock();
        (void)sink;

        printf("%-10d | %-18.3f | %-18.3f\n", n, elapsed_ms(t0, t1), elapsed_ms(t2, t3));
        free(arr);
    }

    /* 3. Prim's vs Kruskal's MST on Dense Graphs */
    const int graph_sizes[] = {100, 250, 400};
    printf("\n=== 3. MST Comparison (Dense Graphs): Prim's vs Kruskal's ===\n");
    printf("%-8s | %-10s | %-13s | %-15s | %-10s\n", "Vertices", "Edges", "Prim's (ms)", "Kruskal's (ms)", "MST Match");
    printf("--------------------------------------------------------------------\n");

    for (size_t s = 0; s < sizeof(graph_sizes) / sizeof(graph_sizes[0]); s++) {
        int V = graph_sizes[s];
        int max_E = V * (V - 1) / 2;
        int *adj = (int *)calloc((size_t)(V * V), sizeof(int));
        Edge *edges = (Edge *)malloc((size_t)max_E * sizeof(Edge));
        int E = 0;

        for (int i = 0; i < V; i++) {
            for (int j = i + 1; j < V; j++) {
                int w = (rand() % 1000) + 1;
                adj[i * V + j] = w;
                adj[j * V + i] = w;
                edges[E++] = (Edge){i, j, w};
            }
        }

        clock_t t0 = clock();
        int c_prim = run_prims(adj, V);
        clock_t t1 = clock();

        clock_t t2 = clock();
        int c_kruskal = run_kruskals(edges, V, E);
        clock_t t3 = clock();

        printf("%-8d | %-10d | %-13.3f | %-15.3f | %s\n",
               V, E, elapsed_ms(t0, t1), elapsed_ms(t2, t3),
               (c_prim == c_kruskal) ? "YES" : "NO");

        free(adj);
        free(edges);
    }

    return 0;
}
