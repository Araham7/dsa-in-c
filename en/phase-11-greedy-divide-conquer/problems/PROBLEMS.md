# Phase 11 — Practice Problems (38)

**How to practise this phase:**
1. For every greedy idea, write down **the rule** ("sort by end", "take the biggest affordable") and then try to **break it** with a small counter-example before you code.
2. Write the **brute force first** (all subsets, all orders, or a small DP). Then compare your greedy with it on random inputs.
   Every solution here does exactly that, and that's the main skill of this phase.
3. For divide and conquer, write down the **three parts** (divide / conquer / combine) and the **recurrence**, then get the
   complexity from the master theorem.
4. The shared helpers are `heap.h`, `dsu.h` and `rnd.h`.

Difficulty: 🟢 easy · 🟡 medium · 🔴 hard

| Section | Problems |
|---------|----------|
| A. Greedy classics | 1 – 10 |
| B. Greedy with sorting, heaps and two pointers | 11 – 18 |
| C. Greedy on digits, strings and numbers | 19 – 24 |
| D. Divide and conquer | 25 – 32 |
| E. More D&C and voting | 33 – 38 |

```mermaid
flowchart TD
    A["problem"] --> B{"intervals?"}
    B -- Yes --> B1["merge: sort by start<br/>keep/stab/remove: sort by end<br/>rooms: +1/-1 sweep"]
    A --> C{"repeatedly pick<br/>best available?"}
    C -- Yes --> C1["heap greedy"]
    A --> D{"pairing / matching<br/>after sorting?"}
    D -- Yes --> D1["two pointers"]
    A --> E{"smallest result<br/>after deletions?"}
    E -- Yes --> E1["monotonic stack"]
    A --> F{"split in halves and<br/>combine?"}
    F -- Yes --> F1["divide and conquer<br/>(+ master theorem)"]
    A --> G{"huge exponent / recurrence?"}
    G -- Yes --> G1["fast power /<br/>matrix exponentiation"]
```

---

## A. Greedy classics

### P01 🟢 Assign cookies
<details><summary>Hint</summary>Sort both lists. Give each child the smallest cookie that's big enough.</details>

📄 `solutions/p01_assign_cookies.c`

### P02 🟢 Lemonade change
<details><summary>Hint</summary>For a 20, give back 10 + 5 before 5 + 5 + 5. Fives are more valuable to keep.</details>

📄 `solutions/p02_lemonade_change.c`

### P03 🟡 Gas station circuit
<details><summary>Hint</summary>If the tank goes negative at station i, no start between the current start and i can work. Restart from i + 1.</details>

📄 `solutions/p03_gas_station.c`

### P04 🔴 Candy distribution
<details><summary>Hint</summary>Make two passes: left to right for the left neighbours, then right to left (taking the max) for the right neighbours.</details>

📄 `solutions/p04_candy.c`

### P05 🔴 Minimum taps to water a garden (also video stitching)
<details><summary>Hint</summary>Turn each tap into an interval, keep the farthest reach for each start point, then run "jump game II".</details>

📄 `solutions/p05_jump_game_cover.c`

### P06 🟡 Non-overlapping intervals (fewest removals)
📄 `solutions/p06_non_overlapping_intervals.c`

### P07 🟡 Minimum arrows to burst balloons
<details><summary>Hint</summary>Sort by end. Compare values in the comparator; don't subtract them, because the coordinates can be near INT_MIN or INT_MAX.</details>

📄 `solutions/p07_burst_balloons_arrows.c`

### P08 🟡 Meeting rooms II, with the room assignment
<details><summary>Hint</summary>Keep one min-heap of (end time, room) for busy rooms and another of free room numbers.</details>

📄 `solutions/p08_meeting_rooms.c`

### P09 🟢 Merge intervals, and insert an interval in O(n)
📄 `solutions/p09_insert_merge_intervals.c`

### P10 🟡 Partition labels
<details><summary>Hint</summary>Record the last index of each letter. Extend the current part's end to the last index of every letter you see; cut when you reach that end.</details>

📄 `solutions/p10_partition_labels.c`

---

## B. Greedy with sorting, heaps and two pointers

### P11 🟡 Task scheduler with cooldown
<details><summary>Hint</summary>The answer is max(total tasks, (maxf − 1)(n + 1) + k), where maxf is the highest frequency and k is how many tasks have it.</details>

📄 `solutions/p11_task_scheduler.c`

### P12 🟡 Reorganise a string so no two neighbours are equal
<details><summary>Hint</summary>It's impossible if some letter appears more than ⌈n/2⌉ times. Otherwise, fill the even positions first, starting with the most frequent letter.</details>

📄 `solutions/p12_reorganize_string.c`

### P13 🔴 IPO: maximise capital after k projects
<details><summary>Hint</summary>Sort by required capital. Push every project you can now afford into a max-heap of profits, then pop the best.</details>

