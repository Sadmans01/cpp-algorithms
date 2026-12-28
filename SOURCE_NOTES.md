# Implementation notes

- Each source builds separately because it contains its own `main()`.
- Some examples use GNU variable-length-array extensions; compile with `gnu++17`.
- The graph program demonstrates fixed-size traversal and reachability
  intersection. It does not enumerate all strongly connected components.
- Median selection includes eight built-in cases. Merge sort expects a
  nonempty vector. These examples use the inputs supplied in their source files.
