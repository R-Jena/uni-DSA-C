#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <limits.h>

#define MAX_V 15
#define INF (INT_MAX / 4)

typedef struct {
    int mat[MAX_V][MAX_V];
    int path[MAX_V];
    int cost;
    int vertex;
    int level;
} Node;

typedef struct {
    Node **data;
    int size;
    int capacity;
} MinHeap;

static MinHeap *heap_create(int capacity) {
    MinHeap *h = (MinHeap *)malloc(sizeof(MinHeap));
    h->data = (Node **)malloc((size_t)capacity * sizeof(Node *));
    h->size = 0;
    h->capacity = capacity;
    return h;
}

static void heap_push(MinHeap *h, Node *node) {
    if (h->size == h->capacity) {
        h->capacity *= 2;
        h->data = (Node **)realloc(h->data, (size_t)h->capacity * sizeof(Node *));
    }
    int i = h->size++;
    while (i > 0) {
        int p = (i - 1) / 2;
        if (h->data[p]->cost <= node->cost) break;
        h->data[i] = h->data[p];
        i = p;
    }
    h->data[i] = node;
}

static Node *heap_pop(MinHeap *h) {
    Node *top = h->data[0];
    Node *last = h->data[--h->size];
    int i = 0;
    while (2 * i + 1 < h->size) {
        int l = 2 * i + 1;
        int r = l + 1;
        int smallest = (r < h->size && h->data[r]->cost < h->data[l]->cost) ? r : l;
        if (last->cost <= h->data[smallest]->cost) break;
        h->data[i] = h->data[smallest];
        i = smallest;
    }
    if (h->size > 0) h->data[i] = last;
    return top;
}

static int reduce_matrix(int mat[MAX_V][MAX_V], int n) {
    int reduction = 0;

    for (int i = 0; i < n; i++) {
        int rmin = INF;
        for (int j = 0; j < n; j++) {
            if (mat[i][j] < rmin) rmin = mat[i][j];
        }
        if (rmin != INF && rmin > 0) {
            reduction += rmin;
            for (int j = 0; j < n; j++) {
                if (mat[i][j] != INF) mat[i][j] -= rmin;
            }
        }
    }

    for (int j = 0; j < n; j++) {
        int cmin = INF;
        for (int i = 0; i < n; i++) {
            if (mat[i][j] < cmin) cmin = mat[i][j];
        }
        if (cmin != INF && cmin > 0) {
            reduction += cmin;
            for (int i = 0; i < n; i++) {
                if (mat[i][j] != INF) mat[i][j] -= cmin;
            }
        }
    }

    return reduction;
}

static Node *create_child(const Node *parent, int n, int next_v) {
    Node *child = (Node *)malloc(sizeof(Node));
    memcpy(child->mat, parent->mat, sizeof(child->mat));
    memcpy(child->path, parent->path, sizeof(child->path));

    int u = parent->vertex;
    child->level = parent->level + 1;
    child->vertex = next_v;
    child->path[child->level] = next_v;

    int edge_cost = parent->mat[u][next_v];

    for (int k = 0; k < n; k++) {
        child->mat[u][k] = INF;
        child->mat[k][next_v] = INF;
    }
    if (child->level < n - 1) {
        child->mat[next_v][0] = INF;
    }

    child->cost = parent->cost + edge_cost + reduce_matrix(child->mat, n);
    return child;
}

int main(void) {
    int n;
    int orig[MAX_V][MAX_V];

    printf("Enter number of cities (max %d): ", MAX_V);
    if (scanf("%d", &n) != 1 || n < 2 || n > MAX_V) {
        fprintf(stderr, "Invalid number of cities.\n");
        return 1;
    }

    printf("Enter cost adjacency matrix (-1 for no edge):\n");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            int val;
            scanf("%d", &val);
            orig[i][j] = (val < 0 || i == j) ? INF : val;
        }
    }

    Node *root = (Node *)malloc(sizeof(Node));
    memcpy(root->mat, orig, sizeof(root->mat));
    root->vertex = 0;
    root->level = 0;
    root->path[0] = 0;
    root->cost = reduce_matrix(root->mat, n);

    MinHeap *pq = heap_create(128);
    heap_push(pq, root);

    int best_cost = INF;
    int best_path[MAX_V];

    while (pq->size > 0) {
        Node *curr = heap_pop(pq);

        if (curr->cost >= best_cost) {
            free(curr);
            break;
        }

        if (curr->level == n - 1) {
            if (orig[curr->vertex][0] != INF && curr->cost < best_cost) {
                best_cost = curr->cost;
                memcpy(best_path, curr->path, sizeof(best_path));
            }
            free(curr);
            break;
        }

        for (int v = 0; v < n; v++) {
            if (curr->mat[curr->vertex][v] != INF) {
                Node *child = create_child(curr, n, v);
                if (child->level == n - 1 && orig[v][0] == INF) {
                    free(child);
                } else if (child->cost < best_cost) {
                    heap_push(pq, child);
                } else {
                    free(child);
                }
            }
        }
        free(curr);
    }

    while (pq->size > 0) {
        free(heap_pop(pq));
    }
    free(pq->data);
    free(pq);

    if (best_cost == INF) {
        printf("\nNo valid Hamiltonian tour exists.\n");
    } else {
        printf("\nOptimal Tour: ");
        for (int i = 0; i < n; i++) {
            printf("%d -> ", best_path[i]);
        }
        printf("0\nMinimum Tour Cost: %d\n", best_cost);
    }

    return 0;
}
