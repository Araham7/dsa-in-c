# Phase 7 — Practice Problems (38)

**How to practise this phase:**
1. Before coding, ask: **"Which item do I need next — the newest (stack) or the oldest (queue)?"**
2. Trace the stack/queue contents on paper for a small input. Write down every push and pop.
3. For monotonic-stack problems, write down *what the stack holds* (values or indices? increasing or decreasing?) and *when an item gets popped*.
4. Every solution checks itself against a slow brute-force version on random inputs, using `rnd.h`. Do the same with your own code.

Difficulty: 🟢 easy · 🟡 medium · 🔴 hard

| Section | Problems |
|---------|----------|
| A. Stack basics & brackets | 1 – 8 |
| B. Expressions | 9 – 14 |
| C. Monotonic stack | 15 – 22 |
| D. Special stacks | 23 – 25 |
| E. Queues & deques | 26 – 33 |
| F. Applications | 34 – 38 |

```mermaid
flowchart TD
    A["problem"] --> B{"need the MOST RECENT<br/>unmatched thing?"}
    B -- Yes --> C["stack<br/>(brackets, undo, nested decode)"]
    A --> D{"need the next / previous<br/>greater or smaller element?"}
    D -- Yes --> E["monotonic stack<br/>(store indices)"]
    A --> F{"operators with precedence?"}
    F -- Yes --> G["shunting-yard:<br/>operator stack + output / value stack"]
    A --> H{"process in ARRIVAL order<br/>or level by level?"}
    H -- Yes --> I["queue / BFS"]
    A --> J{"max or min of a<br/>SLIDING window?"}
    J -- Yes --> K["monotonic deque"]
```

---

## A. Stack basics & brackets

### P01 🟢 Reverse a string and an array using a stack
📄 `solutions/p01_reverse_with_stack.c`

### P02 🟢 Balanced brackets `()[]{}`
<details><summary>Hint</summary>Push openers. On a closer, the top must be the matching opener. At the end the stack must be empty.</details>

📄 `solutions/p02_balanced_brackets.c`

### P03 🟢 Minimum number of brackets to add to make a string of `(` `)` valid
<details><summary>Hint</summary>You don't need a real stack, just a counter of unmatched <code>(</code>. A <code>)</code> with nothing open needs one extra <code>(</code>.</details>

📄 `solutions/p03_min_add_to_valid.c`

### P04 🔴 Longest valid parentheses substring
<details><summary>Hint</summary>Push indices, starting with −1 as a "base". On <code>)</code>, pop. If the stack becomes empty, push this index as the new base. Otherwise the length is <code>i − top</code>.</details>

📄 `solutions/p04_longest_valid_parentheses.c`

### P05 🟢 Repeatedly remove adjacent equal characters (`"abbaca"` → `"ca"`)
📄 `solutions/p05_remove_adjacent_duplicates.c`

### P06 🟡 Simplify a Unix path (`"/a/./b/../../c/"` → `"/c"`)
<details><summary>Hint</summary>Split on <code>/</code>. Push folder names, pop on <code>..</code>, and ignore <code>.</code> and empty parts.</details>

📄 `solutions/p06_simplify_path.c`

### P07 🟡 Decode a string (`"3[a2[c]]"` → `"accaccacc"`)
<details><summary>Hint</summary>On <code>[</code>, push (current string, repeat count) and start fresh. On <code>]</code>, pop and append the current string count times to the popped one.</details>

📄 `solutions/p07_decode_string.c`

### P08 🟢 Compare two strings typed with backspaces (`#`)
📄 `solutions/p08_backspace_compare.c`

---

## B. Expressions

### P09 🟡 Infix → postfix with multi-digit numbers and variables, output as tokens
Example: `"12 + a*(3 - b)"` → `"12 a 3 b - * +"`. Remember that `^` is right-associative.

<details><summary>Hint</summary>Pop while the top has <b>higher</b> precedence, or <b>equal</b> precedence and the new operator is left-associative.</details>

📄 `solutions/p09_infix_to_postfix.c`

### P10 🟡 Evaluate postfix with negative numbers, and report errors
Errors to report: too few operands, leftover operands, division by zero, and a bad token.

<details><summary>Hint</summary>Use <code>strtoll</code> to read a whole token as a number, so "-3" is a number while "-" on its own is an operator. Remember the first pop is the <b>right</b> operand.</details>

📄 `solutions/p10_eval_postfix.c`

### P11 🟡 Evaluate prefix two ways: right-to-left with a stack, and by recursion
<details><summary>Hint</summary>Scanning right to left, the first pop is the <b>left</b> operand. In the recursive version, eval() reads one token. If it is an operator, eval() calls itself twice to get the two operands.</details>

📄 `solutions/p11_eval_prefix.c`

### P12 🟡 Postfix → fully parenthesised infix (`"abc*+"` → `"(a+(b*c))"`)
<details><summary>Hint</summary>Use a stack of strings. For an operator, pop b, then a, and push "(" a op b ")".</details>

📄 `solutions/p12_postfix_to_infix.c`

### P13 🔴 Basic calculator: `+ − ( )` and unary minus (`"-(2+3)"`, `"3 - -(2)"`)
<details><summary>Hint</summary>Keep a running result and the sign of the next number. On "(", push (result, sign) and reset. On ")", set result = saved + savedSign × result. A "-" flips the sign.</details>

📄 `solutions/p13_basic_calculator.c`

### P14 🟡 Calculator II: `+ − * /` with no parentheses (`"3+5 / 2"` = 5)
<details><summary>Hint</summary>Use a stack of terms and remember the <b>previous</b> operator. + pushes v, − pushes −v, and * or / change the top in place. The answer is the sum of the stack.</details>

