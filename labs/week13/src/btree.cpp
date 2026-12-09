#include "btree.hpp"
#include <algorithm>
#include <stdexcept>
#include <utility>
BTree::BTree(std::size_t minimum_degree)
    : degree_(minimum_degree), root_(std::make_unique<Node>(true)) {
    if (minimum_degree < 2) throw std::invalid_argument("degree must be at least 2");
}
// in each node find the first key >= key. if it's equal we found it,
// otherwise go to the child at that position (the gap between the keys)
bool BTree::contains(int key) const {
    const Node* node = root_.get();
    while (node) {
        const auto pos = std::lower_bound(node->keys.begin(), node->keys.end(), key);
        if (pos != node->keys.end() && *pos == key) return true;
        if (node->leaf) return false;
        node = node->children[static_cast<std::size_t>(pos - node->keys.begin())].get();
    }
    return false;
}
// the child at index is full (2t-1 keys).
// keys 0..t-2 stay, key t-1 goes up to the parent, keys t..2t-2 go to a new right node.
// if it's internal, children t..2t-1 (t of them) move to the new node too.
void BTree::split_child(Node& parent, std::size_t index) {
    const std::size_t t = degree_;
    Node& left = *parent.children[index];
    auto right = std::make_unique<Node>(left.leaf);

    const int middle = left.keys[t - 1];
    right->keys.assign(left.keys.begin() + static_cast<std::ptrdiff_t>(t), left.keys.end());
    left.keys.resize(t - 1);

    if (!left.leaf) {
        // move (not copy) the unique_ptrs, so each child still has exactly one owner
        for (std::size_t i = t; i < left.children.size(); ++i) {
            right->children.push_back(std::move(left.children[i]));
        }
        left.children.resize(t);
    }

    parent.keys.insert(parent.keys.begin() + static_cast<std::ptrdiff_t>(index), middle);
    parent.children.insert(parent.children.begin() + static_cast<std::ptrdiff_t>(index) + 1,
                           std::move(right));
}
// node has room. in a leaf just put the key in its sorted place.
// otherwise split the child first if it's full, so we never go into a full node.
void BTree::insert_non_full(Node& node, int key) {
    auto pos = std::lower_bound(node.keys.begin(), node.keys.end(), key);
    if (node.leaf) {
        node.keys.insert(pos, key);
        return;
    }
    std::size_t i = static_cast<std::size_t>(pos - node.keys.begin());
    if (node.children[i]->keys.size() == 2 * degree_ - 1) {
        split_child(node, i);
        // the promoted key is now node.keys[i], go right if our key is bigger
        if (key > node.keys[i]) ++i;
    }
    insert_non_full(*node.children[i], key);
}
bool BTree::insert(int key) {
    // check first, so a duplicate never causes a split
    if (contains(key)) return false;

    if (root_->keys.size() == 2 * degree_ - 1) {
        // full root: new empty root above it, then split the old root.
        // this is the only way the tree gets taller, so leaves stay at the same depth
        auto new_root = std::make_unique<Node>(false);
        new_root->children.push_back(std::move(root_));
        root_ = std::move(new_root);
        split_child(*root_, 0);
    }
    insert_non_full(*root_, key);
    ++size_;
    return true;
}
std::size_t BTree::height() const noexcept {
    if (size_ == 0) return 0;
    std::size_t result = 0;
    const Node* node = root_.get();
    while (node) {
        ++result;
        node = node->leaf ? nullptr : node->children.front().get();
    }
    return result;
}
std::size_t BTree::page_visits(int key) const noexcept {
    if (size_ == 0) return 0;
    std::size_t visits = 0;
    const Node* node = root_.get();
    while (node) {
        ++visits;
        const auto pos = std::lower_bound(node->keys.begin(), node->keys.end(), key);
        if (pos != node->keys.end() && *pos == key) break;
        node = node->leaf ? nullptr : node->children[static_cast<std::size_t>(pos - node->keys.begin())].get();
    }
    return visits;
}
void BTree::append_inorder(const Node& node, std::vector<int>& out) {
    for (std::size_t i = 0; i < node.keys.size(); ++i) {
        if (!node.leaf) append_inorder(*node.children[i], out);
        out.push_back(node.keys[i]);
    }
    if (!node.leaf) append_inorder(*node.children.back(), out);
}
std::vector<int> BTree::keys_in_order() const {
    std::vector<int> result;
    result.reserve(size_);
    append_inorder(*root_, result);
    return result;
}
bool BTree::check_node(const Node& node, bool is_root, std::optional<int> low,
                       std::optional<int> high, std::size_t depth,
                       std::optional<std::size_t>& leaf_depth,
                       std::size_t& counted) const {
    const std::size_t n = node.keys.size();
    if (n > 2 * degree_ - 1 || (!is_root && n < degree_ - 1)) return false;
    if (is_root && !node.leaf && n == 0) return false;
    if (node.leaf ? !node.children.empty() : node.children.size() != n + 1) return false;
    for (std::size_t i = 0; i < n; ++i) {
        int key = node.keys[i];
        if ((low && key <= *low) || (high && key >= *high)) return false;
        if (i > 0 && node.keys[i - 1] >= key) return false;
    }
    counted += n;
    if (node.leaf) {
        if (!leaf_depth) leaf_depth = depth;
        return *leaf_depth == depth;
    }
    for (std::size_t i = 0; i <= n; ++i) {
        if (!node.children[i]) return false;
        const auto child_low = i == 0 ? low : std::optional<int>(node.keys[i - 1]);
        const auto child_high = i == n ? high : std::optional<int>(node.keys[i]);
        if (!check_node(*node.children[i], false, child_low, child_high,
                        depth + 1, leaf_depth, counted)) return false;
    }
    return true;
}
bool BTree::invariants_hold() const {
    std::optional<std::size_t> leaf_depth;
    std::size_t counted = 0;
    return root_ && check_node(*root_, true, std::nullopt, std::nullopt,
                                1, leaf_depth, counted) && counted == size_;
}
