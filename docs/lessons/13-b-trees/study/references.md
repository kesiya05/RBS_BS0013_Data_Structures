# Annotated references

## Foundations

- [Pat Morin — External Memory Searching](https://opendatastructures.org/newhtml/ods/latex/btree.html) — Free textbook; compare block transfers with the RAM model. Note its notation differs from the course.
- [Open Data Structures (C++ edition)](https://opendatastructures.org/ods-cpp/) — Review B-trees, randomized structures and C++ representations.
- [CLRS — Introduction to Algorithms, 4th ed.](https://mitpress.mit.edu/9780262046305/introduction-to-algorithms/) — Textbook B-tree chapter; use minimum degree t and split-before-descent. Full text may require library access.

## Tools

- [USFCA B-tree visualization](https://www.cs.usfca.edu/~galles/visualization/BTree.html) — Try deletion and compare its order/capacity convention with ours.
- [USFCA B+ tree visualization](https://www.cs.usfca.edu/~galles/visualization/BPlusTree.html) — Explore dynamic insertion, leaf splits and linked leaves.
- [SQLite Fiddle](https://sqlite.org/fiddle/) — Browser experiment; transient database, no server installation; optional experimental service.

## Databases

- [SQLite query plans](https://sqlite.org/eqp.html) — Interpret SCAN, SEARCH and covering indexes; output may vary by version.
- [SQLite database file format](https://www.sqlite.org/fileformat.html) — Inspect page headers, cell arrays and overflow pages.
- [SQLite DBSTAT virtual table](https://sqlite.org/dbstat.html) — Measure page organization; feature is compile-time dependent.
- [PostgreSQL B-tree implementation](https://www.postgresql.org/docs/17/btree.html) — Understand page splits and implementation variants.
- [PostgreSQL pageinspect](https://www.postgresql.org/docs/current/pageinspect.html) — Read about bt_metap, bt_page_stats and bt_page_items; local inspection needs suitable privileges.
- [CMU 15-445/645 — archived schedule](https://15445.courses.cs.cmu.edu/fall2025/schedule.html) — Storage, memory management, indexes and filters; choose the lectures by title.
- [CMU B+ tree project (2025)](https://15445.courses.cs.cmu.edu/fall2025/project2/) — Advanced example of a database systems implementation, not a BS0013 assignment.

## C++

- [Abseil B-tree design](https://abseil.io/about/design/btree) — Compare locality and stability trade-offs with node-based ordered containers.
- [Abseil containers guide](https://abseil.io/docs/cpp/guides/container) — Check API and invalidation contracts; no installation required.
- [cppreference — std::lower_bound](https://en.cppreference.com/w/cpp/algorithm/lower_bound) — Understand sorted ranges and comparison complexity.
- [cppreference — std::unique_ptr](https://en.cppreference.com/w/cpp/memory/unique_ptr) — Review move-only ownership.

## Advanced

- [RocksDB overview](https://github.com/facebook/rocksdb/wiki/RocksDB-Overview) — Read about memtables, sorted files and the write path.
- [RocksDB compaction](https://github.com/facebook/rocksdb/wiki/Compaction) — Explain read, write and space amplification trade-offs.
- [SQLite R*Tree module](https://sqlite.org/rtree.html) — Read about rectangle overlap and multidimensional indexing.

## History

- [Bayer and McCreight (1972), Organization and Maintenance of Large Ordered Indexes](https://doi.org/10.1007/BF00288683) — Foundational B-tree paper; publisher access may be restricted.
- [Comer (1979), The Ubiquitous B-Tree](https://doi.org/10.1145/356770.356776) — Historical survey; publisher access may be restricted.
