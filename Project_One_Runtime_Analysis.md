# Project One: Runtime and Memory Analysis

Worst-case analysis of loading the ABCU course catalog into three candidate data structures (vector, hash table, and binary search tree), and the recommendation that Project Two is built on. The original document is [CS300_Project_One.docx](CS300_Project_One.docx).

## Assumptions

Let **n** be the number of courses, **p** the number of prerequisite entries, **B** the number of input characters, and **ℓᵢ** the length of row *i*. Course IDs have a bounded length, and the hash table uses separate chaining with a bucket array that doubles as the load grows. The counts below describe a successful load.

## Load cost, line by line

| Load line | Cost per execution | Executions |
|---|---|---|
| 1, 2, 8, 13: open, initialize, close, return | 1 each (empty storage created lazily) | 1 each |
| 3: read and track row | O(ℓᵢ) read + 1 counter update | n reads, n + 1 loop tests |
| 4, 5: parse and check | O(ℓᵢ) each | n each |
| 6: insert ID and test for duplicate | O(log(n + 1)) + 1 | n |
| 7: append fields | O(1) amortized | n |
| 9: traverse records and IDs | 1 per loop step | O(n + p) loop steps |
| 10: check prerequisite | O(log(n + 1)) + 1 | p |
| 11: create Course from fields | O(1) (fields are moved, not copied) | n creations, n + 1 loop tests |
| 12: store in vector or hash table | O(1) amortized each¹ | n each |
| 12: store in BST | O(i) for insertion *i* | n |

**Total worst-case load**

- Vector / hash table: **O(B + (n + p) log(n + 1))**
- BST: adds **O(n²)**, because sorted input can make the tree a single chain

¹ During a resize, each existing entry is rehashed and prepended to its new bucket. IDs are already unique, so geometric growth costs O(n) in total, even if every ID collides.

## Comparison

| | Vector | Hash table | Binary search tree |
|---|---|---|---|
| Load (worst case) | O(B + (n + p) log n) | O(B + (n + p) log n) | O(B + n²) |
| Find one course | O(n) | O(1) expected, O(n) worst | O(n) worst (degenerate tree) |
| Print sorted list | O(n log n) time, O(n) extra space | O(n log n) time, O(n) extra space | O(n) time, O(h) stack space |
| Memory | O(B + n), lowest overhead | O(B + n) + buckets and chain links | O(B + n) + two child links per node |

## Trade-offs

- **Vector:** low storage overhead and simple code, but each lookup scans all n courses. Sorting happens on request.
- **Hash table:** fast expected lookups, but adds bucket and chain overhead, still has to sort to print, and degrades to O(n) under heavy collisions.
- **BST:** prints in order with no separate sort, but sorted input (such as an alphabetized course file) can produce a tree of height n, making lookups O(n) and the full load O(n²).

## Recommendation

**Vector.** It combines a predictable worst-case load with simple storage and modest overhead. For a department-sized advising catalog, linear lookups and sorting on request are reasonable trade-offs. Project Two ([ProjectTwo.cpp](ProjectTwo.cpp)) implements this design.
