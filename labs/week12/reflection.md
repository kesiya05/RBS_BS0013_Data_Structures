# Week 12 - Reflection

1. Why must a node distinguish a terminal key from a mere prefix?

Because the same node can be both on someone else's path and the end of a word. After inserting "cart", the nodes for c, a, r and t all exist, but only "cart" is a key. Without the terminal flag, contains("car") would return true just because the path exists. With "car" also inserted, the r node is both the end of "car" and part of the path to "cart", and the flag is the only thing that tells those two situations apart. It's also why starts_with only checks the path but contains checks the flag.

2. Trace deletion of `car` when `cart` still exists. Which nodes remain and why?

- Go down root -> c -> a -> r. At r, terminal is true, so I set it to false and removed = true.
- The r node is no longer terminal, but it still has the child t (for "cart"), so it can't be removed. erase_at returns false and the parent keeps it.
- Going back up, a and c also still have children, so they stay.

No node is freed, only the flag on r changes. All of c, a, r and t remain because they're still the path to "cart". If I then erase "cart", t is unmarked and has no children, so it's freed. Then r is not terminal and has no children left, so it's freed too, and so on up to the root (the root itself is never deleted).

3. Give the lookup and insertion bounds in terms of key length L and alphabet size A, stating assumptions.

Lookup, insert and starts_with are O(L). Each character is one array index into the 26-slot child array, which is O(1) with dense arrays, and there's one step per character. This doesn't depend on how many keys are stored. Insert can allocate up to L new nodes, and each new node's 26 pointers get set to null, so that part is O(L * A) in the worst case. Since A = 26 is a constant it's still O(L). With a sorted map instead of an array, each step would be O(log A).

complete(prefix) is O(L) to reach the prefix, plus visiting every node below it, and each visited node checks all A slots.

4. Estimate the space overhead of 26 child pointers per allocated node. When might a sparse child map be preferable?

A unique_ptr is 8 bytes, so 26 of them is 208 bytes per node, plus the bool, about 216 bytes with padding. Most nodes in a dictionary have 1 or 2 children, so most of those 208 bytes are null pointers. For example "car", "cart" and "cat" need 6 nodes (root, c, a, r, t, t), which is around 1.3 KB for 3 short words.

A sparse map (or a small sorted vector of (letter, child) pairs) only stores the children that exist. It's better when the alphabet is big (Unicode, or all bytes) or the trie is deep and thin with long, mostly unique words. The array is better when nodes are dense, like near the root of a big dictionary, or when lookup speed matters most.

5. Explain why a compressed radix trie may reduce memory use but complicate insertion and deletion.

A radix trie merges chains of single-child nodes into one edge with a string label. For example "cart" and "carts" could be one node with "car" and then an edge "t" and an edge "ts". That cuts down the number of nodes a lot. But insertion now has to compare against partial labels, and when a new word branches in the middle of a label, the edge must be split into two. Deletion has to merge an edge back with its child when a node ends up with only one child and isn't terminal. In my normal trie each node is exactly one letter, so insert and delete never split or merge anything.

## My tests

- test_prefix_key_deletion: with car, cart and carts, delete cart (in the middle). Then delete carts and check the t and s nodes were pruned (starts_with("cart") becomes false) while "car" stays.
- test_invalid_does_not_modify: bad characters and an empty key throw for insert, contains and complete. A failed insert of "do9" leaves nothing behind. Erasing "", a prefix that isn't a key ("do") and a missing longer key ("dogs") all return false.
- test_completion_order: complete("") returns all keys in sorted order with shorter words before their extensions (a, ab, abc, abd, b, ba, zebra), plus prefixes that don't exist.

I also built the tests with -fsanitize=address,undefined (the week 12 script only runs the normal build) and there were no errors.
