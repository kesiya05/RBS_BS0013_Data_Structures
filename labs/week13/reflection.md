# Week 13 - Reflection

1. Trace insertion of 10, 20, 5, 6 into a B-tree with minimum degree t=2. Which key is promoted and what do the resulting children contain?

With t = 2 a node holds at most 2t - 1 = 3 keys.
- insert 10: root [10]
- insert 20: root [10 | 20]
- insert 5: root [5 | 10 | 20], which is now full
- insert 6: the root is full, so before going down I make a new empty root and split the old one. The key at index t - 1 = 1, which is 10, is promoted. The left node keeps [5] and the new right node gets [20]. Now the root is [10], and 6 < 10, so it goes left. The leaf [5] isn't full, so 6 is placed in sorted order.

Result: root [10], children [5 | 6] and [20]. My test checks this: page_visits(10) == 1 (10 is in the root), page_visits(6) == 2 and page_visits(20) == 2, and the height is 2.

2. Explain why an internal-node split must move **t child pointers** to the right sibling, not only t−1 pointers.

A node with k keys has k + 1 children. The full node has 2t - 1 keys and 2t children. After the split the left node keeps t - 1 keys, so it needs t children. One key goes up to the parent. The right node gets the other t - 1 keys, so it also needs t - 1 + 1 = t children. t + t = 2t, so every child ends up somewhere. If only t - 1 pointers moved, one child would either be lost (in my code resize(t) would destroy it through its unique_ptr) or the left node would have too many children, and the "k keys, k + 1 children" invariant would break.

3. Calculate minimum and maximum nonroot key counts and maximum child counts for t=2 and t=8.

| t | min keys (t-1) | max keys (2t-1) | max children (2t) |
|---:|---:|---:|---:|
| 2 | 1 | 3 | 4 |
| 8 | 7 | 15 | 16 |

An internal non-root node also has at least t children (2 for t = 2, 8 for t = 8).

4. After inserting at least ten distinct keys, record height and some successful and unsuccessful page_visits results. What precisely do these logical visits count?

I inserted 10, 20, 5, 6, 12, 30, 7, 17, 3, 25, 1, 40 with t = 2: size 12, height 3.

| key | contains | page_visits |
|---:|---|---:|
| 10 | yes | 1 |
| 6 | yes | 2 |
| 17 | yes | 3 |
| 1 | yes | 3 |
| 40 | yes | 3 |
| 8 | no | 3 |
| 100 | no | 3 |
| -5 | no | 3 |

page_visits counts how many nodes the search looks at, starting from the root and stopping either at the node that has the key or at a leaf. A key stored higher up is found in fewer visits. A missing key always goes all the way to a leaf, so it always equals the height. In a disk-based B-tree each node would be one page, so this is the number of page reads, but here it's only a count. Nothing is read from disk, and the comparisons inside each node aren't counted.

5. Compare B-tree and B+ tree range scans. Where do records or record references appear in a conventional B+ tree?

In a B-tree, keys (and their records) are stored in every level. So a range scan has to do an in-order walk that goes up and down between internal nodes and leaves. In a B+ tree, internal nodes only hold copies of keys used as separators for routing, and all the records (or pointers to them) are in the leaves. The leaves are linked left to right, so a range scan finds the first key once and then just follows the leaf links in order. That's why databases use B+ trees for indexes. Because the internal nodes are smaller, more of them fit in a page, so the fanout is higher too.

6. Explain the effect of checking for duplicates **after** rather than before a root split. Why does the lab contract reject duplicates first?

My insert splits full nodes on the way down, before it knows whether the key is already there. If the duplicate check came later, inserting a key that already exists into a tree with a full root would still split the root and make the tree one level taller, even though no key was added and insert returns false. The contract says a duplicate must not change the tree. So insert calls contains() first, which only reads, and returns false before anything is split. My test checks this: with a full root [1 | 2 | 3], insert(2) returns false and the height stays 1. The cost is one extra search, which is O(height).

## My tests

- the worked trace 10, 20, 5, 6: height goes from 1 to 2, 10 is in the root, 6 and 20 are one level down
- duplicate into a full root: returns false, size and height don't change
- 200 negative keys inserted in descending order with t = 3, invariants_hold() after every insert, and keys_in_order() matches -199..0
- extension: the same 100 keys with t = 2 and t = 8. t = 2 gave height 5 and at most 5 page visits, and t = 8 gave height 2 and at most 2. Fewer visits doesn't automatically mean faster on a real machine, though. Each node in the t = 8 tree has up to 15 keys to search through (more comparisons per node), and in memory there's no disk read to save. With real disk pages the visit count matters much more, because one read takes far longer than comparing keys inside a page.

The week 13 script only runs the normal build, so I also built the tests with -fsanitize=address,undefined. It passed with no errors.
