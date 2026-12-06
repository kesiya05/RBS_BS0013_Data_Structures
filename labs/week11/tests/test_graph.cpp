#include "graph.hpp"
#include <cassert>
#include <stdexcept>
#include <vector>
#include <iostream>
#include <queue>
template<class G> void exercise(bool directed) {
    G g(4,directed);
    assert(g.vertex_count()==4 && g.edge_count()==0);
    assert(g.neighbors(3).empty());
    assert(g.add_edge(0,1));
    assert(!g.add_edge(0,1));
    assert(g.edge_count()==1);
    assert(g.has_edge(0,1));
    assert(g.has_edge(1,0)==!directed);
    assert(g.add_edge(0,3));
    assert((g.neighbors(0)==std::vector<std::size_t>{1,3}));
    assert(g.add_edge(2,2));
    assert(g.edge_count()==3 && g.has_edge(2,2));
    assert(g.remove_edge(2,2));
    assert(!g.remove_edge(2,2));
    assert(g.edge_count()==2);
    assert(g.remove_edge(0,1));
    assert(!g.has_edge(0,1));
    if(!directed) assert(!g.has_edge(1,0));
    assert(g.edge_count()==1);
    bool thrown=false;
    try { g.add_edge(4,0); } catch(const std::out_of_range&) { thrown=true; }
    assert(thrown);
}

// my tests

// directed cycle 0->1->2->3->0: each vertex has exactly one out-neighbour, no edge goes back
template<class G> void test_directed_cycle() {
    G g(4, true);
    for (std::size_t i = 0; i < 4; ++i) assert(g.add_edge(i, (i + 1) % 4));
    assert(g.edge_count() == 4);
    for (std::size_t i = 0; i < 4; ++i) {
        assert((g.neighbors(i) == std::vector<std::size_t>{(i + 1) % 4}));
        assert(!g.has_edge((i + 1) % 4, i));
    }
    assert(g.add_edge(1, 0));          // the reverse edge is a different edge
    assert(g.edge_count() == 5);
    assert(g.remove_edge(0, 1) && g.has_edge(1, 0));
    assert(g.edge_count() == 4);
}

// undirected self-loop is one edge, shows up once in neighbours, and removing it once clears it
template<class G> void test_undirected_self_loop() {
    G g(3, false);
    assert(g.add_edge(1, 1));
    assert(!g.add_edge(1, 1));
    assert(g.edge_count() == 1);
    assert(g.add_edge(1, 2) && g.add_edge(0, 1));
    assert((g.neighbors(1) == std::vector<std::size_t>{0, 1, 2}));
    assert((g.neighbors(2) == std::vector<std::size_t>{1}));
    assert(g.remove_edge(1, 1));
    assert(!g.has_edge(1, 1) && !g.remove_edge(1, 1));
    assert(g.edge_count() == 2);
    assert((g.neighbors(1) == std::vector<std::size_t>{0, 2}));
    assert(g.remove_edge(2, 1));       // undirected, removing from the other end works too
    assert(!g.has_edge(1, 2) && g.edge_count() == 1);
}

// both representations must agree after the same mixed operations
void test_matrix_and_list_agree() {
    for (bool directed : {true, false}) {
        AdjacencyMatrixGraph m(20, directed);
        AdjacencyListGraph l(20, directed);
        unsigned x = 7;
        for (int i = 0; i < 500; ++i) {
            x = x * 1103515245U + 12345U;
            std::size_t u = (x >> 8) % 20, v = (x >> 16) % 20;
            if ((x >> 4) % 3 == 0) assert(m.remove_edge(u, v) == l.remove_edge(u, v));
            else assert(m.add_edge(u, v) == l.add_edge(u, v));
        }
        assert(m.edge_count() == l.edge_count());
        for (std::size_t u = 0; u < 20; ++u) assert(m.neighbors(u) == l.neighbors(u));
    }
}

// extension: BFS with a queue, works for either graph
template<class G> std::vector<std::size_t> bfs_order(const G& g, std::size_t start) {
    std::vector<bool> seen(g.vertex_count(), false);
    std::vector<std::size_t> order;
    std::queue<std::size_t> q;
    seen[start] = true;
    q.push(start);
    while (!q.empty()) {
        std::size_t u = q.front();
        q.pop();
        order.push_back(u);
        for (std::size_t v : g.neighbors(u)) {
            if (!seen[v]) {
                seen[v] = true;
                q.push(v);
            }
        }
    }
    return order;
}

template<class G> void test_bfs() {
    G g(6, false);
    g.add_edge(0, 1); g.add_edge(0, 2); g.add_edge(1, 3); g.add_edge(2, 4);
    // 5 is not connected
    assert((bfs_order(g, 0) == std::vector<std::size_t>{0, 1, 2, 3, 4}));
}

int main() {
    exercise<AdjacencyMatrixGraph>(true);
    exercise<AdjacencyMatrixGraph>(false);
    exercise<AdjacencyListGraph>(true);
    exercise<AdjacencyListGraph>(false);
    test_directed_cycle<AdjacencyMatrixGraph>();
    test_directed_cycle<AdjacencyListGraph>();
    test_undirected_self_loop<AdjacencyMatrixGraph>();
    test_undirected_self_loop<AdjacencyListGraph>();
    test_matrix_and_list_agree();
    test_bfs<AdjacencyMatrixGraph>();
    test_bfs<AdjacencyListGraph>();
    std::cout << "Week 11 graph tests passed\n";
}
