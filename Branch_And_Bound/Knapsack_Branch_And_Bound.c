#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int weight;
    int profit;
    double ratio;
} Item;

typedef struct {
    int level;
    int profit;
    int weight;
    double bound;
} Node;

typedef struct {
    Node *data;
    int size;
    int capacity;
} MaxHeap;

static int compare_items_desc(const void *a, const void *b) {
    const Item *i1 = (const Item *)a;
    const Item *i2 = (const Item *)b;
    if (i2->ratio > i1->ratio) return 1;
    if (i2->ratio < i1->ratio) return -1;
    return 0;
}

static MaxHeap *heap_create(int capacity) {
    MaxHeap *h = (MaxHeap *)malloc(sizeof(MaxHeap));
    h->data = (Node *)malloc((size_t)capacity * sizeof(Node));
    h->size = 0;
    h->capacity = capacity;
    return h;
}

static void heap_push(MaxHeap *h, Node node) {
    if (h->size == h->capacity) {
        h->capacity *= 2;
        h->data = (Node *)realloc(h->data, (size_t)h->capacity * sizeof(Node));
    }
    int i = h->size++;
    while (i > 0) {
        int p = (i - 1) / 2;
        if (h->data[p].bound >= node.bound) break;
        h->data[i] = h->data[p];
        i = p;
    }
    h->data[i] = node;
}

static Node heap_pop(MaxHeap *h) {
    Node top = h->data[0];
    Node last = h->data[--h->size];
    int i = 0;
    while (2 * i + 1 < h->size) {
        int l = 2 * i + 1;
        int r = l + 1;
        int largest = (r < h->size && h->data[r].bound > h->data[l].bound) ? r : l;
        if (last.bound >= h->data[largest].bound) break;
        h->data[i] = h->data[largest];
        i = largest;
    }
    if (h->size > 0) h->data[i] = last;
    return top;
}

static double compute_bound(Node u, int n, int W, const Item *items) {
    if (u.weight >= W) return 0.0;

    double profit_bound = (double)u.profit;
    int j = u.level + 1;
    int total_weight = u.weight;

    while (j < n && total_weight + items[j].weight <= W) {
        total_weight += items[j].weight;
        profit_bound += items[j].profit;
        j++;
    }

    if (j < n) {
        profit_bound += (double)(W - total_weight) * items[j].ratio;
    }
    return profit_bound;
}

int main(void) {
    int n, W;
    printf("Enter number of items and knapsack capacity: ");
    if (scanf("%d %d", &n, &W) != 2 || n <= 0 || W <= 0) {
        fprintf(stderr, "Invalid input.\n");
        return 1;
    }

    Item *items = (Item *)malloc((size_t)n * sizeof(Item));
    printf("Enter Weight and Profit for each item:\n");
    for (int i = 0; i < n; i++) {
        scanf("%d %d", &items[i].weight, &items[i].profit);
        items[i].ratio = (double)items[i].profit / (double)items[i].weight;
    }

    qsort(items, (size_t)n, sizeof(Item), compare_items_desc);

    MaxHeap *pq = heap_create(128);
    Node root = { .level = -1, .profit = 0, .weight = 0, .bound = 0.0 };
    root.bound = compute_bound(root, n, W, items);
    heap_push(pq, root);

    int max_profit = 0;

    while (pq->size > 0) {
        Node u = heap_pop(pq);
        if (u.bound <= (double)max_profit || u.level == n - 1) {
            continue;
        }

        Node include_child;
        include_child.level = u.level + 1;
        include_child.weight = u.weight + items[include_child.level].weight;
        include_child.profit = u.profit + items[include_child.level].profit;

        if (include_child.weight <= W && include_child.profit > max_profit) {
            max_profit = include_child.profit;
        }
        include_child.bound = compute_bound(include_child, n, W, items);
        if (include_child.bound > (double)max_profit) {
            heap_push(pq, include_child);
        }

        Node exclude_child;
        exclude_child.level = u.level + 1;
        exclude_child.weight = u.weight;
        exclude_child.profit = u.profit;
        exclude_child.bound = compute_bound(exclude_child, n, W, items);
        if (exclude_child.bound > (double)max_profit) {
            heap_push(pq, exclude_child);
        }
    }

    printf("\nMaximum 0/1 Knapsack Profit (LC Branch and Bound): %d\n", max_profit);

    free(pq->data);
    free(pq);
    free(items);
    return 0;
}
