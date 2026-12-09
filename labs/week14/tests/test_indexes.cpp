#include "indexes.hpp"
#include <iostream>
#include <stdexcept>
#include <climits>
void require(bool ok, const char* msg) { if (!ok) throw std::runtime_error(msg); }
template<class Index> void check() {
    Index idx;
    require(idx.size() == 0 && !idx.contains(10), "empty index");
    require(idx.insert(10), "insert new");
    require(idx.insert(-4), "insert negative");
    require(idx.insert(3), "insert out of order");
    require(!idx.insert(10), "reject duplicate");
    require(idx.size() == 3, "distinct size");
    require(idx.contains(10) && idx.contains(-4) && idx.contains(3), "hits");
    require(!idx.contains(0) && !idx.contains(11), "misses");
    // my checks

    // contains doesn't change anything
    require(!idx.contains(7) && idx.size() == 3, "contains must not insert");

    // extreme values and a duplicate of a negative key
    require(idx.insert(INT_MIN) && idx.insert(INT_MAX), "insert extremes");
    require(!idx.insert(INT_MIN) && !idx.insert(-4), "reject duplicate extremes/negatives");
    require(idx.contains(INT_MIN) && idx.contains(INT_MAX) && idx.size() == 5, "extremes present");

    // many keys inserted twice in a mixed order, all four must agree with the same rule
    for (int i = 0; i < 300; ++i) {
        int key = (i * 7919) % 1000 - 500;
        bool fresh = !idx.contains(key);
        require(idx.insert(key) == fresh, "insert returns true only for new keys");
        require(!idx.insert(key), "second insert is a duplicate");
    }
    for (int i = 0; i < 300; ++i) {
        require(idx.contains((i * 7919) % 1000 - 500), "every inserted key is found");
    }
}

// the sorted vector has to stay sorted, checked through behaviour:
// inserting in reverse order and then looking everything up with binary_search
void check_sorted_order() {
    SortedIndex idx;
    for (int k = 100; k >= -100; --k) require(idx.insert(k), "reverse insert");
    require(idx.size() == 201, "sorted size");
    for (int k = -100; k <= 100; ++k) require(idx.contains(k), "binary search hit");
    require(!idx.contains(101) && !idx.contains(-101), "binary search miss at both ends");
}
int main() {
    check<LinearIndex>(); check<SortedIndex>(); check<TreeIndex>(); check<HashIndex>();
    check_sorted_order();
    std::cout << "All index tests passed\n";
}
