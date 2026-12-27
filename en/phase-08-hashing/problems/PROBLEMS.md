# Phase 8 — Practice Problems (38)

**How to practise this phase:**
1. First ask: **"What do I need to look up instantly?"** Whatever that is becomes the key of your map or set.
2. Decide what the **value** holds: a count, the first index, the last index, or a pointer.
3. If the keys are small (letters, digits, values 0..k), use a plain array. It *is* a hash table.
4. Every solution includes `rnd.h` and checks itself against a slow brute force on random inputs.
   Most use `hmap.h` (a `long long → long long` map). The rolling-hash ones use `rhash.h` (a double hash).
   Read both headers before you start. They are short.

Difficulty: 🟢 easy · 🟡 medium · 🔴 hard

| Section | Problems |
|---------|----------|
| A. Frequency counting | 1 – 8 |
| B. Pairs and prefix sums | 9 – 15 |
| C. Sets and sliding windows | 16 – 21 |
| D. Rolling hash | 22 – 27 |
| E. Design your own table | 28 – 33 |
| F. Applications | 34 – 38 |

```mermaid
flowchart TD
    A["problem"] --> B{"counting things?<br/>anagrams, duplicates, top-k"}
    B -- Yes --> B1["count map<br/>(array if the alphabet is small)"]
    A --> C{"pair / tuple<br/>with a target sum?"}
    C -- Yes --> C1["complement lookup<br/>or meet in the middle"]
    A --> D{"SUBARRAY sum / balance / divisibility?"}
    D -- Yes --> D1["prefix sum + map<br/>count, or first index"]
    A --> E{"window with distinct /<br/>needed characters?"}
    E -- Yes --> E1["sliding window + count map"]
    A --> F{"comparing SUBSTRINGS?"}
    F -- Yes --> F1["rolling hash<br/>+ binary search on length"]
```

---

## A. Frequency counting

### P01 🟢 Valid anagram: lowercase, any bytes, and a phrase version that ignores case and punctuation
<details><summary>Hint</summary>Add +1 for each character of a and −1 for each character of b; every count must end at 0. Index with <code>(unsigned char)</code> because <code>char</code> may be signed.</details>

📄 `solutions/p01_valid_anagram.c`

### P02 🟡 Group anagrams (groups in order of first appearance)
<details><summary>Hint</summary>The key of a group is the word with its letters sorted. Hash that key. Because two different keys could share a hash, compare the stored key too.</details>

📄 `solutions/p02_group_anagrams.c`

### P03 🟢 First unique character, in one pass over the string
<details><summary>Hint</summary>Store <code>first[c]</code> = the index of c, or −2 once c repeats. The answer is the smallest value ≥ 0.</details>

📄 `solutions/p03_first_unique_char.c`

### P04 🟡 Top-k frequent elements in O(n), ties broken by smaller value
<details><summary>Hint</summary>Count with a map, then <b>bucket by count</b> (a count is at most n), then walk the buckets from n down to 1.</details>

📄 `solutions/p04_top_k_frequent.c`

### P05 🟡 Valid Sudoku (no repeats in any row, column or 3×3 box)
<details><summary>Hint</summary>Use three arrays of 9-bit masks. The box index is <code>(r/3)*3 + c/3</code>.</details>

📄 `solutions/p05_valid_sudoku.c`

### P06 🟢 Ransom note from magazine letters, plus a whole-word version
📄 `solutions/p06_ransom_note.c`

### P07 🟢 Isomorphic strings (`"egg"`/`"add"` yes, `"badc"`/`"baba"` no)
<details><summary>Hint</summary>Use <b>two</b> maps, s→t and t→s. One map is not enough: it misses two letters mapping to the same letter.</details>

📄 `solutions/p07_isomorphic_strings.c`

### P08 🟢 Word pattern (`"abba"` / `"dog cat cat dog"`)
📄 `solutions/p08_word_pattern.c`

---

## B. Pairs and prefix sums

### P09 🟢 Count the pairs i < j with a[i] + a[j] = k (values can repeat)
<details><summary>Hint</summary>Before inserting a[j], add <code>count[k − a[j]]</code> to the answer.</details>

📄 `solutions/p09_count_pairs_sum_k.c`

### P10 🟡 Number of distinct pairs of values with difference k (k = 0 is a special case)
📄 `solutions/p10_pairs_difference_k.c`

### P11 🟡 4-Sum count across four arrays: A+B+C+D = 0
<details><summary>Hint</summary>Meet in the middle: put all A+B sums in a map, then look up −(C+D). That is O(n²) instead of O(n⁴).</details>

📄 `solutions/p11_four_sum_count.c`

### P12 🟡 Longest subarray with sum exactly k (negative numbers allowed)
<details><summary>Hint</summary>Map each prefix value to its <b>first</b> index. Never overwrite an entry, and start with <code>{0 : −1}</code>.</details>

📄 `solutions/p12_longest_subarray_sum_k.c`

### P13 🟢 Does a zero-sum subarray exist? Return one.
📄 `solutions/p13_zero_sum_subarray.c`

### P14 🟡 Longest subarray with equal numbers of 0s and 1s
<details><summary>Hint</summary>Turn every 0 into −1. Then you want the longest subarray with sum 0, and the balance fits in an array of size 2n+1.</details>

📄 `solutions/p14_equal_zeros_ones.c`

### P15 🟡 Count subarrays whose sum is divisible by k
<details><summary>Hint</summary>Count equal remainders of the prefix sums. In C, <code>-7 % 5</code> is −2, so use <code>((p % k) + k) % k</code>.</details>

