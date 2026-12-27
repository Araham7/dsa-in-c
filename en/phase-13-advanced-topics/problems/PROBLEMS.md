# Phase 13 — Practice Problems (38)

**How to practise this final phase:**
1. Re-read the matching README section and **trace the algorithm by hand** on a tiny input (prefix function of `"aabaa"`, one Dinic phase on 4 vertices, a hull of 6 points).
2. Write the **brute force first**: all substrings, all subsets as cuts, all pairs of points. It is your safety net.
3. Write the fast version, then compare the two on thousands of small random inputs with `rnd.h`, the way every solution here does.
4. Watch the classic traps: off-by-one in borders and radii, forgetting reverse edges, integer overflow in cross products (use `long long`), lazy flags not pushed before you look inside a node.
5. Reusable helpers live in `solutions/`: `flow.h` (Dinic max flow), `sa.h` (suffix array + LCP) and `geom.h` (integer points, cross product). Read them once; they are short.

Difficulty: 🟢 easy · 🟡 medium · 🔴 hard

| Section | Problems |
|---------|----------|
| A. Strings | 1 – 9 |
| B. Flows and matching | 10 – 15 |
| C. Geometry | 16 – 21 |
| D. Advanced data structures | 22 – 30 |
| E. Randomised, practical and number theory | 31 – 38 |

```mermaid
flowchart TD
    A["Advanced problem"] --> B{"pattern / substring<br/>question?"}
    B -- "one pattern" --> B1["KMP or Z"]
    B -- "many patterns" --> B2["Aho-Corasick"]
    B -- "palindromes" --> B3["Manacher"]
    B -- "all substrings" --> B4["suffix array + LCP"]
    A --> C{"assign / route / cut<br/>with capacities?"}
    C -- Yes --> C1["model as max flow / min cut<br/>(bipartite: Kuhn)"]
    A --> D{"points, segments,<br/>polygons?"}
    D -- Yes --> D1["cross product, hull,<br/>integers only"]
    A --> E{"ordered set with k-th,<br/>range reverse, versions?"}
    E -- Yes --> E1["treap / implicit treap /<br/>persistent segment tree"]
    A --> F{"offline range queries,<br/>no nice merge?"}
    F -- Yes --> F1["Mo's or sqrt decomposition"]
    A --> G{"huge stream, randomness,<br/>primes, subsets of bits?"}
    G -- Yes --> G1["reservoir, Miller-Rabin,<br/>CRT, SOS DP"]
```

---

## A. Strings

### P01 🟢 KMP: all matches, and how often every prefix of the pattern occurs
<details><summary>Hint</summary>At text position i the matched length j says "prefix j ends here", and so do all its borders pi[j−1], pi[pi[j−1]−1], … Count j directly, then push the counts down the border chain once at the end, longest prefixes first.</details>

📄 `solutions/p01_kmp_all_matches.c`

### P02 🟡 Shortest palindrome by adding characters only in front
<details><summary>Hint</summary>You need the longest palindromic prefix. Build s + '#' + reverse(s); the last value of its prefix function is that length.</details>

📄 `solutions/p02_shortest_palindrome.c`

### P03 🟢 Smallest period of a string, and "is it a repeated block?"
<details><summary>Hint</summary>Smallest period p = n − pi[n−1]. The string is whole copies of its first p characters only if p divides n and p &lt; n.</details>

📄 `solutions/p03_string_period.c`

### P04 🔴 Longest palindrome ending at every position (Manacher)
<details><summary>Hint</summary>A radius d at position i of the "#a#b#" string is a palindrome of length d ending at original index (i + d)/2 − 1. Record those, then sweep right to left: best[e−1] ≥ best[e] − 2.</details>

📄 `solutions/p04_palindromes_manacher.c`

### P05 🟡 Banned words: total occurrences and the first hit, in one pass
<details><summary>Hint</summary>During the Aho-Corasick BFS, add the word count of fail[v] into v. After that, every text character costs O(1); you never walk output chains.</details>

📄 `solutions/p05_aho_corasick_count.c`

### P06 🟡 Number of distinct substrings, and the k-th smallest one
<details><summary>Hint</summary>The count is n(n+1)/2 − ΣLCP. In suffix-array order, suffix sa[i] brings in the new prefixes of lengths lcp[i]+1 … n−sa[i].</details>

