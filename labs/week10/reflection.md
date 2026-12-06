# Week 10 Reflection

1. Draw a left rotation when the pivot has a **nonempty left subtree** B. Why must B become the old root's right subtree?

```text
     A                    P
    / \                  / \
   x   P      ->        A   y
      / \              / \
     B   y            x   B
```

Every key in B is bigger than A (B is in A's right subtree) and smaller than P (B is P's left subtree). After the rotation P's left slot is taken by A, so B needs a new place. A's right slot just became free (it used to hold P), and that's exactly the range B belongs in: bigger than A, inside P's left side. If B were dropped, those nodes would be lost (a leak, and the size would be wrong). If it went anywhere else, the BST order would break.

2. Why must the old root's cached height be refreshed before the promoted pivot's height?

After the rotation, the old root A is a child of P. P's height is computed from its children's heights, and one of those is A. If I refreshed P first, it would use A's old height (from when A was above P) and come out wrong. So the lower node goes first, then the upper one.

3. Give one LR and one RL insertion sequence; identify each individual rotation.

LR: insert 30, 10, 20.
- 30 gets left child 10, and 10 gets right child 20. At 30 the balance is +2, and at 10 it is -1, so it's left-right.
- rotate_left at 10: now 30 -> 20 -> 10 is a straight left chain.
- rotate_right at 30: 20 becomes the root with 10 and 30.

RL: insert 10, 30, 20.
- 10 gets right child 30, and 30 gets left child 20. At 10 the balance is -2, and at 30 it is +1, so it's right-left.
- rotate_right at 30: 10 -> 20 -> 30 is a straight right chain.
- rotate_left at 10: 20 becomes the root with 10 and 30.

4. Why is checking only the root's balance factor not enough?

The root can be balanced while a node deeper down isn't. For example, the root can have two subtrees of height 3 (balance 0), while inside the left subtree one node has a child of height 2 on one side and nothing on the other (balance 2). The AVL height guarantee comes from every node being balanced, so validate() checks every node. It also checks each cached height against the real height, because rebalance() makes its decisions from the cached heights.

5. State worst-case time and auxiliary space for AVL search and recursive insert. Why does a constant-time rotation not make insertion constant-time?

The height is always O(log n), at most about 1.44 log2 n.
- Search (contains): O(log n) time, O(1) extra space because it's a loop.
- Insert: O(log n) time, and O(log n) stack space because insert_at is recursive.

One rotation only changes a few pointers, so it's O(1). But insert first has to walk down O(log n) levels to find where the key goes, and then on the way back up it refreshes and checks the balance at each of those levels. The walk is what costs log n, not the rotation.

6. Why can AVL deletion require more than one ancestor to be rebalanced?

In insertion, a rotation brings the subtree back to the height it had before the insert, so the ancestors above don't notice any change and at most one fix is needed. In deletion, the subtree was already shorter on one side, and the rotation that fixes it can leave the subtree one level shorter than before. Then the parent might become unbalanced, and after fixing that, its parent might too, all the way up. So deletion can need a rotation at every level, O(log n) of them.

**Two additional tests implemented:**

- Test A: test_middle_subtrees inserts 50 30 70 20 40 60 80 10 35 45 33 32 31. Inserting 33 causes an LR case at 50: rotate_left at 30 moves the middle subtree 35 over to 30's right, then rotate_right at 50 moves the middle subtree 45 over to 50's left (I checked this with a debug print). The test checks the invariant after every insert, compares the inorder with a std::set, and checks the height is at most 5.
- Test B: test_descending_and_zigzag inserts 1000 down to 1 (the mirror of the public sorted test) and checks the height stays at most 11. It then inserts from both ends alternately (0, 1000, 1, 999, ...), checking the invariant each time, and checks that duplicates at both ends are rejected without changing the size.
