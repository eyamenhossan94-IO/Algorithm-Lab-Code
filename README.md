# Algorithm-Lab-Code

This repository contains beginner-friendly C implementations of common
searching, sorting, and graph algorithms.

## Included algorithms

- Searching: binary search and linear search
- Sorting: bubble, insertion, selection, heap, merge, quick, and radix sort
- Graphs: breadth-first search, depth-first search, topological sorting,
  strongly connected components, and edge classification

## Build

A C11 compiler is required. From the repository root, compile an individual
program with:

```bash
gcc -std=c11 -Wall -Wextra -pedantic "BFS.c" -o bfs
```

Replace `BFS.c` and `bfs` with the desired source and output names.

## Complexity Reference

| File | Category | Time Complexity | Space | Notes |
| --- | --- | --- | --- | --- |
| `Linear searcch.c` | Searching | `O(n)` | `O(1)` | Works on unsorted arrays |
| `Binary search.c` | Searching | `O(n^2)` sort + `O(log n)` | `O(1)` | Sorts input before binary search |
| `Bubble sort.c` | Sorting | `O(n^2)` | `O(1)` | In-place, stable |
| `Insertion sort.c` | Sorting | `O(n^2)` (`O(n)` best) | `O(1)` | In-place, stable |
| `Selection sort.c` | Sorting | `O(n^2)` | `O(1)` | In-place |
| `Merge sort.c` | Sorting | `O(n log n)` | `O(n)` | Divide and conquer, stable |
| `Quick sort.c` | Sorting | `O(n log n)` avg, `O(n^2)` worst | `O(log n)` | In-place partition |
| `Heap.c` | Sorting | `O(n log n)` | `O(1)` | Binary heap sort |
| `radix.c` | Sorting | `O(d * (n + k))` | `O(n + k)` | Supports negative integers via offset |
| `BFS.c` | Graph | `O(V^2)` (matrix) | `O(V^2)` | Shortest unweighted path |
| `DFS.c` | Graph | `O(V^2)` (matrix) | `O(V^2)` | Traversal and path finding |
| `Topological with dag.c` | Graph | `O(V^2)` (matrix) | `O(V^2)` | Cycle detection and DAG ordering |
| `SCC.c` | Graph | `O(V^2)` (matrix) | `O(V^2)` | Kosaraju's algorithm |
| `edge classification.c` | Graph | `O(V^2)` (matrix) | `O(V^2)` | Tree, back, forward, cross edges |

## Note

The programs are focused on learning and validate vertex/array bounds before processing input.