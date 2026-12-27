# Phase 3 — Practice Problems (39)

**How to practise:**
1. For every problem, **first write the brute force** (usually O(n²) or O(n³)). It is your test oracle.
2. Then write the optimised version and compare the two on random inputs. Every solution in
   `../solutions/` does exactly this, using the small random generator in `common_rand.h`.
3. Use the hint only after 20 minutes of real effort.

Difficulty: 🟢 easy · 🟡 medium · 🔴 hard

| Section | Technique | Problems |
|---------|-----------|----------|
| A | Array basics & in-place tricks | 1 – 5 |
| B | Prefix sums & difference arrays | 6 – 9 |
| C | Two pointers | 10 – 15 |
| D | Sliding window | 16 – 21 |
| E | Kadane, voting, intervals, permutations | 22 – 27 |
| F | Matrices | 28 – 31 |
| G | Strings & pattern matching | 32 – 39 |

---

## A. Array basics & in-place tricks

### P01 🟢 Best time to buy and sell a stock
`prices[i]` is the price on day i. Buy once and sell later to get the maximum profit (0 if no profit is possible).
`[7,1,5,3,6,4] → 5`

<details><summary>Hint</summary>Track the minimum price seen so far.</details>

📄 `solutions/p01_stock_profit.c`

### P02 🟢 Leaders in an array
A leader is strictly greater than everything to its right. `[16,17,4,3,5,2] → 17 5 2`

<details><summary>Hint</summary>Scan from the right and keep the running maximum.</details>

📄 `solutions/p02_leaders.c`

### P03 🟡 Product of the array except self
Compute `out[i]` = the product of all elements except `a[i]`. No division allowed, O(n). `[1,2,3,4] → [24,12,8,6]`

<details><summary>Hint</summary>

out[i] = (product of the elements left of i) × (product of the elements right of i). Build the left products in `out`, then sweep from the right with a running product.
</details>

📄 `solutions/p03_product_except_self.c`

### P04 🟢 Equilibrium (pivot) index
Find the first index where the sum to its left equals the sum to its right. `[1,7,3,6,5,6] → 3`

<details><summary>Hint</summary>right = total − left − a[i]</details>

📄 `solutions/p04_equilibrium.c`

### P05 🟡 All duplicates, O(1) extra space
The n values are in 1..n, and each appears once or twice. List the ones appearing twice. `[4,3,2,7,8,2,3,1] → 2 3`

<details><summary>Hint</summary>

Value v "owns" index v−1. Mark it by negating `a[v-1]`. If it's already negative, v is a duplicate. Restore the signs at the end.
</details>

📄 `solutions/p05_find_duplicates_inplace.c`

---

## B. Prefix sums & difference arrays

### P06 🟡 2D range-sum queries
Preprocess a matrix so that the sum of any rectangle can be answered in O(1).

<details><summary>Hint</summary>

Use S[i][j] with one extra row and column of zeros, then inclusion–exclusion: S[r2+1][c2+1] − S[r1][c2+1] − S[r2+1][c1] + S[r1][c1].
</details>

📄 `solutions/p06_range_sum_2d.c`

### P07 🟡 Flight bookings / maximum overlap
A booking `{first, last, seats}` adds seats to flights first..last. Return the total for every flight.
`[[1,2,10],[2,3,20],[2,5,25]], n=5 → [10,55,45,25,25]`. Also find the maximum number of simultaneous meetings.

<details><summary>Hint</summary>Use a difference array: <code>D[first] += seats; D[last+1] -= seats;</code>, then take a prefix sum.</details>

📄 `solutions/p07_flight_bookings.c`

### P08 🟡 Count the subarrays with an even sum
<details><summary>Hint</summary>

sum(l..r) is even ⇔ P[r+1] and P[l] have the same parity. Count the even and odd prefix sums (including P[0] = 0), then the answer is C(E,2) + C(O,2).
</details>

📄 `solutions/p08_even_sum_subarrays.c`

### P09 🔴 Longest subarray with equal numbers of 0s and 1s
`[0,1,0,0,1,1,0] → 6`

<details><summary>Hint</summary>

Replace 0 by −1. A balanced subarray then has sum 0, which means two equal prefix sums. Prefix sums lie in [−n, n], so you can store the first index of each value in an array of size 2n+1 (no hash map needed).
</details>

📄 `solutions/p09_equal_zeros_ones.c`

---

## C. Two pointers

### P10 🟡 3Sum
Find all **unique** triplets with sum 0. `[-1,0,1,2,-1,-4] → [-1,-1,2] [-1,0,1]`

