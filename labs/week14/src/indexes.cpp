#include "indexes.hpp"
#include <algorithm>

// unsorted vector: search the whole thing, append only if it's new.
// contains O(n), insert O(n) because of the duplicate check
bool LinearIndex::insert(int key) {
    if (contains(key)) return false;
    keys_.push_back(key);
    return true;
}
bool LinearIndex::contains(int key) const {
    return std::find(keys_.begin(), keys_.end(), key) != keys_.end();
}

// sorted vector, keys always strictly increasing.
// lower_bound finds where the key is or should go in O(log n),
// but inserting there shifts everything after it, so insert is O(n)
bool SortedIndex::insert(int key) {
    auto pos = std::lower_bound(keys_.begin(), keys_.end(), key);
    if (pos != keys_.end() && *pos == key) return false;
    keys_.insert(pos, key);
    return true;
}
bool SortedIndex::contains(int key) const {
    return std::binary_search(keys_.begin(), keys_.end(), key);
}

// std::set is a balanced tree, both O(log n)
bool TreeIndex::insert(int key) {
    return keys_.insert(key).second;  // second is false for a duplicate
}
bool TreeIndex::contains(int key) const {
    return keys_.find(key) != keys_.end();
}

// std::unordered_set is a hash table, O(1) on average, O(n) worst case
bool HashIndex::insert(int key) {
    return keys_.insert(key).second;
}
bool HashIndex::contains(int key) const {
    return keys_.find(key) != keys_.end();
}
