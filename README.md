# C++ Algorithms Coursework

A selection of 2023 CS323 coursework implementations recovered from Sadman
Saquib's local files. Each source is a standalone demonstration with its own
`main()` and embedded or randomly generated input.

| Source | Topic |
| --- | --- |
| `stable_matching.cpp` | Gale-Shapley preference matching and proposal trace |
| `merge_sort.cpp` | Recursive divide-and-conquer sorting |
| `median_selection.cpp` | Median-of-medians selection experiment with built-in cases |
| `graph_traversal.cpp` | Fixed-size BFS/DFS and reachability-intersection experiment |
| `weighted_interval_scheduling.cpp` | Dynamic programming with solution reconstruction |
| `longest_common_subsequence.cpp` | Dynamic programming for subsequence length |
| `knapsack.cpp` | 0/1 knapsack dynamic programming |

## Build and run

Requires GCC or another compiler supporting GNU C++17; Make builds each file
separately. Some coursework arrays use GNU variable-length-array extensions.

```sh
make
./build/merge_sort
./build/stable_matching
./build/weighted_interval_scheduling
```

Or compile a single example on Windows with MinGW:

```sh
g++ -std=gnu++17 src/merge_sort.cpp -o merge_sort.exe
./merge_sort.exe
```

The merge-sort example prints the integers 1 through 9 in sorted order. The
three dynamic-programming demonstrations generate their own inputs, so exact
output varies between runs.

## Coursework scope

These are archived learning implementations, not a general-purpose library.
The graph example uses fixed sizes and is not a complete general SCC solver.
Median selection is experimental; its own cases should be checked before
reusing it. Merge sort assumes a nonempty input vector. Broader input validation
and exhaustive correctness/performance claims are outside this archive.

Only student-number comments and source filenames were changed for export.
Duplicate/debug revisions were omitted. Standard algorithms and course
pseudocode retain their educational context; see [source notes](SOURCE_NOTES.md).
