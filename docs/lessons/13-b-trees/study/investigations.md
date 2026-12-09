# Twelve independent investigations

Optional; not a graded lab. Use the existing interactive tools.

## 1. Does insertion order matter? (10 min)

- Hypothesis: Ascending inserts may split more often than shuffled inserts.
- Procedure: Compare 100 and 1000 keys in both orders at t=2 and t=8; use seed 42.
- Observations: Record height, nodes, occupancy and splits.
- Interpretation: Explain differences without generalizing from one seed.
- Hint: Try seed 17 as a replication.

## 2. When does height grow? (10 min)

- Hypothesis: Only a full root split increases height in this insertion model.
- Procedure: Reset to Full root; insert 6; replay ascending sequence 1 through 18.
- Observations: Record the insertions that increase height and the promoted keys.
- Interpretation: Distinguish a root split from a nonroot split.
- Hint: A split of an internal child redistributes pointers, not levels.

## 3. Does larger degree always help? (15 min)

- Hypothesis: Logical visits may fall even if comparisons or movement rise.
- Procedure: Compare t=2,3,4,8,16,32 for 100 and 1000 keys using identical queries.
- Observations: Record mean/max visits, comparisons and model moves.
- Interpretation: Recommend one degree for read-heavy vs update-heavy workloads, stating assumptions.
- Hint: No metric here is measured time.

## 4. Test the theoretical height bound (15 min)

- Hypothesis: Observed height stays within the occupancy bounds.
- Procedure: For n=100 and 1000, calculate lower and upper height bounds for t=2,4,8 and compare.
- Observations: Record lower bound, measured height and upper bound.
- Interpretation: Explain why full occupancy is not guaranteed.
- Hint: Use ceil(log base 2t of n+1) and floor(1+log base t of (n+1)/2).

## 5. What happens with a small cache? (10 min)

- Hypothesis: Repeated queries can avoid simulated transfers.
- Procedure: Load Multiple splits, enter repeated queries 1,18,1,18,28,1,18 and compare capacity 0,1,4,16.
- Observations: Record hits, misses, visits and estimated cost.
- Interpretation: Explain why visits stay constant while misses change.
- Hint: A cold-start LRU model is not a hardware benchmark.

## 6. How does page size change fanout? (10 min)

- Hypothesis: Larger pages admit more keys, but larger records reduce leaf capacity.
- Procedure: Use 1M records; compare 1,4,16 KiB pages and 8 vs 32-byte keys; keep header/pointer fixed.
- Observations: Record internal keys, fanout, leaf capacity and levels.
- Interpretation: Explain why internal fanout and leaf capacity differ.
- Hint: A page header and pointer array consume bytes too.

## 7. Compare B-tree and B+ tree queries (15 min)

- Hypothesis: A separator match may end B-tree search early, unlike this B+ fixture.
- Procedure: Run point 10, range 8..22, missing point 11 and empty range 31..40.
- Observations: Record results, visited nodes and leaf links.
- Interpretation: Explain matching results with different paths.
- Hint: B+ separators may duplicate leaf values; not duplicate records.

## 8. Inspect a real SQLite index (20 min)

- Hypothesis: An index can change a scan into a range search and avoid a sort.
- Procedure: Run the SQL mini-lab in a disposable database before and after creating the index.
- Observations: Record query plans, result count and optional DBSTAT pages.
- Interpretation: Distinguish query plans, allocated pages and actual I/O.
- Hint: Expected 11 rows; plan details may vary.

## 9. Explore deletion externally (20 min)

- Hypothesis: Borrowing and merging maintain minimum occupancy.
- Procedure: Use USFCA B-tree visualization; build small trees, delete from leaves and internal nodes. Check its order convention first.
- Observations: Capture one borrow, one merge and one height decrease, or describe why a case did not occur.
- Interpretation: Compare top-down repair with any algorithm the tool uses.
- Hint: A merge combines two minimum nodes plus one separator.

## 10. Read a production C++ container design (20 min)

- Hypothesis: Grouping entries can improve locality but reduce iterator stability.
- Procedure: Read Abseil B-tree design and compare std::map guarantees.
- Observations: Record locality arguments, invalidation differences and a case favoring stable addresses.
- Interpretation: Decide whether substituting a container is safe.
- Hint: No library installation is required.

## 11. Select a storage architecture (15 min)

- Hypothesis: Different write/read distributions favor different designs.
- Procedure: Read RocksDB overview and compaction; compare point reads, ordered scans and sustained inserts with B+ trees.
- Observations: Record trade-offs in read, write and space amplification.
- Interpretation: Recommend a design for a write-heavy event store, then a range-heavy workload.
- Hint: There is no universally optimal architecture.

## 12. Read a foundational paper (30 min)

- Hypothesis: B-trees arose from concrete storage costs rather than balancing alone.
- Procedure: Read Bayer/McCreight or Comer; use Morin Ch.14 if access is restricted.
- Observations: Write 3–5 sentences on the original problem, design and one continuing relevance.
- Interpretation: Connect the historical objective with modern caches and SSDs.
- Hint: Record the source and distinguish paraphrase from quotation.
