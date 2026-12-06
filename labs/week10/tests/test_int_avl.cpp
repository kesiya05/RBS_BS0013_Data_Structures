#include "int_avl.hpp"
#include <cassert>
#include <climits>
#include <iostream>
#include <set>
#include <vector>

void check_case(std::vector<int> keys, std::vector<int> expected) {
    IntAVL tree;
    for (int key : keys) {
        assert(tree.insert(key));
        assert(tree.check_invariant());
    }
    assert(tree.inorder() == expected);
    assert(tree.size() == expected.size());
    assert(tree.height() <= 2);
    for (int key : expected) assert(tree.contains(key));
    assert(!tree.contains(999));
}

// my tests

// longer sequence where the rotations move nonempty middle subtrees.
// 50 30 70 20 40 60 80 is a full tree, then 35 and 45 go under 40 and 10 under 20,
// then 33 makes the left side of 30 too tall (LR case at 30 with 40 having both children)
void test_middle_subtrees() {
    IntAVL t;
    std::vector<int> keys{50,30,70,20,40,60,80,10,35,45,33,32,31};
    std::set<int> seen;
    for (int k : keys) {
        assert(t.insert(k));
        seen.insert(k);
        assert(t.check_invariant());
    }
    assert(t.inorder() == std::vector<int>(seen.begin(), seen.end()));
    assert(t.size() == keys.size());
    // 13 nodes: an AVL tree this size has height at most 5
    assert(t.height() <= 5);
}

// descending and zigzag inputs that would make a plain BST a chain
void test_descending_and_zigzag() {
    IntAVL down;
    for (int k = 1000; k >= 1; --k) assert(down.insert(k));
    assert(down.check_invariant() && down.size() == 1000);
    assert(down.height() <= 11);   // perfect tree needs 10, AVL is at most ~1.44 log2 n

    IntAVL zig;
    for (int i = 0; i < 50; ++i) {
        assert(zig.insert(i));
        assert(zig.insert(1000 - i));
        assert(zig.check_invariant());
    }
    assert(zig.size() == 100);
    assert(!zig.insert(0) && !zig.insert(1000) && zig.size() == 100);
}

int main() {
    IntAVL empty;
    assert(empty.check_invariant() && empty.height() == 0);
    assert(!empty.contains(10));
    check_case({30,20,10}, {10,20,30}); // LL
    check_case({10,20,30}, {10,20,30}); // RR
    check_case({30,10,20}, {10,20,30}); // LR
    check_case({10,30,20}, {10,20,30}); // RL
    IntAVL t;
    for (int k=1;k<=127;++k) { assert(t.insert(k)); assert(t.check_invariant()); }
    assert(t.height() <= 8);
    assert(t.size() == 127);
    assert(!t.insert(64) && t.size()==127 && t.check_invariant());
    assert(t.insert(INT_MIN) && t.insert(INT_MAX) && t.check_invariant());
    std::set<int> oracle;
    IntAVL stress;
    unsigned x=2026;
    for (int i=0;i<3000;++i) {
        x = x*1664525U + 1013904223U;
        int key = static_cast<int>(x % 5000U) - 2500;
        const bool inserted=oracle.insert(key).second;
        assert(stress.insert(key)==inserted);
        assert(stress.check_invariant());
    }
    assert(stress.inorder()==std::vector<int>(oracle.begin(),oracle.end()));
    test_middle_subtrees();
    test_descending_and_zigzag();
    std::cout << "Week 10 AVL tests passed\n";
}