📄 `solutions/p06_distinct_substrings_sa.c`

### P07 🟡 Longest substring that appears at least K times
<details><summary>Hint</summary>K occurrences means K neighbouring suffixes in the SA. Take the minimum over each window of K−1 LCP values, then the maximum over all windows.</details>

📄 `solutions/p07_longest_repeated_sa.c`

### P08 🔴 Longest common substring of two strings (suffix array)
<details><summary>Hint</summary>Use the SA of a + '#' + b. Take the best LCP between neighbouring suffixes that start in different strings.</details>

📄 `solutions/p08_longest_common_substring_sa.c`

### P09 🟡 Z-function: sum of scores, and counting distinct substrings incrementally
<details><summary>Hint</summary>When you append a character, the new distinct substrings are the suffixes longer than max(z) of the reversed string.</details>

📄 `solutions/p09_z_sum_of_scores.c`

---

## B. Flows and matching

### P10 🟡 Max flow with many sources and many sinks
<details><summary>Hint</summary>Add a super source and a super sink with infinite edges. Three methods must agree: Dinic, Edmonds-Karp and a brute-force min cut.</details>

📄 `solutions/p10_max_flow_compare.c`

### P11 🟢 Job assignment (maximum bipartite matching)
<details><summary>Hint</summary>Kuhn: for each worker, try each job. If the job is taken, try to move its current worker elsewhere, recursively.</details>

📄 `solutions/p11_job_assignment.c`

### P12 🟡 Edge-disjoint paths and printing them
<details><summary>Hint</summary>Give every edge capacity 1. To print the paths, walk from s along edges whose residual capacity dropped to 0, marking each edge as used.</details>

📄 `solutions/p12_edge_disjoint_paths.c`

### P13 🔴 Minimum vertex cover of a bipartite graph (König)
<details><summary>Hint</summary>Walk alternating paths from the unmatched left vertices; call the visited set Z. Cover = (left not in Z) ∪ (right in Z).</details>

📄 `solutions/p13_konig_vertex_cover.c`

### P14 🔴 Project selection (maximum-weight closure)
<details><summary>Hint</summary>Edges: S→profit, cost→T, INF for "needs". Answer = Σ positive − min cut, and the chosen set is the S side of the cut.</details>

📄 `solutions/p14_project_selection.c`

### P15 🟡 Most dominoes on a grid with blocked cells
<details><summary>Hint</summary>Chess-board colouring: a domino always covers one black cell and one white cell, so the answer is a matching between black and white cells.</details>

📄 `solutions/p15_domino_tiling_matching.c`

---

## C. Geometry

### P16 🟡 Segment intersection, touching and collinear cases included
<details><summary>Hint</summary>Test opposite orientations both ways. If an orientation is 0, check whether that endpoint lies on the other segment, using the dot product sign.</details>

📄 `solutions/p16_segment_intersection.c`

### P17 🟡 Convex hull: area and perimeter
<details><summary>Hint</summary>The brute force check: (i, j) is a hull edge when every other point is on its left, or on the segment between them.</details>

📄 `solutions/p17_hull_area_perimeter.c`

### P18 🟡 Point in polygon: ray casting vs winding number
<details><summary>Hint</summary>The half-open rule (a.y ≤ py) != (b.y ≤ py) stops a vertex from being counted twice. Check the boundary first.</details>

📄 `solutions/p18_point_in_polygon.c`

### P19 🟢 Lattice points: Pick's theorem
<details><summary>Hint</summary>B = Σ gcd(|dx|, |dy|) over the edges. Then I = (2A − B + 2) / 2.</details>

📄 `solutions/p19_shoelace_pick.c`

### P20 🟡 Is a polygon convex? (watch out for the pentagram)
<details><summary>Hint</summary>All turns having the same sign is not enough. The edge direction must also go around exactly once.</details>

📄 `solutions/p20_polygon_convexity.c`

### P21 🔴 Farthest pair of points (rotating calipers)
<details><summary>Hint</summary>For each hull edge, move the far pointer forward while the triangle area grows. The pointer never moves backwards.</details>

📄 `solutions/p21_diameter_calipers.c`

---

## D. Advanced data structures

