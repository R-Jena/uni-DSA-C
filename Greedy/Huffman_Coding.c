#include <stdio.h>
#include <stdlib.h>

typedef struct MinHeapNode {
    char data;
    unsigned freq;
    struct MinHeapNode *left;
    struct MinHeapNode *right;
} MinHeapNode;

typedef struct {
    unsigned size;
    unsigned capacity;
    MinHeapNode **array;
} MinHeap;

static MinHeapNode *create_node(char data, unsigned freq) {
    MinHeapNode *node = (MinHeapNode *)malloc(sizeof(MinHeapNode));
    node->data = data;
    node->freq = freq;
    node->left = NULL;
    node->right = NULL;
    return node;
}

static MinHeap *create_min_heap(unsigned capacity) {
    MinHeap *heap = (MinHeap *)malloc(sizeof(MinHeap));
    heap->size = 0;
    heap->capacity = capacity;
    heap->array = (MinHeapNode **)malloc(capacity * sizeof(MinHeapNode *));
    return heap;
}

static void swap_nodes(MinHeapNode **a, MinHeapNode **b) {
    MinHeapNode *t = *a;
    *a = *b;
    *b = t;
}

static void min_heapify(MinHeap *heap, unsigned idx) {
    unsigned smallest = idx;
    unsigned left = 2 * idx + 1;
    unsigned right = 2 * idx + 2;

    if (left < heap->size && heap->array[left]->freq < heap->array[smallest]->freq) {
        smallest = left;
    }
    if (right < heap->size && heap->array[right]->freq < heap->array[smallest]->freq) {
        smallest = right;
    }
    if (smallest != idx) {
        swap_nodes(&heap->array[smallest], &heap->array[idx]);
        min_heapify(heap, smallest);
    }
}

static MinHeapNode *extract_min(MinHeap *heap) {
    MinHeapNode *temp = heap->array[0];
    heap->array[0] = heap->array[heap->size - 1];
    heap->size--;
    min_heapify(heap, 0);
    return temp;
}

static void insert_min_heap(MinHeap *heap, MinHeapNode *node) {
    unsigned i = heap->size++;
    while (i && node->freq < heap->array[(i - 1) / 2]->freq) {
        heap->array[i] = heap->array[(i - 1) / 2];
        i = (i - 1) / 2;
    }
    heap->array[i] = node;
}

static MinHeapNode *build_huffman_tree(const char *data, const unsigned *freq, int n) {
    MinHeap *heap = create_min_heap((unsigned)n);
    for (int i = 0; i < n; i++) {
        heap->array[i] = create_node(data[i], freq[i]);
    }
    heap->size = (unsigned)n;

    for (int i = (n - 2) / 2; i >= 0; i--) {
        min_heapify(heap, (unsigned)i);
    }

    while (heap->size > 1) {
        MinHeapNode *left = extract_min(heap);
        MinHeapNode *right = extract_min(heap);
        MinHeapNode *top = create_node('$', left->freq + right->freq);
        top->left = left;
        top->right = right;
        insert_min_heap(heap, top);
    }

    MinHeapNode *root = extract_min(heap);
    free(heap->array);
    free(heap);
    return root;
}

static void print_codes(const MinHeapNode *root, int *code, int top) {
    if (root->left) {
        code[top] = 0;
        print_codes(root->left, code, top + 1);
    }
    if (root->right) {
        code[top] = 1;
        print_codes(root->right, code, top + 1);
    }
    if (!root->left && !root->right) {
        printf("  %c : ", root->data);
        if (top == 0) {
            printf("0");
        } else {
            for (int i = 0; i < top; i++) {
                printf("%d", code[i]);
            }
        }
        printf("\n");
    }
}

static void free_tree(MinHeapNode *root) {
    if (!root) return;
    free_tree(root->left);
    free_tree(root->right);
    free(root);
}

int main(void) {
    int n;
    printf("Enter number of unique characters: ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        fprintf(stderr, "Invalid input.\n");
        return 1;
    }

    char *chars = (char *)malloc((size_t)n * sizeof(char));
    unsigned *freqs = (unsigned *)malloc((size_t)n * sizeof(unsigned));
    int *code = (int *)malloc((size_t)(n + 1) * sizeof(int));

    printf("Enter Character and Frequency:\n");
    for (int i = 0; i < n; i++) {
        scanf(" %c %u", &chars[i], &freqs[i]);
    }

    MinHeapNode *root = build_huffman_tree(chars, freqs, n);
    printf("\nHuffman Codes:\n");
    print_codes(root, code, 0);

    free_tree(root);
    free(chars);
    free(freqs);
    free(code);
    return 0;
}