📄 `solutions/p13_ipo.c`

### P14 🔴 Course schedule III (durations and deadlines)
<details><summary>Hint</summary>Go through the courses in deadline order. If you run late, drop the <b>longest</b> course taken so far (use a max-heap).</details>

📄 `solutions/p14_course_schedule_deadlines.c`

### P15 🟢 Minimum railway platforms
📄 `solutions/p15_min_platforms.c`

### P16 🟡 Boats to save people
<details><summary>Hint</summary>The heaviest person must leave in some boat. Pair them with the lightest if the two fit together.</details>

📄 `solutions/p16_boats_two_pointers.c`

### P17 🟡 Queue reconstruction by height
<details><summary>Hint</summary>Sort tallest first (ties: k ascending), then insert each person at index k.</details>

📄 `solutions/p17_queue_reconstruction.c`

### P18 🟡 Two-city scheduling
<details><summary>Hint</summary>Sort by a[i] − b[i]. The first half go to city A.</details>

📄 `solutions/p18_two_city_scheduling.c`

---

## C. Greedy on digits, strings and numbers

### P19 🟡 Largest number formed from an array
<details><summary>Hint</summary>Put a before b when a + b > b + a as strings. Watch the all-zeros case.</details>

📄 `solutions/p19_largest_number.c`

### P20 🔴 Remove duplicate letters (lexicographically smallest result)
<details><summary>Hint</summary>Use a monotonic stack. Pop a bigger top only if that letter appears again later.</details>

📄 `solutions/p20_remove_duplicate_letters.c`

### P21 🟡 Monotone increasing digits
📄 `solutions/p21_monotone_digits.c`

### P22 🔴 Minimum refuelling stops
<details><summary>Hint</summary>Use hindsight: remember every station you pass in a max-heap, and refuel from the biggest only when you're about to run out.</details>

📄 `solutions/p22_min_refuel_stops.c`

### P23 🟡 Minimum deletions to make character frequencies unique
📄 `solutions/p23_unique_frequencies.c`

### P24 🟡 Broken calculator (×2 and −1)
<details><summary>Hint</summary>Work <b>backwards</b> from Y: halve it if it's even, add 1 if it's odd.</details>

📄 `solutions/p24_broken_calculator.c`

---

## D. Divide and conquer

### P25 🟢 pow(x, n) for any int n, including INT_MIN
📄 `solutions/p25_pow_double.c`

### P26 🔴 Count of range sums
<details><summary>Hint</summary>Use merge sort on the prefix sums. While merging, for each left element the valid right elements form a window that only moves rightwards.</details>

📄 `solutions/p26_count_range_sums.c`

### P27 🟡 Different ways to add parentheses
📄 `solutions/p27_ways_to_parenthesize.c`

### P28 🟡 Beautiful array
<details><summary>Hint</summary>Put the odds on the left and the evens on the right. Both halves are scaled copies of smaller beautiful arrays.</details>

📄 `solutions/p28_beautiful_array.c`

### P29 🔴 Median of two sorted arrays in O(log(min(m, n)))
<details><summary>Hint</summary>Binary search a cut in the smaller array so that the left side holds half of all the elements and every left element ≤ every right element.</details>

📄 `solutions/p29_median_two_sorted.c`

### P30 🟡 Search a row- and column-sorted matrix (staircase vs D&C)
📄 `solutions/p30_search_sorted_matrix.c`

### P31 🟡 Super pow: a^b mod 1337 with b given as an array of digits
📄 `solutions/p31_super_pow.c`

### P32 🔴 Matrix exponentiation: tribonacci(10¹⁸) and counting walks of length k
📄 `solutions/p32_matrix_exp_recurrence.c`

---

## E. More D&C and voting

### P33 🟡 Multiply strings
📄 `solutions/p33_multiply_strings.c`

### P34 🟡 Majority element II (more than n/3 times)
<details><summary>Hint</summary>Use Boyer-Moore with two candidates. Always verify them with a second counting pass.</details>

📄 `solutions/p34_majority_n3.c`

### P35 🔴 Skyline with a sweep line and heap, checked against the D&C version
📄 `solutions/p35_skyline_heap.c`

### P36 🟡 Sort a linked list (top-down, and bottom-up with O(1) memory)
📄 `solutions/p36_sort_linked_list.c`

### P37 🟡 Construct a quad tree from an image
<details><summary>Hint</summary>Use a 2-D prefix sum. A square is uniform if its black count is 0 or s².</details>

📄 `solutions/p37_quad_tree.c`

### P38 🟡 Nuts and bolts matching
<details><summary>Hint</summary>Use quicksort-style partitioning: a nut partitions the bolts, then the matching bolt partitions the nuts.</details>

📄 `solutions/p38_nuts_and_bolts.c`

---

### ✅ Done?
Solve 30 or more of these, including P04, P14, P22, P26 and P29, then move on to **Phase 12 — Dynamic programming**.