### P22 🟡 Skip list ordered set: insert, erase, contains, successor
<details><summary>Hint</summary>find_prev fills update[i] with the last node on level i whose key is &lt; x. Insert and erase then splice at those nodes.</details>

📄 `solutions/p22_skip_list_set.c`

### P23 🟡 Treap multiset: k-th smallest and rank
📄 `solutions/p23_treap_order_stats.c`

### P24 🔴 Implicit treap: reverse a range, move a range to the front, range sum
<details><summary>Hint</summary>Split by count into three pieces, act on the middle one, then merge. Always push the reverse flag before you go down into a node.</details>

📄 `solutions/p24_implicit_treap_reverse.c`

### P25 🔴 K-th smallest in a range (persistent segment tree)
<details><summary>Hint</summary>Version i holds the counts of the values in a[0..i−1]. Walk down versions r+1 and l together, using left = C[L[b]] − C[L[a]].</details>

📄 `solutions/p25_kth_in_range_persistent.c`

### P26 🟡 Mo's algorithm: distinct values, and values that appear exactly twice
📄 `solutions/p26_mo_distinct.c`

### P27 🔴 Sqrt decomposition: range add and "count ≥ x"
<details><summary>Hint</summary>Every block keeps a sorted copy and a lazy add. Full blocks use binary search; the partial blocks at the ends are updated directly and re-sorted.</details>

📄 `solutions/p27_sqrt_decomposition.c`

### P28 🟡 LFU cache in O(1)
<details><summary>Hint</summary>Keep one list per frequency, newest at the front, plus min_freq. A put of a new key always resets min_freq to 1.</details>

📄 `solutions/p28_lfu_cache.c`

### P29 🔴 Union-Find with rollback
<details><summary>Hint</summary>Use union by size and no path compression. Each union pushes the attached root onto a stack, and rollback pops them.</details>

📄 `solutions/p29_dsu_rollback.c`

### P30 🟡 LCA in O(1): Euler tour + sparse table
📄 `solutions/p30_lca_euler_sparse.c`

---

## E. Randomised, practical and number theory

### P31 🟢 Reservoir sampling and a uniformity test
📄 `solutions/p31_reservoir_sampling.c`

### P32 🟢 Fisher-Yates vs the biased "obvious" shuffle
<details><summary>Hint</summary>The naive shuffle makes n^n equally likely swap sequences. For n = 3 that is 27 sequences, which cannot split evenly over 6 permutations.</details>

📄 `solutions/p32_shuffle_bias.c`

### P33 🟡 Fixed-block memory pool, and a stack built on it
📄 `solutions/p33_memory_pool.c`

### P34 🟡 Deterministic Miller-Rabin for 64-bit numbers
<details><summary>Hint</summary>Write n − 1 = d·2^s. Use the first 12 primes as bases and unsigned __int128 for mulmod.</details>

📄 `solutions/p34_miller_rabin.c`

### P35 🔴 General CRT (moduli need not be coprime)
<details><summary>Hint</summary>Merge two congruences at a time. A solution exists only if g = gcd(m1, m2) divides r2 − r1. The new modulus is lcm(m1, m2).</details>

📄 `solutions/p35_crt.c`

### P36 🔴 Compatible pairs (x & y == 0) with SOS DP
<details><summary>Hint</summary>y is compatible with x exactly when y is a submask of ~x. Compute sums over submasks for all masks in O(B·2^B).</details>

📄 `solutions/p36_sos_dp.c`

### P37 🟡 Gray code, Gosper's hack, submask enumeration
📄 `solutions/p37_gray_gosper_submasks.c`

### P38 🔴 Global minimum cut (Karger)
<details><summary>Hint</summary>One contraction run succeeds with probability at least 2/(n(n−1)). Repeat about n² ln n times and keep the best cut.</details>

📄 `solutions/p38_karger_min_cut.c`

---

### ✅ Done? 🎉
Solve 30 or more of these, including P04, P08, P13, P14, P21, P24 and P25. That completes **the whole course, Phase 0 to Phase 13**. Next:
- **Revise**: redo one problem from every phase without looking at the solution.
- **Practise**: aim for 2–3 problems a day on an online judge, choosing the topic from the phase you feel weakest in.
- **Build**: use these data structures in your own C projects, for example a memory pool in firmware, a trie for commands, or Dijkstra for routing.
