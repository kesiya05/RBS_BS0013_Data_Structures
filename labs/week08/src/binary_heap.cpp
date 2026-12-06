#include "binary_heap.hpp"

#include <stdexcept>
#include <utility>

// max-heap stored in a vector, index 0 is the root.
// shape: elements are in 0..size-1 with no gaps, so the tree is complete.
// order: every parent >= its children.

BinaryHeap::BinaryHeap(std::vector<int> values)
    : data_(std::move(values)) {
    heapify();
}

// O(1), just the root
const int& BinaryHeap::top() const {
    if (data_.empty()) {
        throw std::out_of_range("top() on empty heap");
    }
    return data_[0];
}

// add at the end (keeps the shape), then move it up while it's bigger than its parent.
// the repair is O(log n). the push_back itself can sometimes reallocate (O(n) once),
// but it's amortized O(1).
void BinaryHeap::push(int value) {
    data_.push_back(value);
    sift_up(data_.size() - 1);
}

// move the last element to the root, remove the last slot, then sift it down. O(log n)
void BinaryHeap::pop() {
    if (data_.empty()) {
        throw std::out_of_range("pop() on empty heap");
    }
    data_[0] = data_.back();
    data_.pop_back();
    if (!data_.empty()) {
        sift_down(0);
    }
}

// only checks each child against its parent, the vector doesn't have to be sorted
bool BinaryHeap::check_invariant() const {
    for (std::size_t i = 1; i < data_.size(); ++i) {
        if (data_[parent(i)] < data_[i]) {
            return false;
        }
    }
    return true;
}

// only called with i > 0, the root has no parent
std::size_t BinaryHeap::parent(std::size_t i) {
    return (i - 1) / 2;
}

std::size_t BinaryHeap::left(std::size_t i) {
    return 2 * i + 1;
}

std::size_t BinaryHeap::right(std::size_t i) {
    return 2 * i + 2;
}

void BinaryHeap::sift_up(std::size_t i) {
    while (i > 0) {
        const std::size_t p = parent(i);
        if (data_[p] >= data_[i]) {
            break;  // parent is big enough, done (equal values stop here too)
        }
        std::swap(data_[p], data_[i]);
        i = p;
    }
}

void BinaryHeap::sift_down(std::size_t i) {
    const std::size_t n = data_.size();
    while (true) {
        const std::size_t l = left(i);
        const std::size_t r = right(i);
        std::size_t largest = i;

        if (l < n && data_[l] > data_[largest]) {
            largest = l;
        }
        // right is checked only if it exists, so the one-child case works
        if (r < n && data_[r] > data_[largest]) {
            largest = r;
        }
        if (largest == i) {
            break;  // both children are smaller or equal (or it's a leaf)
        }
        std::swap(data_[i], data_[largest]);
        i = largest;
    }
}

// bottom-up: leaves are already fine, so start at the last parent and go back to the root
void BinaryHeap::heapify() {
    if (data_.size() < 2) {
        return;
    }
    for (std::size_t i = data_.size() / 2; i-- > 0;) {
        sift_down(i);
    }
}
