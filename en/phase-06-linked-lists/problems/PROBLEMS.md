# Phase 6 — Practice Problems (38)

**How to practise this phase:**
1. **Draw** the list as boxes and arrows before writing code, and redraw it after every pointer change.
2. Ask the three edge-case questions every time: *empty list? one node? does the head change?*
3. Test against an array version of the same operation (every solution does this, using `list_util.h`).
4. Run under **valgrind**. A linked-list solution with a leak or an invalid read is not finished.

Difficulty: 🟢 easy · 🟡 medium · 🔴 hard

| Section | Problems |
|---------|----------|
| A. Basics | 1 – 8 |
| B. Reversal | 9 – 13 |
| C. Fast & slow pointers, cycles | 14 – 19 |
| D. Merging & sorting | 20 – 24 |
| E. Classic combinations | 25 – 34 |
| F. Variants & applications | 35 – 38 |

```mermaid
flowchart TD
    A["linked list problem"] --> B{"can the head change?"}
    B -- Yes --> C["use a dummy node<br/>or Node ** (pointer to pointer)"]
    B -- No --> D["plain traversal"]
    A --> E{"need the middle, the n-th from the end,<br/>or cycle info?"}
    E -- Yes --> F["fast & slow pointers"]
    A --> G{"order must be flipped?"}
    G -- Yes --> H["3-pointer reversal<br/>(maybe of half the list)"]
    A --> I{"two sorted lists / sorting?"}
    I -- Yes --> J["merge with dummy + tail<br/>merge sort"]
```

---

## A. Basics

### P01 🟢 Length, iterative and recursive, and even/odd length without counting
<details><summary>Hint</summary>Jump two nodes at a time. If you land exactly on NULL, the length is even.</details>

📄 `solutions/p01_length.c`

### P02 🟢 Search, k-th node, recursive contains
📄 `solutions/p02_search_nth.c`

### P03 🟡 Insert at a 1-based position
Position 1 makes the new node the head, and position len+1 the tail. Reject invalid positions.

<details><summary>Hint</summary>Walk a <code>Node **link</code> forward pos−1 times, then insert at <code>*link</code>.</details>

📄 `solutions/p03_insert_position.c`

### P04 🟡 Delete at a 1-based position and return the value
📄 `solutions/p04_delete_position.c`

### P05 🟢 Remove every node with value v
<details><summary>Hint</summary>Use a dummy node so removing the head needs no special code.</details>

📄 `solutions/p05_remove_all_value.c`

### P06 🟡 Sorted list: (a) keep one copy of each value, (b) remove every value that is duplicated
`[1,2,3,3,4,4,5] → (b) [1,2,5]`

📄 `solutions/p06_dedup_sorted.c`

### P07 🟡 Remove duplicates from an unsorted list, keeping the first occurrences
<details><summary>Hint</summary>Without extra memory it's O(n²): for each node, delete the later copies. With a <code>seen[]</code> array it's O(n).</details>

📄 `solutions/p07_dedup_unsorted.c`

### P08 🟢 Count a value, list → new array, array → reversed list, deep copy
📄 `solutions/p08_list_array_roundtrip.c`

---

## B. Reversal

### P09 🟢 Reverse iteratively
Verify that the same nodes are reused.

📄 `solutions/p09_reverse_iterative.c`

### P10 🟡 Reverse recursively (two ways)
📄 `solutions/p10_reverse_recursive.c`

### P11 🟡 Reverse between positions m and n in one pass
`[1,2,3,4,5], m=2, n=4 → [1,4,3,2,5]`

<details><summary>Hint</summary>Stop at node m−1. Then n−m times, take the node after the segment's first node and move it to the front of the segment.</details>

📄 `solutions/p11_reverse_between.c`

### P12 🔴 Reverse in groups of k (with an option to reverse a short last group too)
📄 `solutions/p12_reverse_k_groups.c`

### P13 🟡 Swap adjacent nodes in pairs
Swap the nodes themselves, not just their values.

📄 `solutions/p13_swap_pairs.c`

---

## C. Fast & slow pointers, cycles

### P14 🟢 Find the middle, then delete it
<details><summary>Hint</summary>To delete, you need the node before the middle, so start the fast pointer two steps ahead.</details>

