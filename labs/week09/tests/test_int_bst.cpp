#include "int_bst.hpp"
#include <cassert>
#include <iostream>
#include <climits>
#include <cstdlib>
#include <set>
#include <vector>

void test_empty_singleton() {
    IntBST t;
    assert(t.empty() && t.height() == 0 && t.check_invariant());
    assert(!t.contains(42) && !t.erase(42));
    assert(t.insert(42) && !t.insert(42));
    assert(t.size() == 1 && t.contains(42) && t.height() == 1);
    assert((t.inorder() == std::vector<int>{42}));
    assert(t.erase(42) && t.empty() && t.check_invariant());
}
void test_search_and_deletion() {
    IntBST t;
    for (int x : {50,30,70,20,40,60,80}) assert(t.insert(x));
    assert(t.height() == 3 && t.check_invariant());
    assert(t.contains(60) && !t.contains(65));
    assert((t.inorder() == std::vector<int>{20,30,40,50,60,70,80}));
    assert(t.erase(20));   // leaf
    assert(t.erase(30));   // one child
    assert(t.erase(50));   // two children, root
    assert((t.inorder() == std::vector<int>{40,60,70,80}));
    assert(t.size() == 4 && t.check_invariant());
    assert(!t.erase(999));
}
void test_degenerate_height() {
    IntBST t;
    for (int x = 1; x <= 7; ++x) assert(t.insert(x));
    assert(t.height() == 7 && t.check_invariant());
}

// my tests

// deleting the root in different situations
void test_root_deletion() {
    IntBST t;
    assert(t.insert(10) && t.insert(5));
    assert(t.erase(10));            // root with only a left child
    assert((t.inorder() == std::vector<int>{5}));
    assert(t.height() == 1 && t.check_invariant());
    assert(t.erase(5) && t.empty());   // root that is a leaf

    for (int x : {50,30,70,60,80,65}) assert(t.insert(x));
    assert(t.erase(50));            // root with two children, successor 60 has a right child 65
    assert((t.inorder() == std::vector<int>{30,60,65,70,80}));
    assert(t.size() == 5 && t.check_invariant());
}

// duplicates and the smallest/largest int keys
void test_duplicates_and_extremes() {
    IntBST t;
    assert(t.insert(0));
    assert(t.insert(INT_MIN) && t.insert(INT_MAX));
    assert(!t.insert(INT_MIN) && !t.insert(INT_MAX) && !t.insert(0));
    assert(t.size() == 3 && t.check_invariant());
    assert((t.inorder() == std::vector<int>{INT_MIN, 0, INT_MAX}));
    assert(t.erase(INT_MAX) && !t.contains(INT_MAX) && t.contains(INT_MIN));
    assert(t.check_invariant());
}

// inserting 65 into the example tree: 65>50 right, 65<70 left, 65>60 right, link 60->right was null
void test_insert_65_trace() {
    IntBST t;
    for (int x : {50,30,70,20,40,60,80}) assert(t.insert(x));
    assert(t.insert(65));
    assert(t.height() == 4 && t.contains(65) && t.check_invariant());
}

// extension: random inserts and erases compared with std::set
void test_against_std_set() {
    IntBST t;
    std::set<int> ref;
    std::srand(12345);
    for (int i = 0; i < 2000; ++i) {
        int key = std::rand() % 200;
        if (std::rand() % 3 == 0) {
            assert(t.erase(key) == (ref.erase(key) == 1));
        } else {
            assert(t.insert(key) == ref.insert(key).second);
        }
    }
    assert(t.size() == ref.size());
    assert(t.inorder() == std::vector<int>(ref.begin(), ref.end()));
    assert(t.check_invariant());
}

int main() {
    test_empty_singleton();
    test_search_and_deletion();
    test_degenerate_height();
    test_root_deletion();
    test_duplicates_and_extremes();
    test_insert_65_trace();
    test_against_std_set();
    std::cout << "Week 9 public tests passed.\n";
}
