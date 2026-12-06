#include "int_avl.hpp"
#include <algorithm>
#include <cstdlib>

IntAVL::~IntAVL() { destroy(root_); }
void IntAVL::destroy(Node* p) noexcept {
    if (!p) return;
    destroy(p->left);
    destroy(p->right);
    delete p;
}
bool IntAVL::contains(int key) const noexcept {
    const Node* p = root_;
    while (p) {
        if (key == p->key) return true;
        p = key < p->key ? p->left : p->right;
    }
    return false;
}
void IntAVL::inorder_at(const Node* p, std::vector<int>& out) {
    if (!p) return;
    inorder_at(p->left, out);
    out.push_back(p->key);
    inorder_at(p->right, out);
}
std::vector<int> IntAVL::inorder() const {
    std::vector<int> result;
    result.reserve(size_);
    inorder_at(root_, result);
    return result;
}
bool IntAVL::insert(int key) { return insert_at(root_, key); }
// height = 1 + taller child, empty child counts as 0
void IntAVL::refresh(Node* p) noexcept {
    if (!p) return;
    p->height = 1 + std::max(get_height(p->left), get_height(p->right));
}
/*
    a                b
   / \              / \
  x   b     ->     a   y
     / \          / \
    m   y        x   m
  m (pivot's left subtree) is bigger than a and smaller than b, so it moves to a's right
*/
void IntAVL::rotate_left(Node*& link) noexcept {
    Node* old_root = link;
    Node* pivot = old_root->right;
    old_root->right = pivot->left;   // keep the middle subtree
    pivot->left = old_root;
    refresh(old_root);               // old root is now below the pivot, so refresh it first
    refresh(pivot);
    link = pivot;                    // parent (or root_) now points at the pivot
}
// mirror of rotate_left, the pivot's right subtree moves to the old root's left
void IntAVL::rotate_right(Node*& link) noexcept {
    Node* old_root = link;
    Node* pivot = old_root->left;
    old_root->left = pivot->right;
    pivot->right = old_root;
    refresh(old_root);
    refresh(pivot);
    link = pivot;
}
// balance factor = left height - right height. outside of -1..1 needs fixing.
void IntAVL::rebalance(Node*& link) noexcept {
    if (!link) return;
    const int bf = balance_factor(link);
    if (bf > 1) {
        // left side too tall
        if (balance_factor(link->left) < 0) {
            rotate_left(link->left);   // LR: first turn it into LL
        }
        rotate_right(link);            // LL
    } else if (bf < -1) {
        // right side too tall
        if (balance_factor(link->right) > 0) {
            rotate_right(link->right); // RL: first turn it into RR
        }
        rotate_left(link);             // RR
    }
}
bool IntAVL::insert_at(Node*& link, int key) {
    if (!link) {
        link = new Node{key};
        ++size_;
        return true;
    }
    if (key == link->key) return false;
    const bool added = key < link->key ? insert_at(link->left, key)
                                       : insert_at(link->right, key);
    if (!added) return false;
    refresh(link);
    rebalance(link);
    return true;
}
bool IntAVL::validate(const Node* p, std::optional<int> lo,
                      std::optional<int> hi, std::size_t& count,
                      int& actual_height) noexcept {
    if (!p) { actual_height = 0; return true; }
    if ((lo && p->key <= *lo) || (hi && p->key >= *hi)) return false;
    ++count;
    int left_height = 0, right_height = 0;
    if (!validate(p->left, lo, p->key, count, left_height) ||
        !validate(p->right, p->key, hi, count, right_height)) return false;
    actual_height = 1 + std::max(left_height, right_height);
    // the cached height must match the real one, and this node must be balanced
    if (p->height != actual_height) return false;
    return std::abs(left_height - right_height) <= 1;
}
bool IntAVL::check_invariant() const noexcept {
    std::size_t count = 0;
    int actual_height = 0;
    return validate(root_, std::nullopt, std::nullopt, count, actual_height)
        && count == size_ && actual_height == height();
}
