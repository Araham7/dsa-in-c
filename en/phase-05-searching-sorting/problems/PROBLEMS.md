# Phase 5 — Practice Problems (38)

**How to practise this phase:**
1. For binary search problems, first write down the **yes/no question** that turns into
   `no no no … yes yes yes`. The binary search then writes itself.
2. For sorting problems, decide up front whether you need **stability**, **in-place** sorting, or **O(n)**.
3. Every solution in `../solutions/` is checked against brute force or `qsort` on random inputs, using the
   generator in `sort_check.h`. Do the same with yours.

Difficulty: 🟢 easy · 🟡 medium · 🔴 hard

| Section | Problems |
|---------|----------|
| A. Binary search on arrays | 1 – 12 |
| B. Binary search on the answer | 13 – 18 |
| C. Implementing and using sorts | 19 – 28 |
| D. Sorting applications | 29 – 38 |

```mermaid
flowchart TD
    A["searching / sorting problem"] --> B{"is the data sorted,<br/>or can I sort it?"}
    B -- "sorted" --> C{"looking for a value<br/>or a boundary?"}
    C -- "value" --> D["classic binary search"]
    C -- "first / last / count" --> E["lower_bound / upper_bound"]
    B -- "not sorted, but answers<br/>are monotone" --> F["binary search on the answer<br/>+ greedy feasibility check"]
    B -- "need an order" --> G{"special structure?"}
    G -- "small integer keys" --> H["counting / radix sort"]
    G -- "need pair counts across halves" --> I["merge sort + counting"]
    G -- "only the k-th element" --> J["quickselect"]
    G -- "custom order" --> K["qsort with a comparator"]
```

---

## A. Binary search on arrays

### P01 🟢 First and last position of a key
`[5,7,7,8,8,10], 8 → [3,4]`

<details><summary>Hint</summary>lower_bound gives the first position, and upper_bound − 1 gives the last.</details>

📄 `solutions/p01_first_last_position.c`

### P02 🟢 Search insert position
📄 `solutions/p02_search_insert.c`

### P03 🟢 Count the occurrences of a key, and the elements within a value range
<details><summary>Hint</summary>count = upper_bound − lower_bound</details>

📄 `solutions/p03_count_occurrences.c`

### P04 🟡 Search in a rotated sorted array (distinct values)
<details><summary>Hint</summary>One half around mid is always sorted. Check whether the key lies in that half's range.</details>

📄 `solutions/p04_search_rotated.c`

### P05 🔴 Minimum of a rotated array, with duplicates
`[3,1,3,3,3] → 1`

<details><summary>Hint</summary>

When `a[mid] == a[hi]` you can't tell which side holds the minimum, so just do `hi--`. The worst case becomes O(n), which is unavoidable here.
</details>

📄 `solutions/p05_min_rotated_duplicates.c`

### P06 🟡 Find a peak element
<details><summary>Hint</summary>If <code>a[mid] &lt; a[mid+1]</code> you're walking uphill, so a peak exists to the right.</details>

📄 `solutions/p06_peak_element.c`

### P07 🟢 Search a fully sorted 2D matrix
<details><summary>Hint</summary>Treat it as one flat array: index k is cell <code>(k / C, k % C)</code>.</details>

📄 `solutions/p07_search_2d_matrix.c`

### P08 🟡 Single element in a sorted array where every other value appears twice, in O(log n)
<details><summary>Hint</summary>

Before the single element, each pair starts at an even index. Make mid even and check whether `a[mid] == a[mid+1]`.
</details>

📄 `solutions/p08_single_in_sorted_pairs.c`

### P09 🟡 k-th missing positive number
`[2,3,4,7,11], k=5 → 9`

<details><summary>Hint</summary>The number of missing values before index i is <code>a[i] − (i+1)</code>, and it never decreases.</details>

📄 `solutions/p09_kth_missing_positive.c`

### P10 🔴 Median of two sorted arrays in O(log min(n, m))
<details><summary>Hint</summary>

Binary search i, the number of elements taken from the smaller array for the left half, with j = half − i. The split is valid when A[i−1] ≤ B[j] and B[j−1] ≤ A[i].
</details>

📄 `solutions/p10_median_two_sorted.c`

### P11 🟡 Find a value in a mountain array (smallest index)
<details><summary>Hint</summary>Find the peak first, then binary search the ascending side, then the descending side with the comparisons flipped.</details>

📄 `solutions/p11_mountain_array.c`

### P12 🟡 Integer k-th root of x ≤ 10¹⁸
<details><summary>Hint</summary>Use binary search on r. Compute rᵏ step by step, stopping as soon as the product exceeds x, so it never overflows.</details>

📄 `solutions/p12_nth_root.c`

---

## B. Binary search on the answer

### P13 🟡 Koko eating bananas
Find the smallest eating speed that finishes all piles within h hours.

<details><summary>Hint</summary>hours(speed) = Σ ⌈pile / speed⌉, which gets smaller as the speed grows.</details>

📄 `solutions/p13_koko_bananas.c`

### P14 🟡 Ship packages within D days
📄 `solutions/p14_ship_within_days.c`

