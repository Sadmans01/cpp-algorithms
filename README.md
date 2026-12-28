# C++ Algorithms

A collection of C++ implementations from CS323 in 2023, covering sorting,
matching, graph traversal, selection, and dynamic programming.

Each file is a standalone program with its own input example and `main()` function.

## Algorithms

| File | What it demonstrates |
| --- | --- |
| `stable_matching.cpp` | Gale-Shapley matching with a trace of proposals and rejections |
| `merge_sort.cpp` | Recursive sorting by splitting and merging lists |
| `median_selection.cpp` | Median-of-medians selection with built-in test cases |
| `graph_traversal.cpp` | BFS, DFS, and a reachability-intersection example |
| `weighted_interval_scheduling.cpp` | Maximum-weight compatible intervals and solution reconstruction |
| `longest_common_subsequence.cpp` | Dynamic programming to find an LCS length |
| `knapsack.cpp` | Dynamic programming for the 0/1 knapsack problem |

## Build and run

Requires a compiler supporting GNU C++17 and Make.

```sh
make
./build/merge_sort
./build/stable_matching
./build/weighted_interval_scheduling
```

You can also compile one program at a time:

```sh
g++ -std=gnu++17 src/merge_sort.cpp -o merge_sort
./merge_sort
```

The merge-sort example prints `1 2 3 4 5 6 7 8 9`. The scheduling, LCS, and
knapsack programs generate their inputs, so their output varies between runs.

Examples use fixed-size or generated inputs. See [implementation notes](SOURCE_NOTES.md)
for details about the graph and selection programs.

## Matrix layout example

The [matrix layout example](examples/matrix-layout/README.md) compares row-major
and column-major filling and validates the supplied matrix size. This CS316
project was built with Arooj Manzar in 2023.

## Sample output

Running `./build/merge_sort` prints:

```text
Sorted list: 1 2 3 4 5 6 7 8 9
```
