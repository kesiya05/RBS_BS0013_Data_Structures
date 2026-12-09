# Week 13 standalone C++20 examples

These are supplementary, independent demonstrations, not lab solutions. Compile one file at a time: `g++ -std=c++20 -Wall -Wextra -pedantic FILE.cpp -o demo && ./demo`.

- [01_node_layout.cpp](01_node_layout.cpp) — Multi-key node representation. A sorted key array defines one more child interval than key slots.
- [02_separator_intervals.cpp](02_separator_intervals.cpp) — Separator intervals. This fixed example uses nonmatching keys; exact equality is a stored-key match in the course B-tree.
- [03_lower_bound.cpp](03_lower_bound.cpp) — In-node binary search primitive. Observe the standard-library search primitive on an ordinary vector, without implementing tree lookup.
- [04_median_position.cpp](04_median_position.cpp) — Median position. Identify the median without implementing a split.
- [05_unique_ptr_ownership.cpp](05_unique_ptr_ownership.cpp) — Unique ownership transfer. Moving transfers ownership; it does not duplicate the owned object.
- [06_occupancy_checks.cpp](06_occupancy_checks.cpp) — Local occupancy check. Check a nonroot occupancy condition in isolation.
- [07_page_capacity.cpp](07_page_capacity.cpp) — Hypothetical page capacity. The layout is hypothetical, not sizeof a C++ node.
- [08_range_lookup.cpp](08_range_lookup.cpp) — Ordered range query in STL. A standard ordered container supplies range operations; std::set is not required to be a B-tree.

## Version 2 optional independent experiments

- [09_comparison_counting.cpp](09_comparison_counting.cpp) — Instrument comparison counts. Candidate 15, linear 8; binary count depends on implementation (normally 3). Counts comparator calls only, not equality or elapsed time.
- [10_cache_locality.cpp](10_cache_locality.cpp) — Sequential versus shuffled access. All checksums equal 549755289600. Compile with -O2 for meaningful timing; alternating order and repeated trials reduce bias but do not control all cache/CPU effects.
- [11_binary_page_layout.cpp](11_binary_page_layout.cpp) — Explicit little-endian record encoding. Prints 12345678 in hexadecimal. This is portable explicit byte encoding, not serializing a C++ object or implementing disk pages.
- [12_ordered_container_range.cpp](12_ordered_container_range.cpp) — Ordered versus unordered range lookup. Prints 4 6 8 10 and counts 4, 4. Ordered lookup O(log n + K), full unordered scan O(n); no specific std::set implementation is mandated.