📄 `solutions/p14_middle_node.c`

### P15 🟡 Remove the n-th node from the end in one pass
📄 `solutions/p15_remove_nth_from_end.c`

### P16 🟢 Detect a cycle
📄 `solutions/p16_detect_cycle.c`

### P17 🟡 Find the start of the cycle and the length of the tail before it
📄 `solutions/p17_cycle_start.c`

### P18 🔴 Find the duplicate number with Floyd
The array has n+1 values in 1..n. Use O(1) space and don't modify the array.

<details><summary>Hint</summary>

Treat `i → a[i]` as a linked list starting at index 0. The duplicated value is where the cycle begins.
</details>

📄 `solutions/p18_find_duplicate_floyd.c`

### P19 🟡 Happy number (Floyd on a function sequence)
📄 `solutions/p19_happy_number.c`

---

## D. Merging & sorting

### P20 🟢 Merge two sorted lists
📄 `solutions/p20_merge_two_sorted.c`

### P21 🟡 Merge k sorted lists in O(N log k)
📄 `solutions/p21_merge_k_lists.c`

### P22 🔴 Sort a list in O(n log n) with O(1) extra space (bottom-up merge sort)
<details><summary>Hint</summary>

Merge runs of size 1, 2, 4, … Write two helpers: `split(h, n)` cuts off the first n nodes, and `merge_into` merges two runs and returns the new tail.
</details>

📄 `solutions/p22_sort_list.c`

### P23 🟡 Insertion sort on a list
📄 `solutions/p23_insertion_sort_list.c`

### P24 🟡 Partition around x, keeping the order in both parts
<details><summary>Hint</summary>Build two lists with two dummies and join them. Remember to set the last node's <code>next</code> to NULL.</details>

📄 `solutions/p24_partition_list.c`

---

## E. Classic combinations

### P25 🟡 Palindrome check in O(1) space, restoring the list
📄 `solutions/p25_palindrome_o1.c`

### P26 🟡 Intersection of two lists (Y shape)
<details><summary>Hint</summary>Walk A then B, and B then A. Both pointers cover the same total distance, so they meet at the junction.</details>

📄 `solutions/p26_intersection.c`

### P27 🟢 Add two numbers stored in reverse digit order
📄 `solutions/p27_add_numbers_reverse.c`

### P28 🟡 Add two numbers stored in forward digit order
📄 `solutions/p28_add_numbers_forward.c`

### P29 🟡 Rotate right by k
📄 `solutions/p29_rotate_list.c`

### P30 🟡 Odd positions first, then even positions
📄 `solutions/p30_odd_even_list.c`

### P31 🔴 Reorder L0 Ln L1 Ln−1 …
<details><summary>Hint</summary>Find the middle, reverse the second half, then interleave the two halves.</details>

📄 `solutions/p31_reorder_list.c`

### P32 🔴 Copy a list with random pointers in O(1) extra space
<details><summary>Hint</summary>Interleave the copies (A A' B B' …), set <code>copy-&gt;random = orig-&gt;random-&gt;next</code>, then split the lists.</details>

📄 `solutions/p32_copy_random_list.c`

### P33 🔴 Flatten a multilevel doubly linked list
📄 `solutions/p33_flatten_multilevel.c`

### P34 🟢 Delete a node given only a pointer to it
📄 `solutions/p34_delete_given_node.c`

---

## F. Variants & applications

### P35 🟡 A deque on a doubly linked list, plus in-place reversal
📄 `solutions/p35_deque_doubly.c`

### P36 🟡 Split a circular list into two circular halves
📄 `solutions/p36_split_circular.c`

### P37 🔴 LRU cache with O(1) get and put
<details><summary>Hint</summary>Use a doubly linked list with sentinels (most recent at the front) plus a key → node table.</details>

📄 `solutions/p37_lru_cache.c`

### P38 🟡 Polynomial multiplication with linked lists
📄 `solutions/p38_polynomial_multiply.c`

---

### ✅ Done?
Solve 30+ of these with clean valgrind runs, then move on to **Phase 7 — Stacks & Queues**.