<details><summary>Hint</summary>

Sort, then fix i and run the two-pointer pair search on the rest. Skip equal values to avoid duplicate triplets: both for i, and for l/r after a hit.
</details>

📄 `solutions/p10_three_sum.c`

### P11 🟡 Container with the most water
Choose two lines to maximise `min(h[l], h[r]) · (r − l)`. `[1,8,6,2,5,4,8,3,7] → 49`

<details><summary>Hint</summary>

Start at both ends and always move the **shorter** line. Keeping it can only give smaller areas.
</details>

📄 `solutions/p11_container_water.c`

### P12 🔴 Trapping rain water
`[0,1,0,2,1,0,1,3,2,1,2,1] → 6`

<details><summary>Hint</summary>

The water above i is min(maxLeft, maxRight) − h[i]. Two-pointer version: whichever side has the smaller running maximum is the bottleneck, so process that side.
</details>

📄 `solutions/p12_trapping_rain_water.c`

### P13 🟢 Merge sorted arrays in place
`a` has m elements followed by n free slots, and `b` has n elements. Merge b into a.

<details><summary>Hint</summary>Fill from the <b>back</b>, so nothing unread gets overwritten.</details>

📄 `solutions/p13_merge_in_place.c`

### P14 🟢 Squares of a sorted array
Return them in sorted order in O(n). `[-4,-1,0,3,10] → [0,1,9,16,100]`

<details><summary>Hint</summary>The largest square is always at one of the two ends.</details>

📄 `solutions/p14_sorted_squares.c`

### P15 🟢 Is s a subsequence of t?
`"abc"` in `"ahbgdc"` → yes.

📄 `solutions/p15_is_subsequence.c`

---

## D. Sliding window

### P16 🟡 First negative number in every window of size k
`[12,-1,-7,8,-15,30,16,28], k=3 → -1 -1 -7 -15 -15 0`

<details><summary>Hint</summary>Keep a queue of the indices of negative numbers, and drop the ones that slide out.</details>

📄 `solutions/p16_first_negative_window.c`

### P17 🟡 Longest substring with at most k distinct characters
`"eceba", k=2 → 3`

<details><summary>Hint</summary>Use <code>count[256]</code> plus a <code>distinct</code> counter that changes when a count moves between 0 and 1.</details>

📄 `solutions/p17_at_most_k_distinct.c`

### P18 🔴 Minimum window substring
Find the smallest substring of s that contains all the characters of t, with multiplicity. `"ADOBECODEBANC", "ABC" → "BANC"`

<details><summary>Hint</summary>

Keep `need[c]` and `missing`. Expand r. While missing == 0, record the window and shrink from l.
</details>

📄 `solutions/p18_min_window_substring.c`

### P19 🟡 Maximum consecutive ones with at most k flips
`[1,1,1,0,0,0,1,1,1,1,0], k=2 → 6`

<details><summary>Hint</summary>This is the longest window containing at most k zeros.</details>

📄 `solutions/p19_max_ones_k_flips.c`

### P20 🟡 Find all anagrams of p in s
`"cbaebabacd", "abc" → [0, 6]`

<details><summary>Hint</summary>

Use a fixed window of size |p|. Keep a counter of how many of the 26 letters currently match, and update it for the 2 letters that change on each slide.
</details>

📄 `solutions/p20_find_anagrams.c`

### P21 🔴 Longest repeating character replacement
You may change at most k characters. Find the longest substring of one repeated letter you can get. `"AABABBA", k=1 → 4`

<details><summary>Hint</summary>

A window is valid if length − (count of its most frequent letter) ≤ k. The running maximum frequency never needs to decrease.
</details>

📄 `solutions/p21_char_replacement.c`

---

## E. Kadane, voting, intervals, permutations

### P22 🟡 Next permutation
Rearrange in place into the next lexicographic order, wrapping around after the last. `[1,3,5,4,2] → [1,4,2,3,5]`

<details><summary>Hint</summary>

1. Find the rightmost i with a[i] < a[i+1].
2. Swap a[i] with the rightmost element bigger than it.
3. Reverse the tail after i.
</details>

📄 `solutions/p22_next_permutation.c`

### P23 🟡 Maximum product subarray
`[2,3,-2,4] → 6`, `[-2,3,-4] → 24`

<details><summary>Hint</summary>Track both the max and the min product ending at i, and swap them when a[i] < 0.</details>

📄 `solutions/p23_max_product_subarray.c`

### P24 🟡 Maximum circular subarray sum
`[5,-3,5] → 10`

