# Week 8 Reflection - Heap and Priority Queue

1. **Representation.** How can a `std::vector` represent a complete binary tree without storing child pointers?

The position in the vector tells you where the node is in the tree. For index i the parent is (i - 1) / 2, the left child is 2i + 1 and the right child is 2i + 2, so the links are just arithmetic. Since the elements fill 0..size-1 with no gaps, the tree is filled level by level, left to right.

Index table for 10 elements:

| i | parent | left | right |
|---:|---:|---:|---:|
| 0 | - | 1 | 2 |
| 1 | 0 | 3 | 4 |
| 2 | 0 | 5 | 6 |
| 3 | 1 | 7 | 8 |
| 4 | 1 | 9 | (10, doesn't exist) |

parent(0) doesn't mean anything because the root has no parent, and with unsigned numbers (0 - 1) / 2 would wrap around to a huge number, so I only call it for i > 0. Leaves are the indices from size/2 to size-1 (for 10 elements that's 5..9).

2. **Invariant.** State the shape invariant and heap-order invariant separately. Why does satisfying the heap-order invariant not make the whole vector sorted?

Shape: the live elements are exactly indices 0..size-1, so the tree is complete. Order: every parent is >= its children.

The order rule only compares a node with its own parent and children. Two siblings, or nodes in different branches, can be in any order. For example [90, 70, 80, 20, 40, 50, 60] is a valid heap but it isn't sorted (70 comes before 80, and 20 before 40).

3. **Complexity.** Explain why sift-up and sift-down inspect at most `Θ(log n)` tree levels. Also state the vector-reallocation qualification for an individual `push()`.

Each step of sift-up moves one level up and each step of sift-down moves one level down, so they follow one path between the root and a leaf. A complete tree with n nodes has height floor(log2 n), so that's at most about log2 n swaps.

The qualification is that push_back can sometimes run out of capacity and reallocate, copying all n elements (Θ(n) for that one push). Because the vector grows by doubling, that cost is amortized O(1), so the heap repair is still O(log n) and push is O(log n) amortized.

Trace of push 85 into [90, 70, 80, 20, 40, 50, 60]:
- append: [90, 70, 80, 20, 40, 50, 60, 85] (85 at index 7, parent is index 3 = 20)
- 85 > 20, swap: [90, 70, 80, 85, 40, 50, 60, 20] (85 at index 3, parent is index 1 = 70)
- 85 > 70, swap: [90, 85, 80, 70, 40, 50, 60, 20] (85 at index 1, parent is index 0 = 90)
- 85 < 90, stop.

Trace of pop from [90, 70, 80, 20, 40, 50, 60]:
- move last to root: [60, 70, 80, 20, 40, 50]
- children 70 and 80, bigger is 80, swap: [80, 70, 60, 20, 40, 50] (60 at index 2)
- child of index 2 is index 5 = 50, 60 > 50, stop. Result [80, 70, 60, 20, 40, 50].

4. **Heapify.** Why can bottom-up heap construction run in `Θ(n)` even though one sift-down can cost `O(log n)`?

Most nodes are near the bottom, and a node can only sift down as far as its height. About half the nodes are leaves and need no work, a quarter can move 1 level, an eighth 2 levels, and so on. Adding it up gives n/4 * 1 + n/8 * 2 + n/16 * 3 + ..., which is less than n. Only the root can move log n levels. Calling push n times would cost O(n log n), because new elements start at the bottom and can travel all the way up.

5. **Library comparison.** Give one reason to use `std::priority_queue` in production code and one reason implementing `BinaryHeap` is pedagogically useful.

Both give the same priority queue operations: push, top, pop, empty and size. My heap also shows its storage(), so you can see the array layout. std::priority_queue hides the container, and you can only reach the top.

Production: std::priority_queue is tested, works for any type, and takes a comparator (for example std::greater<int> gives a min-heap), so there's no reason to write it again.

Learning: writing it myself showed why the array layout works, why push and pop are O(log n), why heapify is Θ(n), and why you can't quickly search for an arbitrary value in a heap (the order rule doesn't tell you which branch to look in, so a search is O(n)).

## My tests

I added three tests in tests/test_binary_heap.cpp:
- negative values, where the last parent (index 2 in a 6-element heap) has only a left child, checking the invariant after every pop
- alternating push and pop, including pop on an empty heap throwing out_of_range
- 200 values built with heapify, checking that repeated top + pop never goes up
