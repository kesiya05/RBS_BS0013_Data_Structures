# Week 9 Reflection - BST

1. **Global invariant:** Give one tree that passes immediate parent/child ordering checks but violates the BST invariant.

```text
      50
     /
   30
     \
      60
```

30 < 50 and 60 > 30, so each parent/child pair looks fine. But 60 is in the left subtree of 50, and everything there has to be smaller than 50. A search for 60 would go right at the root and never find it. That's why validate() passes the bounds down from all ancestors: going left from 50 sets upper = 50, so 60 fails.

2. **Pointer semantics:** Explain why Node*& is useful when inserting into an empty tree or deleting the root.

With Node*& the function gets the actual link, not a copy of it. In an empty tree that link is root_ itself, so `node = new Node{key}` sets root_ directly. When deleting the root, `node = child` changes root_ to the child. Without the reference I'd only change a local copy, and root_ (or the parent's left/right) would still point at the old node. The same code works for root_ and for any parent's child pointer, so I don't need special cases or a separate parent pointer.

3. **Deletion trace:** Start with 50,30,70,20,40,60,80. Delete 50 using the inorder successor. Identify exactly which node is freed.

- 50 has two children, so find the smallest key in its right subtree: go right to 70, then left to 60. 60 has no left child, so it's the successor.
- Copy 60 into the root node, so the root now holds 60.
- Delete key 60 from the right subtree (starting at 70): go left from 70, find 60, which is a leaf, so 70's left link becomes null.
- The node that is freed is the original node that held 60 (the left child of 70), not the root node. The root node stays and just gets key 60.

Result: root 60, left 30 (20, 40), right 70 (only 80). Size goes from 7 to 6 once.

4. **Complexity:** State contains, insert and erase costs in h and in n for a well-shaped versus degenerate BST. Distinguish iterative search space from recursive operation space.

All three follow one path from the root, so they're O(h).
- Well-shaped: h is about log2 n, so O(log n).
- Degenerate (a chain): h = n, so O(n).

contains() is a loop, so it only needs O(1) extra space. insert_at and erase_at are recursive, so each level adds a stack frame, which is O(h) space: O(log n) for a good tree and O(n) for a chain. height() and inorder() visit every node, so they're O(n) time with O(h) stack.

5. **Height:** Compare insertion orders [4,2,6,1,3,5,7] and [1,2,3,4,5,6,7]; why does a plain BST not guarantee logarithmic time?

[4,2,6,1,3,5,7] puts 4 at the root and splits the rest evenly, so the height is 3. [1,2,3,4,5,6,7] makes every new key bigger than all before it, so each goes to the right of the last one and the tree is a chain of height 7 (my test checks this). The keys are the same, but the shape depends on insertion order. A plain BST never rebalances, so sorted or almost sorted input makes it a linked list and operations become O(n). That's why balanced trees like AVL exist (week 10).

6. **Ownership and production:** Why is this raw-pointer tree noncopyable? Explain one benefit of std::set<int> in production C++.

The tree owns its nodes and the destructor deletes them. If a default copy were allowed, it would copy only root_, so two trees would share the same nodes, and both destructors would delete them (a double free). Changes in one tree would also show up in the other. Deleting copy and move makes that impossible to write by mistake.

std::set<int> is a balanced tree (usually red-black), so it guarantees O(log n) even for sorted input. It handles memory and copying correctly, has iterators, and is well tested.

## My tests

- root deletion: a root with one child, a root that is a leaf, and a two-child root where the successor has a right child
- duplicates and the extreme keys INT_MIN and INT_MAX, which shows the optional bounds work at the edges
- inserting 65 into the example tree (comparisons 65>50 right, 65<70 left, 65>60 right, then 60's right link gets the new node), height becomes 4
- extension: 2000 random inserts and erases compared with std::set<int>, checking return values, size and inorder each time