<details><summary>Hint</summary>

The answer is max(Kadane, total − minimum subarray), except when every number is negative.
</details>

📄 `solutions/p24_max_circular_subarray.c`

### P25 🔴 Elements appearing more than n/3 times
<details><summary>Hint</summary>Boyer–Moore with two candidates and two counters, then verify both.</details>

📄 `solutions/p25_majority_n3.c`

### P26 🟡 Insert an interval
Insert into a sorted list of non-overlapping intervals and merge as needed. `[[1,3],[6,9]] + [2,5] → [[1,5],[6,9]]`

<details><summary>Hint</summary>Copy the intervals before it, merge everything that overlaps, then copy the rest. O(n).</details>

📄 `solutions/p26_insert_interval.c`

### P27 🟡 Minimum meeting rooms
Meetings are `[start, end)`. `[[0,30],[5,10],[15,20]] → 2`

<details><summary>Hint</summary>

Sort the start times and end times separately, then sweep with two pointers: a start before the next end means one more room.
</details>

📄 `solutions/p27_meeting_rooms.c`

---

## F. Matrices

### P28 🟡 Rotate a matrix 90° by layers (4-way swaps)
<details><summary>Hint</summary>

For each layer and offset, four cells rotate: left → top → right → bottom → left. Keep one temporary.
</details>

📄 `solutions/p28_rotate_matrix_layers.c`

### P29 🟡 Generate a spiral matrix
Fill an n×n matrix with 1..n² in spiral order.

<details><summary>Hint</summary>Use direction vectors (right, down, left, up) and turn right when the next cell is blocked or already filled.</details>

📄 `solutions/p29_spiral_generate.c`

### P30 🟡 Search a row- and column-sorted matrix
<details><summary>Hint</summary>

Start at the top-right. If the value is bigger than the target go left, if smaller go down. That's O(R + C).
</details>

📄 `solutions/p30_staircase_search.c`

### P31 🔴 Set matrix zeroes with O(1) space
<details><summary>Hint</summary>

Use row 0 and column 0 as the markers, plus one extra flag for column 0. Apply the markers bottom-up.
</details>

📄 `solutions/p31_set_matrix_zeroes.c`

---

## G. Strings & pattern matching

### P32 🟢 Longest common prefix
`["flower","flow","flight"] → "fl"`

📄 `solutions/p32_longest_common_prefix.c`

### P33 🟡 String compression in place
`"aabcccccaaa" → "a2bc5a3"`, `"aaaaaaaaaaaa" → "a12"`

<details><summary>Hint</summary>

Use read/write pointers. The output is never longer than the input, so writing in place is safe. Write multi-digit counts digit by digit.
</details>

📄 `solutions/p33_string_compression.c`

### P34 🟢 Is one string a rotation of another?
`"waterbottle", "erbottlewat" → yes`

<details><summary>Hint</summary>Every rotation of a appears inside a + a.</details>

📄 `solutions/p34_string_rotation.c`

### P35 🔴 Repeated substring pattern / smallest period
`"abab" → yes ("ab"×2)`, `"aba" → no`

<details><summary>Hint</summary>

The candidate period is p = n − π[n−1]. The string is a full repetition iff n % p == 0 and p < n.
</details>

📄 `solutions/p35_repeated_pattern_period.c`

### P36 🟡 Repeated DNA sequences
Find all length-10 substrings that occur more than once in a string over ACGT.

<details><summary>Hint</summary>

Encode each letter in 2 bits. A window is then a 20-bit number, a rolling hash with no collisions at all. Count the codes in an array of size 2²⁰.
</details>

📄 `solutions/p36_repeated_dna.c`

### P37 🟡 Z-algorithm applications
Count the occurrences of a pattern, verify Z against brute force, and find the longest prefix that reappears elsewhere in the string.

📄 `solutions/p37_z_applications.c`

### P38 🟡 Reverse words, cleaning up spaces
`"  the sky   is  blue  " → "blue is sky the"`, in place.

<details><summary>Hint</summary>Compact the spaces with read/write pointers, reverse the whole string, then reverse each word.</details>

📄 `solutions/p38_reverse_words_robust.c`

### P39 🟡 Palindrome after deleting at most one character
`"abca" → yes`

<details><summary>Hint</summary>

At the first mismatch, try skipping either the left or the right character, and check whether the rest is a palindrome.
</details>

📄 `solutions/p39_palindrome_one_deletion.c`

---

### ✅ Done?
Solve 30+ of these, then move on to **Phase 4 — Recursion & Backtracking**.
