#include "int_bst.hpp"
#include <algorithm>
#include <stdexcept>

// The postorder destructor is supplied and must not be removed.
IntBST::~IntBST() { destroy(root_); }
void IntBST::destroy(Node* node) noexcept {
    if (!node) return;
    destroy(node->left);
    destroy(node->right);
    delete node;
}

// go left or right depending on the key, only one path is followed. O(h), no recursion
bool IntBST::contains(int key) const {
    const Node* current = root_;
    while (current) {
        if (key < current->key) {
            current = current->left;
        } else if (key > current->key) {
            current = current->right;
        } else {
            return true;
        }
    }
    return false;
}

bool IntBST::insert(int key) { return insert_at(root_, key); }

// node is a reference to the actual link (root_ or a parent's left/right),
// so when it's null we can put the new node right there
bool IntBST::insert_at(Node*& node, int key) {
    if (!node) {
        node = new Node{key};
        ++size_;
        return true;
    }
    if (key < node->key) return insert_at(node->left, key);
    if (key > node->key) return insert_at(node->right, key);
    return false;  // duplicate, nothing allocated
}

bool IntBST::erase(int key) { return erase_at(root_, key); }

bool IntBST::erase_at(Node*& node, int key) {
    if (!node) return false;  // not found
    if (key < node->key) return erase_at(node->left, key);
    if (key > node->key) return erase_at(node->right, key);

    // found it
    if (node->left && node->right) {
        // two children: copy the smallest key from the right subtree here,
        // then delete that successor node from the right subtree instead.
        // the successor has no left child so that delete is case 1 or 2.
        const Node* successor = node->right;
        while (successor->left) {
            successor = successor->left;
        }
        node->key = successor->key;
        return erase_at(node->right, successor->key);
    }

    // leaf or one child: point the parent link at the child (or null) and free this node
    Node* old = node;
    node = node->left ? node->left : node->right;
    delete old;
    --size_;
    return true;
}

std::vector<int> IntBST::inorder() const {
    std::vector<int> result;
    result.reserve(size_);
    inorder_at(root_, result);
    return result;
}

// left, node, right gives sorted order
void IntBST::inorder_at(const Node* node, std::vector<int>& out) {
    if (!node) return;
    inorder_at(node->left, out);
    out.push_back(node->key);
    inorder_at(node->right, out);
}

int IntBST::height() const noexcept { return height_at(root_); }

// counts nodes on the longest path, empty = 0
int IntBST::height_at(const Node* node) noexcept {
    if (!node) return 0;
    return 1 + std::max(height_at(node->left), height_at(node->right));
}

bool IntBST::check_invariant() const {
    std::size_t count = 0;
    return validate(root_, std::nullopt, std::nullopt, count) && count == size_;
}

// every key must be inside the bounds from ALL its ancestors, not just its parent.
// going left the current key becomes the upper bound, going right it becomes the lower bound.
// optional means "no bound yet", so INT_MIN and INT_MAX work without overflow.
bool IntBST::validate(const Node* node, std::optional<int> lower,
                      std::optional<int> upper, std::size_t& count) {
    if (!node) return true;
    if (lower && node->key <= *lower) return false;
    if (upper && node->key >= *upper) return false;
    ++count;
    return validate(node->left, lower, node->key, count) &&
           validate(node->right, node->key, upper, count);
}