📄 `solutions/p14_calculator_ii.c`

---

## C. Monotonic stack

### P15 🟢 Next greater element to the right and previous smaller element to the left
📄 `solutions/p15_next_greater.c`

### P16 🟡 Next greater element in a circular array
<details><summary>Hint</summary>Loop i from 2n−1 down to 0, using a[i % n]. Only record answers when i < n.</details>

📄 `solutions/p16_next_greater_circular.c`

### P17 🟢 Daily temperatures: how many days until a warmer day?
<details><summary>Hint</summary>Store <b>indices</b>. When a warmer day pops index j, the answer for j is i − j.</details>

📄 `solutions/p17_daily_temperatures.c`

### P18 🟡 Online stock span (prices arrive one per day)
<details><summary>Hint</summary>Use a stack of (price, span) pairs. Pop every pair with price ≤ today's and add its span to today's.</details>

📄 `solutions/p18_stock_span.c`

### P19 🔴 Largest rectangle in a histogram (left/right-boundary method)
<details><summary>Hint</summary>Find left[i] = previous smaller and right[i] = next smaller. Then area = h[i] × (right − left − 1).</details>

📄 `solutions/p19_largest_rectangle.c`

### P20 🔴 Maximal rectangle of 1s in a binary matrix
<details><summary>Hint</summary>After each row, heights[j] = consecutive 1s ending at that row. Each row is then a histogram, so solve it with P19.</details>

📄 `solutions/p20_maximal_rectangle.c`

### P21 🔴 Sum of min(subarray) over all subarrays, mod 1e9+7
<details><summary>Hint</summary>a[i] is the minimum of left × right subarrays. Use <b>strict</b> on one side and <b>non-strict</b> on the other so ties are counted only once.</details>

📄 `solutions/p21_sum_subarray_minimums.c`

### P22 🟡 Remove k digits to get the smallest number (`"1432219"`, k=3 → `"1219"`)
<details><summary>Hint</summary>Be greedy: while the previous digit is bigger than the current one and k > 0, pop it. Remove any leftover k from the end, then strip leading zeros.</details>

📄 `solutions/p22_remove_k_digits.c`

---

## D. Special stacks

### P23 🟡 Stack with O(1) get_min and get_max (space-saving version)
<details><summary>Hint</summary>Push onto <code>mins</code> only when x ≤ current min. When popping, pop <code>mins</code> too if the value equals its top.</details>

📄 `solutions/p23_min_max_stack.c`

### P24 🟢 Two stacks in one array without wasting space
<details><summary>Hint</summary>One stack grows from the left and the other from the right. The array is full only when the two tops meet.</details>

📄 `solutions/p24_two_stacks_one_array.c`

### P25 🟡 Sort a stack (a) using one extra stack, (b) using only recursion
📄 `solutions/p25_sort_stack.c`

---

## E. Queues & deques

### P26 🟢 Design a circular queue (enqueue, dequeue, front, rear, full, empty)
📄 `solutions/p26_circular_queue.c`

### P27 🟡 Design a circular deque
<details><summary>Hint</summary>To move head backwards, use <code>(head − 1 + k) % k</code>. The + k stops the index from going negative.</details>

📄 `solutions/p27_circular_deque.c`

### P28 🟡 Queue using two stacks, and count the moves to prove O(1) amortised
📄 `solutions/p28_queue_two_stacks.c`

### P29 🟢 Stack using one queue
<details><summary>Hint</summary>After enqueueing x, rotate the old size elements to the back. x is now at the front.</details>

📄 `solutions/p29_stack_one_queue.c`

### P30 🟡 First non-repeating character in a stream
<details><summary>Hint</summary>Keep a count array and a queue of candidates. Drop the front while its count is greater than 1.</details>

📄 `solutions/p30_first_non_repeating_stream.c`

### P31 🟢 Generate the binary numbers 1..n with a queue
📄 `solutions/p31_binary_numbers.c`

### P32 🟢 Reverse the first k elements of a queue
📄 `solutions/p32_reverse_first_k.c`

### P33 🟡 Interleave the first half of a queue with the second half
📄 `solutions/p33_interleave_halves.c`

---

## F. Applications

### P34 🔴 Sliding window maximum in O(n)
<details><summary>Hint</summary>Keep a deque of indices with values decreasing from front to back. Pop smaller values from the back, and pop the front once it slides out of the window.</details>

📄 `solutions/p34_sliding_window_max.c`

### P35 🟡 Rotting oranges (multi-source BFS)
<details><summary>Hint</summary>Put <b>every</b> rotten orange in the queue at time 0. The BFS level of a cell is the minute it rots.</details>

📄 `solutions/p35_rotting_oranges.c`

### P36 🟡 Shortest path in a binary maze (8 directions)
📄 `solutions/p36_shortest_path_maze.c`

### P37 🟡 Round-robin CPU scheduling: completion and waiting times
<details><summary>Hint</summary>Run the front process for min(q, remaining). If it isn't finished, enqueue it again at the back.</details>

📄 `solutions/p37_round_robin.c`

### P38 🟡 Asteroid collision
<details><summary>Hint</summary>Keep a stack of survivors. A left-mover fights the right-movers on top of the stack until it dies or no right-mover is left.</details>

📄 `solutions/p38_asteroid_collision.c`

---

### ✅ Done?
Solve 30 or more of these, including P04, P13, P19 and P34 (the four 🔴 classics), then move on to **Phase 8 — Hashing**.
