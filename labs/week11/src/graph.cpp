#include "graph.hpp"
#include <algorithm>
#include <stdexcept>
#include <limits>
namespace {
void validate(std::size_t u, std::size_t n) {
    if (u >= n) throw std::out_of_range("invalid vertex");
}
bool erase_one(std::vector<std::size_t>& a, std::size_t v) {
    auto it = std::find(a.begin(), a.end(), v);
    if (it == a.end()) return false;
    *it = a.back();
    a.pop_back();
    return true;
}
}
AdjacencyMatrixGraph::AdjacencyMatrixGraph(std::size_t n, bool directed)
    : n_(n), directed_(directed), matrix_() {
    if (n && n > std::numeric_limits<std::size_t>::max()/n)
        throw std::length_error("matrix dimensions overflow");
    matrix_.resize(n*n, 0);
}
std::size_t AdjacencyMatrixGraph::vertex_count() const noexcept { return n_; }
std::size_t AdjacencyMatrixGraph::edge_count() const noexcept { return edges_; }
void AdjacencyMatrixGraph::check(std::size_t u) const { validate(u,n_); }
AdjacencyListGraph::AdjacencyListGraph(std::size_t n, bool directed)
    : directed_(directed), adj_(n) {}
std::size_t AdjacencyListGraph::vertex_count() const noexcept { return adj_.size(); }
std::size_t AdjacencyListGraph::edge_count() const noexcept { return edges_; }
void AdjacencyListGraph::check(std::size_t u) const { validate(u,adj_.size()); }
bool AdjacencyMatrixGraph::has_edge(std::size_t u,std::size_t v) const {
    check(u); check(v);
    // row u, column v -> index u*n + v
    return matrix_[u*n_ + v] != 0;
}
bool AdjacencyMatrixGraph::add_edge(std::size_t u,std::size_t v) {
    check(u); check(v);
    if (has_edge(u,v)) return false;
    matrix_[u*n_ + v] = 1;
    if (!directed_) matrix_[v*n_ + u] = 1;  // same cell when u == v, still one edge
    ++edges_;
    return true;
}
bool AdjacencyMatrixGraph::remove_edge(std::size_t u,std::size_t v) {
    check(u); check(v);
    if (!has_edge(u,v)) return false;
    matrix_[u*n_ + v] = 0;
    if (!directed_) matrix_[v*n_ + u] = 0;
    --edges_;
    return true;
}
std::vector<std::size_t> AdjacencyMatrixGraph::neighbors(std::size_t u) const {
    check(u);
    // going through the row from 0 to n-1 already gives sorted output, O(V)
    std::vector<std::size_t> result;
    for (std::size_t v = 0; v < n_; ++v) {
        if (matrix_[u*n_ + v]) result.push_back(v);
    }
    return result;
}
bool AdjacencyListGraph::has_edge(std::size_t u,std::size_t v) const {
    check(u); check(v);
    // the bucket is unsorted, so a linear search, O(deg(u))
    return std::find(adj_[u].begin(), adj_[u].end(), v) != adj_[u].end();
}
bool AdjacencyListGraph::add_edge(std::size_t u,std::size_t v) {
    check(u); check(v);
    if (has_edge(u,v)) return false;  // no parallel edges
    adj_[u].push_back(v);
    // undirected: also store it at v, but a self-loop is stored only once
    if (!directed_ && u != v) adj_[v].push_back(u);
    ++edges_;
    return true;
}
bool AdjacencyListGraph::remove_edge(std::size_t u,std::size_t v) {
    check(u); check(v);
    if (!erase_one(adj_[u], v)) return false;
    if (!directed_ && u != v) erase_one(adj_[v], u);
    --edges_;
    return true;
}
std::vector<std::size_t> AdjacencyListGraph::neighbors(std::size_t u) const {
    check(u);
    // copy, then sort the copy, so the caller can't change our bucket
    std::vector<std::size_t> result = adj_[u];
    std::sort(result.begin(), result.end());
    return result;
}
