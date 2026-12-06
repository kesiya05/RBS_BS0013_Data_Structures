#include "binary_heap.hpp"

#include <cassert>
#include <iostream>
#include <stdexcept>
#include <vector>

void test_empty_and_single() {
    BinaryHeap heap;
    assert(heap.empty());
    assert(heap.size() == 0);

    bool threw = false;
    try {
        (void)heap.top();
    } catch (const std::out_of_range&) {
        threw = true;
    }
    assert(threw);

    heap.push(42);
    assert(!heap.empty());
    assert(heap.size() == 1);
    assert(heap.top() == 42);
    assert(heap.check_invariant());
}

void test_sift_up() {
    BinaryHeap heap({90, 70, 80, 20, 40, 50, 60});
    assert(heap.check_invariant());

    heap.push(85);
    assert(heap.top() == 90);
    assert(heap.storage() == std::vector<int>({90, 85, 80, 70, 40, 50, 60, 20}));
    assert(heap.check_invariant());
}

void test_heapify_and_repeated_pop() {
    BinaryHeap heap({40, 10, 70, 30, 90, 20, 80, 60, 50});
    assert(heap.check_invariant());

    const std::vector<int> expected{90, 80, 70, 60, 50, 40, 30, 20, 10};
    std::vector<int> observed;

    while (!heap.empty()) {
        observed.push_back(heap.top());
        heap.pop();
        assert(heap.check_invariant());
    }

    assert(observed == expected);
}

void test_duplicate_priorities() {
    BinaryHeap heap;
    heap.push(5);
    heap.push(5);
    heap.push(7);
    heap.push(7);
    heap.push(1);

    const std::vector<int> expected{7, 7, 5, 5, 1};
    std::vector<int> observed;

    while (!heap.empty()) {
        observed.push_back(heap.top());
        heap.pop();
    }

    assert(observed == expected);
}


// my tests

// negative values and a last parent that has only a left child (6 elements: index 2 has child 5 only)
void test_negatives_and_one_child() {
    BinaryHeap heap({-5, -1, -20, -3, -8, -2});
    assert(heap.check_invariant());
    assert(heap.top() == -1);

    std::vector<int> observed;
    while (!heap.empty()) {
        observed.push_back(heap.top());
        heap.pop();
        assert(heap.check_invariant());
    }
    assert(observed == std::vector<int>({-1, -2, -3, -5, -8, -20}));
}

// mixing push and pop, top must always be the max of what is left
void test_alternating_push_pop() {
    BinaryHeap heap;
    heap.push(10);
    heap.push(3);
    heap.pop();             // removes 10
    assert(heap.top() == 3);
    heap.push(7);
    heap.push(1);
    assert(heap.top() == 7);
    heap.pop();             // removes 7
    heap.push(4);
    assert(heap.top() == 4);
    assert(heap.size() == 3);
    assert(heap.check_invariant());

    heap.pop();
    heap.pop();
    heap.pop();
    assert(heap.empty());

    bool threw = false;
    try {
        heap.pop();
    } catch (const std::out_of_range&) {
        threw = true;
    }
    assert(threw);
}

// property: popping everything gives a non-increasing sequence
void test_non_increasing_property() {
    std::vector<int> values;
    for (int i = 0; i < 200; ++i) {
        values.push_back((i * 37) % 101 - 50);
    }
    BinaryHeap heap(values);
    assert(heap.check_invariant());
    assert(heap.size() == 200);

    int previous = heap.top();
    while (!heap.empty()) {
        assert(heap.top() <= previous);
        previous = heap.top();
        heap.pop();
    }
}

int main() {
    test_empty_and_single();
    test_sift_up();
    test_heapify_and_repeated_pop();
    test_duplicate_priorities();
    test_negatives_and_one_child();
    test_alternating_push_pop();
    test_non_increasing_property();

    std::cout << "Week 8 public tests passed.\n";
}
