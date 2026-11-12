# DSA Using C

A structured collection of **Data Structures and Algorithms implemented in C**, covering undergraduate Data Structures and Design & Analysis of Algorithms coursework.

The repository contains **37 implementations** spanning fundamental searching, sorting, linear data structures, trees, graph algorithms, greedy methods, dynamic programming, backtracking, branch-and-bound, string matching, and empirical performance benchmarking. Each program is written in standard C11 with zero external dependencies and consistent `Pascal_Snake_Case` naming.

---

## Table of Contents

- [Topics Covered](#topics-covered)
- [Repository Structure](#repository-structure)
- [Compilation and Execution](#compilation-and-execution)
- [Complexity Reference](#complexity-reference)
- [Requirements](#requirements)
- [Contributing](#contributing)
- [Author](#author)
- [License](#license)

---

## Topics Covered

### Arrays

Fundamental operations on one-dimensional and two-dimensional arrays.

**Includes:**

- 1D and 2D array operations

### Searching

Sequential and divide-and-conquer search algorithms.

**Includes:**

- Linear search
- Binary search

### Sorting

Comparison-based and non-comparison sorting algorithms.

**Includes:**

- Bubble sort
- Insertion sort
- Selection sort
- Merge sort
- Quick sort
- Radix sort

### Stack and Queue

Array-based linear data structure implementations.

**Includes:**

- Stack operations
- Linear queue
- Circular queue

### Linked List

Dynamic pointer-based linear data structures.

**Includes:**

- Singly linked list
- Doubly linked list
- Circular linked list

### Trees

Binary tree construction and recursive traversal methods.

**Includes:**

- Tree data structure
- Tree traversal (inorder, preorder, and postorder)

### Graphs

Graph representation, traversal, minimum spanning tree, and single-source shortest path algorithms.

**Includes:**

- Adjacency matrix
- Breadth-First Search (BFS)
- Depth-First Search (DFS)
- Prim's Minimum Spanning Tree
- Kruskal's Minimum Spanning Tree (Disjoint Set Union)
- Dijkstra's shortest path
- Bellman-Ford shortest path

### Greedy

Optimization algorithms using locally optimal selection strategies.

**Includes:**

- Fractional knapsack
- Job sequencing with deadlines
- Huffman coding

### Dynamic Programming

Bottom-up tabular optimization algorithms for overlapping subproblems.

**Includes:**

- 0/1 knapsack
- Optimal Binary Search Tree (OBST)
- Matrix chain multiplication
- Longest Common Subsequence (LCS)

### Backtracking

State-space search algorithms with constraint pruning.

**Includes:**

- N-Queens problem
- Graph coloring problem

### Branch and Bound

Least-cost (LC) state-space pruning algorithms for combinatorial optimization.

**Includes:**

- Travelling Salesperson Problem (TSP)
- 0/1 knapsack (LC Branch and Bound)

### String Matching

Hashing-based pattern search in text.

**Includes:**

- Rabin-Karp string matching

### Benchmarks

Empirical runtime and scaling comparisons across core algorithms.

**Includes:**

- Comparative performance analysis (Merge Sort vs Quick Sort, Linear vs Binary Search, Prim's vs Kruskal's MST)

---

## Repository Structure

```text
uni-DSA-C/
│
├── Arrays/
│   └── 1D_And_2D_Array_Operations.c
│
├── Backtracking/
│   ├── Graph_Coloring.c
│   └── N_Queens.c
│
├── Benchmarks/
│   └── Performance_Analysis.c
│
├── Branch_And_Bound/
│   ├── Knapsack_Branch_And_Bound.c
│   └── Travelling_Salesperson_Problem.c
│
├── Dynamic_Programming/
│   ├── Longest_Common_Subsequence.c
│   ├── Matrix_Chain_Multiplication.c
│   ├── Optimal_Binary_Search_Tree.c
│   └── Zero_One_Knapsack.c
│
├── Graphs/
│   ├── Adjacency_Matrix.c
│   ├── Bellman_Ford_Shortest_Path.c
│   ├── BFS_Graph_Traversal.c
│   ├── DFS_Graph_Traversal.c
│   ├── Dijkstras_Shortest_Path.c
│   ├── Kruskals_MST.c
│   └── Prims_MST.c
│
├── Greedy/
│   ├── Fractional_Knapsack.c
│   ├── Huffman_Coding.c
│   └── Job_Sequencing_With_Deadlines.c
│
├── Linked_List/
│   ├── Circular_Linked_List.c
│   ├── Doubly_Linked_List.c
│   └── Singly_Linked_List.c
│
├── Searching/
│   ├── Binary_Search.c
│   └── Linear_Search.c
│
├── Sorting/
│   ├── Bubble_Sort.c
│   ├── Insertion_Sort.c
│   ├── Merge_Sort.c
│   ├── Quick_Sort.c
│   ├── Radix_Sort.c
│   └── Selection_Sort.c
│
├── Stack_And_Queue/
│   ├── Circular_Queue.c
│   ├── Linear_Queue.c
│   └── Stack_Operations.c
│
├── String_Matching/
│   └── Rabin_Karp.c
│
├── Trees/
│   ├── Tree_Data_Structure.c
│   └── Tree_Traversal.c
│
├── LICENSE
├── Makefile
└── README.md
```

---

## Compilation and Execution

Each program can be compiled independently with GCC or Clang.

### Example (Linux / macOS)

```bash
cd Sorting
gcc -std=c11 -Wall -Wextra Quick_Sort.c -o Quick_Sort
./Quick_Sort
```

### Example (Windows PowerShell)

```powershell
cd Sorting
gcc -std=c11 -Wall -Wextra .\Quick_Sort.c -o Quick_Sort.exe
.\Quick_Sort.exe
```

For stricter warning detection:

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic Quick_Sort.c -o Quick_Sort
```

---

## Complexity Reference

| Algorithm                        |       Best |    Average |      Worst |   Aux Space |
| -------------------------------- | ---------: | ---------: | ---------: | ----------: |
| Bubble Sort                      |       O(n) |      O(n²) |      O(n²) |        O(1) |
| Insertion Sort                   |       O(n) |      O(n²) |      O(n²) |        O(1) |
| Selection Sort                   |      O(n²) |      O(n²) |      O(n²) |        O(1) |
| Merge Sort                       | O(n log n) | O(n log n) | O(n log n) |        O(n) |
| Quick Sort                       | O(n log n) | O(n log n) |      O(n²) |    O(log n) |
| Radix Sort                       |      O(nk) |      O(nk) |      O(nk) |    O(n + k) |
| Linear Search                    |       O(1) |       O(n) |       O(n) |        O(1) |
| Binary Search                    |       O(1) |   O(log n) |   O(log n) |        O(1) |
| BFS / DFS (Adjacency Matrix)     |      O(V²) |      O(V²) |      O(V²) |        O(V) |
| Prim's MST (Adjacency Matrix)    |      O(V²) |      O(V²) |      O(V²) |        O(V) |
| Kruskal's MST (DSU)              | O(E log E) | O(E log E) | O(E log E) |    O(V + E) |
| Dijkstra's Shortest Path         |      O(V²) |      O(V²) |      O(V²) |        O(V) |
| Bellman-Ford Shortest Path       |       O(E) |      O(VE) |      O(VE) |        O(V) |
| Fractional Knapsack              | O(n log n) | O(n log n) | O(n log n) |        O(n) |
| Job Sequencing with Deadlines    | O(n log n) |      O(n²) |      O(n²) |        O(n) |
| Huffman Coding                   | O(n log n) | O(n log n) | O(n log n) |        O(n) |
| 0/1 Knapsack (DP)                |      O(nW) |      O(nW) |      O(nW) |       O(nW) |
| Optimal Binary Search Tree       |      O(n³) |      O(n³) |      O(n³) |       O(n²) |
| Matrix Chain Multiplication      |      O(n³) |      O(n³) |      O(n³) |       O(n²) |
| Longest Common Subsequence (LCS) |      O(mn) |      O(mn) |      O(mn) |       O(mn) |
| N-Queens (Backtracking)          |      O(n!) |      O(n!) |      O(n!) |        O(n) |
| Graph Coloring (Backtracking)    |      O(mV) |     O(m^V) |     O(m^V) |        O(V) |
| TSP (LC Branch and Bound)        |      O(n²) |     Pruned |      O(n!) |       O(n²) |
| Rabin-Karp String Matching       |   O(n + m) |   O(n + m) |      O(nm) |        O(1) |

---

## Requirements

- **C compiler:** GCC or Clang
- **C standard:** C11
- **Supported environments:** Windows, Linux, and macOS
- **Shell:** PowerShell, CMD, Bash, or Zsh

No external libraries are required.

---

## Contributing

Contributions, bug fixes, optimisations, and additional algorithm implementations are welcome.

For changes:

```bash
git checkout -b feature/your-feature
git add .
git commit -m "feat: improve algorithm implementation"
git push origin feature/your-feature
```

Then open a Pull Request with a clear description of the changes.
