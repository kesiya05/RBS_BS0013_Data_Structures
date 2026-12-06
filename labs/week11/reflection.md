# Week 11 - Reflection

1. State worst-case time for edge lookup, insertion and removal for both representations; justify the duplicate-check cost.

Matrix: lookup, insert and remove are all O(1). It's one cell at u*V + v, plus the mirror cell for undirected graphs. The duplicate check is just reading that cell, so it's O(1) too.

List: lookup is O(deg(u)) because the bucket isn't sorted, so I have to search through it. Insert is O(deg(u)) because of the duplicate check, and the push_back after it is amortized O(1). Remove is O(deg(u) + deg(v)) for undirected graphs, because it searches both buckets, and the erase itself is O(1) since erase_one swaps with the last element. In the worst case deg can be V, so these are O(V). The duplicate check is where the cost comes from: without it insert would be O(1), but the contract says no parallel edges.

2. Explain why sorted `neighbors` output costs more than raw list iteration. Compare with matrix row scanning.

Just looping over a bucket is O(deg(u)). But the buckets are unsorted (push_back on insert, swap-with-last on remove), so to return ascending IDs I copy the bucket and sort it, which is O(deg(u) log deg(u)). The matrix row is already in vertex order, so the scan comes out sorted for free. But it always looks at all V cells, O(V), even if u has 1 neighbour. So for a sparse graph the list is still cheaper even with the sort, and for a very dense graph they're similar.

3. For V=10,000 and E=20,000, estimate byte-matrix cell memory and directed-list adjacency entries (ignore container overhead). Which representation would you choose for frequent neighbour scans?

Matrix: 10,000 x 10,000 = 100,000,000 cells at 1 byte each, about 100 MB, almost all zeros.
Directed list: one entry per edge = 20,000 entries. With 8-byte size_t that's about 160 KB.

For frequent neighbour scans I'd use the list. The average out-degree is 2, so a scan touches about 2 entries, while a matrix row scan always reads 10,000 cells. The matrix only makes sense if the graph is dense or I mostly need O(1) has_edge checks.

4. What invariant fails if an undirected insertion updates only one endpoint? How does a self-loop affect logical edge count?

In an undirected graph, has_edge(u, v) must always equal has_edge(v, u), so v must be in u's bucket exactly when u is in v's bucket (and the matrix must be symmetric). If only one side were updated, the edge would exist from u's side but not from v's. neighbors(v) would be missing u, and removing the edge as remove_edge(v, u) would fail.

A self-loop (u, u) is one logical edge, so edge_count goes up by 1. In the list I store it only once (the `u != v` check), otherwise u would appear twice in its own bucket and remove would leave one copy behind. In the matrix, both writes land on the same cell, so it just works.

5. Describe one test that distinguishes a directed graph from an undirected graph.

Add edge (0, 1) and then check has_edge(1, 0). Directed gives false and undirected gives true. My directed cycle test goes further: in 0->1->2->3->0, every vertex has exactly one neighbour and no reverse edges. Adding (1, 0) then succeeds as a new edge, and the count goes from 4 to 5. In an undirected graph that add would return false because the edge already exists.

## My tests

- test_directed_cycle (both representations): the 0->1->2->3->0 cycle, with no reverse edges, and adding the reverse edge as a separate edge
- test_undirected_self_loop (both representations): a self-loop counts as 1 edge, appears once in neighbors, can't be added twice, and removing it once clears it; also removing an undirected edge from the other end
- test_matrix_and_list_agree: 500 random add/remove calls on both representations, directed and undirected, checking that the return values, edge counts and every neighbour list match
- extension: BFS with std::queue on both representations, including a vertex that isn't connected