📄 `solutions/p15_subarrays_divisible_by_k.c`

---

## C. Sets and sliding windows

### P16 🟢 Duplicate within distance k: (a) last-index map, (b) sliding-window set
📄 `solutions/p16_duplicate_within_k.c`

### P17 🟢 Intersection of two arrays with multiplicity
📄 `solutions/p17_intersection_counts.c`

### P18 🟡 Longest substring without repeating characters
<details><summary>Hint</summary>Use <code>left = max(left, last[c] + 1)</code>. The <b>max</b> matters: try "abba".</details>

📄 `solutions/p18_longest_no_repeat.c`

### P19 🔴 Minimum window substring
<details><summary>Hint</summary>Track <code>need[c]</code> and a single <code>missing</code> counter. Expand the window on the right, and shrink it from the left while <code>missing == 0</code>.</details>

📄 `solutions/p19_minimum_window.c`

### P20 🟡 Count the distinct values in every window of size k
📄 `solutions/p20_distinct_in_windows.c`

### P21 🟡 Find all anagrams of p in s
<details><summary>Hint</summary>Keep a fixed window and a counter <code>diff</code> of how many letters have a count different from p's. A match is <code>diff == 0</code>, and each step is O(1).</details>

📄 `solutions/p21_find_all_anagrams.c`

---

## D. Rolling hash

### P22 🟡 Repeated 10-letter DNA sequences
<details><summary>Hint</summary>A, C, G and T need only 2 bits each, so a window is an exact 20-bit number: a rolling hash with no collisions.</details>

📄 `solutions/p22_repeated_dna.c`

### P23 🔴 Longest duplicated substring
<details><summary>Hint</summary>If a repeat of length L exists, so does one of length L−1. That lets you binary search on L. For each L, put the hash of every window into a set.</details>

📄 `solutions/p23_longest_duplicate_substring.c`

### P24 🟡 Count the distinct substrings (n up to about 2000)
📄 `solutions/p24_count_distinct_substrings.c`

### P25 🔴 Longest common substring of two strings
<details><summary>Hint</summary>Binary search on the length. Put the windows of a into a set, then scan the windows of b. Use the <b>same</b> hash parameters for both strings.</details>

📄 `solutions/p25_longest_common_substring.c`

### P26 🟡 Smallest period of a string (`"abcabcabc"` → 3)
<details><summary>Hint</summary>p must divide n, and s has period p exactly when the prefix of length n−p equals the suffix of length n−p.</details>

📄 `solutions/p26_string_period.c`

### P27 🔴 Palindrome queries in O(1), and the longest palindrome
<details><summary>Hint</summary>Build a hash of s and a hash of reverse(s). s[l..r] corresponds to rev[n−1−r .. n−1−l].</details>

📄 `solutions/p27_palindrome_queries.c`

---

## E. Design your own table

### P28 🟡 Design a HashMap (put/get/remove) with chaining and a node free-list
📄 `solutions/p28_design_hashmap.c`

### P29 🟡 Design a HashSet with double hashing, tombstones and growth
<details><summary>Hint</summary>Use a power-of-two capacity and an <b>odd</b> step. Then gcd(step, cap) = 1, so the probes visit every slot.</details>

📄 `solutions/p29_design_hashset_double.c`

### P30 🟡 A set with insert, remove and get_random, all in O(1)
<details><summary>Hint</summary>Keep the values in an array and a map from value to index. To remove, move the <b>last</b> element into the hole.</details>

📄 `solutions/p30_randomized_set.c`

### P31 🟡 Time-based key-value store
<details><summary>Hint</summary>Map each key to an array of (time, value) pairs. Times arrive in increasing order, so the array is sorted and get() is a binary search.</details>

📄 `solutions/p31_time_based_kv.c`

### P32 🟡 String interning: give each distinct string a small integer id
📄 `solutions/p32_string_interning.c`

### P33 🔴 Cuckoo hashing: O(1) worst-case lookup
<details><summary>Hint</summary>Each key has exactly two possible homes. To insert, kick the current occupant to its other home. If the kicking goes on too long, rebuild with new hash functions.</details>

📄 `solutions/p33_cuckoo_hashing.c`

---

## F. Applications

### P34 🔴 Max points on a line
<details><summary>Hint</summary>For each anchor point, group the other points by direction. Store the direction as a reduced fraction (dy/g, dx/g) with a fixed sign, <b>never</b> as a float. Duplicate points count for every line through the anchor.</details>

📄 `solutions/p34_max_points_on_line.c`

### P35 🟡 Copy a list with random pointers
<details><summary>Hint</summary>Map each old node's address to its new node's address. Pointers are just numbers, so they work as keys.</details>

📄 `solutions/p35_copy_random_list.c`

### P36 🟡 Brick wall: draw the line that crosses the fewest bricks
📄 `solutions/p36_brick_wall.c`

### P37 🟡 Top-k frequent words (ties broken alphabetically)
📄 `solutions/p37_top_k_words.c`

### P38 🔴 Count subarrays with exactly k distinct values
<details><summary>Hint</summary>exactly(k) = atMost(k) − atMost(k−1). atMost is an ordinary sliding window with a count map.</details>

📄 `solutions/p38_subarrays_k_distinct.c`

---

### ✅ Done?
Solve 30 or more of these, including P12, P19, P23 and P38, then move on to **Phase 9 — Trees**.
