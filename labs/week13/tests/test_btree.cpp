#include "btree.hpp"
#include <algorithm>
#include <cassert>
#include <numeric>
#include <stdexcept>
#include <vector>
int main() {
    try { BTree bad(1); assert(false && "degree 1 must throw"); }
    catch (const std::invalid_argument&) {}
    BTree tree(2);
    assert(tree.size() == 0 && tree.height() == 0 && tree.page_visits(42) == 0);
    assert(tree.invariants_hold());
    for (int key : {10, 20, 5, 6, 12, 30, 7, 17}) {
        assert(tree.insert(key));
        assert(tree.invariants_hold());
    }
    assert(tree.size() == 8 && tree.height() >= 2);
    for (int key : {5, 6, 7, 10, 12, 17, 20, 30}) assert(tree.contains(key));
    for (int key : {-1, 0, 8, 100}) assert(!tree.contains(key));
    assert(!tree.insert(12));
    assert(tree.size() == 8 && tree.invariants_hold());
    assert((tree.keys_in_order() == std::vector<int>{5, 6, 7, 10, 12, 17, 20, 30}));
    assert(tree.page_visits(100) >= 1 && tree.page_visits(100) <= tree.height());
    BTree larger(8);
    for (int k = 0; k < 100; ++k) assert(larger.insert(k));
    assert(larger.invariants_hold() && larger.size() == 100);
    assert(larger.page_visits(101) <= larger.height());

    // my tests

    // worked trace: 10, 20, 5 fill the root, 6 forces the root split
    BTree trace(2);
    for (int k : {10, 20, 5}) assert(trace.insert(k));
    assert(trace.height() == 1 && trace.page_visits(20) == 1);
    assert(trace.insert(6));
    assert(trace.height() == 2 && trace.invariants_hold());
    assert(trace.page_visits(10) == 1);                 // 10 was promoted to the root
    assert(trace.page_visits(6) == 2 && trace.page_visits(20) == 2);
    assert((trace.keys_in_order() == std::vector<int>{5, 6, 10, 20}));

    // duplicates: rejected even when the root is full, nothing changes
    BTree dup(2);
    for (int k : {1, 2, 3}) assert(dup.insert(k));     // root [1|2|3] is full
    assert(!dup.insert(2));
    assert(dup.size() == 3 && dup.height() == 1);       // no split happened
    assert(dup.invariants_hold());

    // negative keys and descending inserts, invariant after every insert
    BTree neg(3);
    for (int k = 0; k > -200; --k) {
        assert(neg.insert(k));
        assert(neg.invariants_hold());
    }
    assert(neg.size() == 200 && neg.contains(-199) && !neg.contains(1));
    std::vector<int> expected(200);
    std::iota(expected.begin(), expected.end(), -199);
    assert(neg.keys_in_order() == expected);

    // extension: same 100 keys with t=2 and t=8, the wider tree is shorter
    BTree narrow(2), wide(8);
    for (int k = 0; k < 100; ++k) {
        int key = (k * 37) % 100;
        assert(narrow.insert(key) && wide.insert(key));
    }
    std::size_t narrow_max = 0, wide_max = 0;
    for (int k = -1; k <= 100; ++k) {
        narrow_max = std::max(narrow_max, narrow.page_visits(k));
        wide_max = std::max(wide_max, wide.page_visits(k));
    }
    assert(narrow.height() > wide.height());
    assert(narrow_max == narrow.height() && wide_max == wide.height());
}