### P15 🔴 Aggressive cows
Place k cows in stalls so that the minimum distance between any two is as large as possible.

<details><summary>Hint</summary>

This is "maximise the minimum". Test gap g greedily: sort the stalls, put the first cow at the first stall, and put each next cow at the first stall ≥ last + g. Find the **last** g that works.
</details>

📄 `solutions/p15_aggressive_cows.c`

### P16 🔴 Book allocation / split array largest sum
<details><summary>Hint</summary>

Test a limit L greedily: count how many parts you need when each part's sum stays ≤ L. Find the smallest L that needs ≤ m parts.
</details>

📄 `solutions/p16_book_allocation.c`

### P17 🟡 Minimum days to make m bouquets
📄 `solutions/p17_bouquets.c`

### P18 🔴 k-th smallest element in a row- and column-sorted matrix
<details><summary>Hint</summary>

Binary search on the **value** v. Counting the elements ≤ v takes O(n) with a staircase walk from the bottom-left corner.
</details>

📄 `solutions/p18_kth_smallest_matrix.c`

---

## C. Implementing and using sorts

### P19 🟢 Bubble sort: count the passes and swaps
Show that the number of swaps equals the number of inversions.

📄 `solutions/p19_bubble_passes.c`

### P20 🟡 Sort a k-sorted array
Every element is at most k positions away from its sorted position.

<details><summary>Hint</summary>

Insertion sort moves each element at most k steps, so it runs in O(nk). Phase 9 shows an O(n log k) solution with a heap.
</details>

📄 `solutions/p20_k_sorted_insertion.c`

### P21 🟡 A generic stable merge sort, plus multi-key sorting
<details><summary>Hint</summary>

Write it with the same signature as qsort. Take from the right half only when it is **strictly** smaller. Sort by the minor key first, then by the major key.
</details>

📄 `solutions/p21_stable_merge_sort_structs.c`

### P22 🟡 Count inversions in O(n log n)
📄 `solutions/p22_count_inversions.c`

### P23 🟡 Merge k sorted arrays
<details><summary>Hint</summary>Merge the arrays in pairs, divide-and-conquer style. That's O(N log k).</details>

📄 `solutions/p23_merge_k_sorted.c`

### P24 🔴 Quick sort without recursion
Use an explicit stack, a median-of-three pivot, and insertion sort for small ranges.

<details><summary>Hint</summary>Push the larger part onto the stack and loop on the smaller one. The stack depth then stays O(log n).</details>

📄 `solutions/p24_iterative_quicksort.c`

### P25 🟡 k-th largest element (quickselect), and the top k
📄 `solutions/p25_kth_largest_quickselect.c`

### P26 🟡 Sort by frequency
Higher frequency first, and smaller value first on ties.

📄 `solutions/p26_sort_by_frequency.c`

### P27 🟢 Counting sort for characters, and a stable sort of records by grade
📄 `solutions/p27_counting_sort_string.c`

### P28 🟡 Radix sort for fixed-length strings
📄 `solutions/p28_radix_strings.c`

---

## D. Sorting applications

### P29 🟡 Largest number from an array
`[3,30,34,5,9] → "9534330"`

<details><summary>Hint</summary>Put x before y if the string <code>xy</code> > <code>yx</code>. Watch out for an answer that is all zeros.</details>

📄 `solutions/p29_largest_number.c`

### P30 🟡 Minimum number of railway platforms
<details><summary>Hint</summary>

Sort the arrival and departure times separately, then sweep with two pointers. An arrival at the same minute as a departure still needs a platform.
</details>

📄 `solutions/p30_min_platforms.c`

### P31 🟢 Relative sort array
Order the elements as listed in a second array, and put the rest at the end in ascending order.

📄 `solutions/p31_relative_sort.c`

### P32 🟡 H-index (sorting version and O(n) counting version)
📄 `solutions/p32_h_index.c`

### P33 🔴 Maximum gap in O(n)
<details><summary>Hint</summary>

Pigeonhole: use buckets of size ⌈(max−min)/(n−1)⌉. The largest gap is always between buckets, so keep only each bucket's min and max.
</details>

📄 `solutions/p33_maximum_gap.c`

### P34 🟡 Count the unique pairs with difference k
📄 `solutions/p34_pairs_with_difference.c`

### P35 🟢 Smallest difference between two arrays
📄 `solutions/p35_smallest_difference.c`

### P36 🔴 Reverse pairs (i < j and a[i] > 2·a[j])
<details><summary>Hint</summary>

Merge sort again. Before merging two sorted halves, count the pairs with a two-pointer pass. Compute 2·a[j] in `long long`.
</details>

📄 `solutions/p36_reverse_pairs.c`

### P37 🟡 Pancake sorting
The only operation allowed is reversing a prefix. Use at most 2n flips.

📄 `solutions/p37_pancake_sort.c`

### P38 🔴 Minimum swaps to sort
<details><summary>Hint</summary>

Map each element to its sorted position. This forms a permutation made of cycles, and a cycle of length L needs L − 1 swaps.
</details>

📄 `solutions/p38_min_swaps_to_sort.c`

---

### ✅ Done?
Solve 30+ of these, then move on to **Phase 6 — Linked Lists**.
