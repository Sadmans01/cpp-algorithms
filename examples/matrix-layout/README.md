# Matrix Layout Example

A C++ program comparing row-major and column-major filling of a matrix stored
in a one-dimensional array. Built for CS316 in 2023 by Sadman Saquib and
Arooj Manzar.

From the repository root:

```sh
make build/matrix_layout
cd examples/matrix-layout
../../build/matrix_layout
```

Each line of `data.txt` starts with a row count and column count, followed by
the values. For `2 3 1 2 3 4 5 6`, the program displays:

```text
Row Major:
1 2 3
4 5 6

Column Major:
1 3 5
2 4 6
```

The second sample line has too few values and demonstrates the input-size
check. Results for valid lines are also saved to `ArrayOutput.txt`.
