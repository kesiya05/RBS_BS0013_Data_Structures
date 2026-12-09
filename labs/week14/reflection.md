# Week 14 reflection
Name your compiler/version, build mode and environment:

<!-- table start -->
Compiler: g++ (Ubuntu 13.3.0-6ubuntu2~24.04.1) 13.3.0. Build: CMake Release (-O3 -DNDEBUG). Environment: Linux x86_64, GitHub Codespace.

| n | Index | Median build (µs) | Median lookup (µs) | Median insertion (µs) |
|---|---|---|---|---|
| 1000 | linear_vector | 992.66 | 497.79 | 90.91 |
| 1000 | sorted_vector | 83.36 | 129.02 | 21.82 |
| 1000 | set | 84.06 | 131.70 | 16.68 |
| 1000 | unordered_set | 60.49 | 24.36 | 14.13 |
| 5000 | linear_vector | 4223.76 | 3814.87 | 352.81 |
| 5000 | sorted_vector | 704.37 | 165.74 | 60.66 |
| 5000 | set | 554.07 | 182.54 | 19.40 |
| 5000 | unordered_set | 140.01 | 24.96 | 24.35 |
| 10000 | linear_vector | 12190.59 | 3264.68 | 437.20 |
| 10000 | sorted_vector | 1604.07 | 140.14 | 81.78 |
| 10000 | set | 1012.77 | 187.70 | 17.29 |
| 10000 | unordered_set | 289.31 | 26.24 | 5.01 |
<!-- table end -->

Each timing is the median of 3 trials. "build" is n incremental inserts into an empty index, "lookup" is 2,000 contains() calls (1,000 hits and 1,000 misses), and "insertion" is 200 new negative keys added after the build. Generating the data and printing aren't timed. The raw output is in benchmark_output.txt.

1. State membership and incremental insertion bounds (including average/worst distinctions) for each index; what invariant enables binary search?

| Index | contains | insert |
|---|---|---|
| LinearIndex (unsorted vector) | O(n) | O(n): the duplicate check scans everything, push_back is amortized O(1) |
| SortedIndex (sorted vector) | O(log n) | O(n): lower_bound is O(log n), but vector::insert shifts every element after the position |
| TreeIndex (std::set) | O(log n) worst case | O(log n) worst case (balanced tree) |
| HashIndex (std::unordered_set) | O(1) average, O(n) worst | O(1) average, O(n) worst (all keys in one bucket, or a rehash moving every element) |

Building with n inserts costs O(n^2) for both vectors, O(n log n) for the set, and O(n) on average for the hash set.

Binary search only works because SortedIndex keeps its keys strictly increasing at all times. insert puts the key exactly where lower_bound says, and refuses equal keys. Because of that, one comparison with the middle element tells you which half the key must be in.

2. Compare observed timings with theory. Explain locality, allocation, cache and shared-machine noise. Why is this not proof of a complexity class?

Mostly the trends match the theory. The linear build went from 4,224 µs at n=5,000 to 12,191 µs at n=10,000, about 2.9 times for twice the data, so it grows much faster than linearly (a quadratic build would be about 4 times). The linear lookups grew a lot from 1,000 to 5,000 (498 to 3,815 µs), but the 10,000 run (3,265 µs) was actually a bit faster than 5,000, which is noise from the shared Codespace, not real behaviour. The n=1,000 linear build also jumped from 144 µs in the first run (inside the check script) to 993 µs in the full run, again noise. The sorted vector and set lookups stay between about 129 and 188 µs at all sizes, because log n only goes from about 10 to 13. The hash set has the fastest lookups at every size (about 24 to 26 µs) and stays flat.

Some results show more than just O(): the sorted vector is about as fast as the set at small sizes, even though its insert is O(n). Shifting a few thousand ints with memmove is very fast because the memory is contiguous and fits in cache. Each set node is a separate allocation with three pointers, so the set is slower per step than the O() suggests, because of new calls and cache misses from pointer chasing. At 10,000 the sorted vector's 200 inserts get slower than the set's, because the shifting starts to dominate.

The numbers come from one run on a shared Codespace, three trials per point, and the indexes always run in the same order (so later ones might benefit from a warm cache). Timings depend on the CPU, the cache sizes, the compiler and other load on the machine. Three sizes can show a trend, but they can't prove how a function grows for all n, and constant factors can hide the asymptotic behaviour at these sizes. So it's evidence, not proof.

3. Which index would you choose for read-mostly exact membership, frequent updates, or ordered ranges? What assumptions could change your answer?

- Read-mostly exact membership: unordered_set had the fastest lookups. A sorted vector is also a good choice if the data is built once (sort once) and then only read. It uses less memory and is cache friendly, and binary search on it was close to the set.
- Frequent updates: unordered_set again (O(1) average insert), or std::set if the worst case must be guaranteed. The sorted vector is bad here because every insert shifts on average half the elements.
- Ordered ranges: std::set (lower_bound and then walk the iterators), or a sorted vector if updates are rare. unordered_set has no order, so a range query would need to scan everything.

What could change the answer: if the keys could be chosen by an attacker or hash badly, the hash set can fall to O(n). If memory is tight, the vectors are much smaller than node-based containers. If n stays very small (say under 50), even the linear vector is fine and the simplest. If the worst case latency matters, std::set gives guaranteed log n while the hash set can have an occasional slow rehash.

4. How would bulk sorting change construction? What happens to a saved vector iterator on reallocation?

Instead of n sorted inserts (O(n^2) because of shifting), I could push_back all the keys, call std::sort, then std::unique + erase to remove duplicates. That's O(n log n) in total and would make the sorted vector's build time much better. The benchmark measures incremental inserts on purpose, so it doesn't show that.

When a vector reallocates, it allocates a new block, moves the elements there and frees the old block, so any saved iterator, pointer or reference into it becomes invalid (dangling). Using it would be undefined behaviour. vector::insert in the middle also invalidates iterators at or after the insert position, even without a reallocation. This is the same thing as reallocation_demo in week 3.

5. Identify one earlier lab and describe its representation, invariant, ownership, operation complexity and one test you can defend.

Week 8 binary heap.
- Representation: a max-heap stored in a std::vector, where the tree is implied by the indices (parent (i-1)/2, children 2i+1 and 2i+2).
- Invariant: shape (elements fill 0..size-1, so the tree is complete) and order (every parent >= its children). It doesn't mean the vector is sorted.
- Ownership: the vector owns the ints, so there are no raw pointers and nothing to free by hand.
- Complexity: top is O(1), push and pop are O(log n) because sift-up and sift-down follow one root-to-leaf path, and heapify is Θ(n). push_back can sometimes reallocate (amortized O(1)).
- Test: test_non_increasing_property builds a heap from 200 mixed values with heapify, then pops everything and checks that each top is <= the previous one. If the heap order were broken anywhere, a bigger value would come out later and the test would fail.

## My tests

In tests/test_indexes.cpp I added these checks for all four indexes:
- contains doesn't insert anything
- INT_MIN and INT_MAX are accepted, and duplicates of them and of a negative key are rejected
- 300 mixed keys, where insert must return true exactly when contains was false before, and false for the second insert of the same key

I also added a separate check_sorted_order test: inserting 100 down to -100 into SortedIndex (so every insert goes to the front), then finding every key with binary search and missing keys just outside both ends. The tests also pass with -fsanitize=address,undefined.
