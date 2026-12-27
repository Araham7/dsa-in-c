# Phase 7 — অনুশীলনী সমস্যা (38)

**এই ফেজ কীভাবে অনুশীলন করবে:**
1. কোড করার আগে জিজ্ঞেস করো: **"পরের কোন বস্তু লাগবে — নতুনতম (stack) নাকি পুরোনোতম (queue)?"**
2. ছোট ইনপুটে stack/queue-এর বিষয়বস্তু কাগজে trace করো। প্রতিটি push আর pop লেখো।
3. Monotonic-stack সমস্যায় লেখো *stack-এ কী আছে* (মান নাকি index? ঊর্ধ্ব নাকি অবরোহী?) আর *বস্তু কখন pop হয়*।
4. প্রতিটি সমাধান `rnd.h` দিয়ে random ইনপুটে ধীর brute-force সংস্করণের সাথে নিজেকে যাচাই করে। নিজের কোডেও তাই করো।

কাঠিন্য: 🟢 সহজ · 🟡 মাঝারি · 🔴 কঠিন

| অংশ | সমস্যা |
|---------|----------|
| A. Stack মৌলিক বিষয় আর বন্ধনী | 1 – 8 |
| B. Expressions | 9 – 14 |
| C. Monotonic stack | 15 – 22 |
| D. বিশেষ stack | 23 – 25 |
| E. Queue আর deque | 26 – 33 |
| F. প্রয়োগ | 34 – 38 |

```mermaid
flowchart TD
    A["সমস্যা"] --> B{"সাম্প্রতিকতম<br/>অমিল জিনিস লাগবে?"}
    B -- হ্যাঁ --> C["stack<br/>(brackets, undo, nested decode)"]
    A --> D{"পরের / আগের<br/>বড় বা ছোট উপাদান লাগবে?"}
    D -- হ্যাঁ --> E["monotonic stack<br/>(index রাখো)"]
    A --> F{"precedence-ওয়ালা operator?"}
    F -- হ্যাঁ --> G["shunting-yard:<br/>operator stack + output / value stack"]
    A --> H{"আগমন ক্রমে<br/>বা স্তরে স্তরে process?"}
    H -- হ্যাঁ --> I["queue / BFS"]
    A --> J{"SLIDING window-এর<br/>max বা min?"}
    J -- হ্যাঁ --> K["monotonic deque"]
```

---

<a id="a-stack-basics--brackets"></a>
## A. Stack মৌলিক বিষয় আর বন্ধনী

<a id="p01--reverse-a-string-and-an-array-using-a-stack"></a>
### P01 🟢 Stack দিয়ে স্ট্রিং আর অ্যারে উল্টাও
📄 `solutions/p01_reverse_with_stack.c`

<a id="p02--balanced-brackets-"></a>
### P02 🟢 সুষম বন্ধনী `()[]{}`
<details><summary>ইঙ্গিত</summary>খোলা বন্ধনী push করো। বন্ধ বন্ধনীতে top মিলে যাওয়া খোলা বন্ধনী হতে হবে। শেষে stack ফাঁকা হতে হবে।</details>

📄 `solutions/p02_balanced_brackets.c`

<a id="p03--minimum-number-of-brackets-to-add-to-make-a-string-of---valid"></a>
### P03 🟢 `(` `)`-এর স্ট্রিং বৈধ করতে যোগ করার ন্যূনতম বন্ধনী
<details><summary>ইঙ্গিত</summary>আসল stack লাগে না, শুধু অমিল <code>(</code>-এর কাউন্টার। খোলা ছাড়া <code>)</code>-এ একটি বাড়তি <code>(</code> লাগে।</details>

📄 `solutions/p03_min_add_to_valid.c`

<a id="p04--longest-valid-parentheses-substring"></a>
### P04 🔴 দীর্ঘতম বৈধ বন্ধনী substring
<details><summary>ইঙ্গিত</summary>Index push করো, −1-কে "base" হিসেবে শুরু করে। <code>)</code>-এ pop করো। stack ফাঁকা হলে এই index নতুন base হিসেবে push করো। নইলে দৈর্ঘ্য <code>i − top</code>।</details>

📄 `solutions/p04_longest_valid_parentheses.c`

<a id="p05--repeatedly-remove-adjacent-equal-characters-abbaca--ca"></a>
### P05 🟢 পাশাপাশি সমান অক্ষর বারবার সরাও (`"abbaca"` → `"ca"`)
📄 `solutions/p05_remove_adjacent_duplicates.c`

<a id="p06--simplify-a-unix-path-abc--c"></a>
### P06 🟡 Unix path সরল করো (`"/a/./b/../../c/"` → `"/c"`)
<details><summary>ইঙ্গিত</summary><code>/</code>-এ ভাঙো। Folder নাম push করো, <code>..</code>-এ pop করো, আর <code>.</code> ও ফাঁকা অংশ উপেক্ষা করো।</details>

📄 `solutions/p06_simplify_path.c`

<a id="p07--decode-a-string-3a2c--accaccacc"></a>
### P07 🟡 স্ট্রিং decode করো (`"3[a2[c]]"` → `"accaccacc"`)
<details><summary>ইঙ্গিত</summary><code>[</code>-এ (বর্তমান স্ট্রিং, repeat count) push করে নতুন করে শুরু করো। <code>]</code>-এ pop করে বর্তমান স্ট্রিং count বার popped-টায় জোড়ো।</details>

📄 `solutions/p07_decode_string.c`

<a id="p08--compare-two-strings-typed-with-backspaces-"></a>
### P08 🟢 Backspace (`#`)-সহ টাইপ করা দুটি স্ট্রিং তুলনা করো
📄 `solutions/p08_backspace_compare.c`

---

<a id="b-expressions"></a>
## B. Expression

<a id="p09--infix--postfix-with-multi-digit-numbers-and-variables-output-as-tokens"></a>
### P09 🟡 বহু-অঙ্কের সংখ্যা আর variable-সহ infix → postfix, token হিসেবে আউটপুট
উদাহরণ: `"12 + a*(3 - b)"` → `"12 a 3 b - * +"`। মনে রাখো `^` right-associative।

<details><summary>ইঙ্গিত</summary>top-এর precedence <b>বেশি</b> হলে, বা <b>সমান</b> precedence আর নতুন operator left-associative হলে pop করো।</details>

📄 `solutions/p09_infix_to_postfix.c`

<a id="p10--evaluate-postfix-with-negative-numbers-and-report-errors"></a>
### P10 🟡 ঋণাত্মক সংখ্যাসহ postfix evaluate করো, আর error জানাও
জানানোর error: খুব কম operand, বাকি operand, শূন্য দিয়ে ভাগ, আর ভুল token।

<details><summary>ইঙ্গিত</summary>পুরো token সংখ্যা হিসেবে পড়তে <code>strtoll</code> ব্যবহার করো, যাতে "-3" সংখ্যা আর একা "-" operator। মনে রাখো প্রথম pop <b>ডান</b> operand।</details>

📄 `solutions/p10_eval_postfix.c`

<a id="p11--evaluate-prefix-two-ways-right-to-left-with-a-stack-and-by-recursion"></a>
### P11 🟡 Prefix দুভাবে evaluate করো: stack দিয়ে ডান-থেকে-বাঁয়ে, আর recursion দিয়ে
<details><summary>ইঙ্গিত</summary>ডান থেকে বাঁয়ে স্ক্যানে প্রথম pop <b>বাম</b> operand। Recursive সংস্করণে eval() একটি token পড়ে। সেটি operator হলে দুটি operand-এর জন্য eval() নিজেকে দুবার ডাকে।</details>

📄 `solutions/p11_eval_prefix.c`

<a id="p12--postfix--fully-parenthesised-infix-abc--abc"></a>
### P12 🟡 Postfix → পূর্ণ বন্ধনীযুক্ত infix (`"abc*+"` → `"(a+(b*c))"`)
<details><summary>ইঙ্গিত</summary>স্ট্রিংয়ের stack ব্যবহার করো। Operator-এ b pop, তারপর a, আর "(" a op b ")" push করো।</details>

📄 `solutions/p12_postfix_to_infix.c`

<a id="p13--basic-calculator-----and-unary-minus--23-3----2"></a>
### P13 🔴 Basic calculator: `+ − ( )` আর unary minus (`"-(2+3)"`, `"3 - -(2)"`)
<details><summary>ইঙ্গিত</summary>চলতি ফল আর পরের সংখ্যার চিহ্ন রাখো। "("-এ (result, sign) push করে reset। ")"-এ result = saved + savedSign × result। "-" চিহ্ন উল্টায়।</details>

📄 `solutions/p13_basic_calculator.c`

<a id="p14--calculator-ii-----with-no-parentheses-35--2--5"></a>
### P14 🟡 Calculator II: বন্ধনী ছাড়া `+ − * /` (`"3+5 / 2"` = 5)
<details><summary>ইঙ্গিত</summary>পদের stack ব্যবহার করো আর <b>আগের</b> operator মনে রাখো। + v push করে, − −v push করে, আর * বা / top-কে জায়গাতেই বদলায়। উত্তর stack-এর যোগফল।</details>

📄 `solutions/p14_calculator_ii.c`

---

## C. Monotonic stack

<a id="p15--next-greater-element-to-the-right-and-previous-smaller-element-to-the-left"></a>
### P15 🟢 ডানে next greater element আর বাঁয়ে previous smaller element
📄 `solutions/p15_next_greater.c`

<a id="p16--next-greater-element-in-a-circular-array"></a>
### P16 🟡 Circular অ্যারেতে next greater element
<details><summary>ইঙ্গিত</summary>i-কে 2n−1 থেকে 0 পর্যন্ত লুপ করো, a[i % n] দিয়ে। উত্তর লেখো শুধু i < n হলে।</details>

📄 `solutions/p16_next_greater_circular.c`

<a id="p17--daily-temperatures-how-many-days-until-a-warmer-day"></a>
### P17 🟢 Daily temperatures: উষ্ণ দিন আসতে কত দিন?
<details><summary>ইঙ্গিত</summary><b>Index</b> রাখো। উষ্ণ দিন index j pop করলে j-এর উত্তর i − j।</details>

📄 `solutions/p17_daily_temperatures.c`

<a id="p18--online-stock-span-prices-arrive-one-per-day"></a>
### P18 🟡 Online stock span (প্রতিদিন একটি দাম আসে)
<details><summary>ইঙ্গিত</summary>(price, span) জোড়ার stack ব্যবহার করো। আজকের ≤ দামের প্রতিটি জোড়া pop করে তার span আজকেরটায় যোগ করো।</details>

📄 `solutions/p18_stock_span.c`

<a id="p19--largest-rectangle-in-a-histogram-leftright-boundary-method"></a>
### P19 🔴 Histogram-এ বৃহত্তম আয়তক্ষেত্র (left/right-boundary পদ্ধতি)
<details><summary>ইঙ্গিত</summary>left[i] = previous smaller আর right[i] = next smaller খোঁজো। তারপর ক্ষেত্রফল = h[i] × (right − left − 1)।</details>

📄 `solutions/p19_largest_rectangle.c`

<a id="p20--maximal-rectangle-of-1s-in-a-binary-matrix"></a>
### P20 🔴 Binary matrix-এ 1-এর maximal rectangle
<details><summary>ইঙ্গিত</summary>প্রতিটি সারির পর heights[j] = সেই সারিতে শেষ হওয়া পরপর 1। তখন প্রতিটি সারি একটি histogram, তাই P19 দিয়ে সমাধান করো।</details>

📄 `solutions/p20_maximal_rectangle.c`

<a id="p21--sum-of-minsubarray-over-all-subarrays-mod-1e97"></a>
### P21 🔴 সব subarray-তে min(subarray)-এর যোগফল, mod 1e9+7
<details><summary>ইঙ্গিত</summary>a[i] হলো left × right-টি subarray-এর ন্যূনতম। এক দিকে <b>strict</b> আর অন্য দিকে <b>non-strict</b> ব্যবহার করো যাতে সমতা একবারই গোনা হয়।</details>

📄 `solutions/p21_sum_subarray_minimums.c`

<a id="p22--remove-k-digits-to-get-the-smallest-number-1432219-k3--1219"></a>
### P22 🟡 ক্ষুদ্রতম সংখ্যা পেতে k-টি অঙ্ক সরাও (`"1432219"`, k=3 → `"1219"`)
<details><summary>ইঙ্গিত</summary>Greedy হও: আগের অঙ্ক বর্তমানের চেয়ে বড় আর k > 0 হলে pop করো। বাকি k শেষ থেকে সরাও, তারপর সামনের শূন্য সরাও।</details>

📄 `solutions/p22_remove_k_digits.c`

---

<a id="d-special-stacks"></a>
## D. বিশেষ stack

<a id="p23--stack-with-o1-get_min-and-get_max-space-saving-version"></a>
### P23 🟡 O(1) get_min আর get_max-সহ stack (জায়গা বাঁচানো সংস্করণ)
<details><summary>ইঙ্গিত</summary><code>mins</code>-এ push শুধু x ≤ বর্তমান min হলে। Pop-এর সময় মান তার top-এর সমান হলে <code>mins</code>-ও pop করো।</details>

📄 `solutions/p23_min_max_stack.c`

<a id="p24--two-stacks-in-one-array-without-wasting-space"></a>
### P24 🟢 একটি অ্যারেতে দুটি stack, জায়গা নষ্ট না করে
<details><summary>ইঙ্গিত</summary>একটি stack বাঁ থেকে বাড়ে, অন্যটি ডান থেকে। দুই top মিললে তবেই অ্যারে ভরা।</details>

📄 `solutions/p24_two_stacks_one_array.c`

<a id="p25--sort-a-stack-a-using-one-extra-stack-b-using-only-recursion"></a>
### P25 🟡 Stack sort করো (a) একটি বাড়তি stack দিয়ে, (b) শুধু recursion দিয়ে
📄 `solutions/p25_sort_stack.c`

---

<a id="e-queues--deques"></a>
## E. Queue আর deque

<a id="p26--design-a-circular-queue-enqueue-dequeue-front-rear-full-empty"></a>
### P26 🟢 Circular queue নকশা করো (enqueue, dequeue, front, rear, full, empty)
📄 `solutions/p26_circular_queue.c`

<a id="p27--design-a-circular-deque"></a>
### P27 🟡 Circular deque নকশা করো
<details><summary>ইঙ্গিত</summary>head পেছনে নিতে <code>(head − 1 + k) % k</code> ব্যবহার করো। + k index ঋণাত্মক হওয়া আটকায়।</details>

📄 `solutions/p27_circular_deque.c`

<a id="p28--queue-using-two-stacks-and-count-the-moves-to-prove-o1-amortised"></a>
### P28 🟡 দুটি stack দিয়ে queue, আর O(1) amortised প্রমাণে move গোনো
📄 `solutions/p28_queue_two_stacks.c`

<a id="p29--stack-using-one-queue"></a>
### P29 🟢 একটি queue দিয়ে stack
<details><summary>ইঙ্গিত</summary>x enqueue-এর পর পুরোনো size-টি উপাদান পেছনে ঘোরাও। x এখন সামনে।</details>

📄 `solutions/p29_stack_one_queue.c`

<a id="p30--first-non-repeating-character-in-a-stream"></a>
### P30 🟡 Stream-এ প্রথম অপুনরাবৃত্ত অক্ষর
<details><summary>ইঙ্গিত</summary>একটি count অ্যারে আর প্রার্থীর queue রাখো। front-এর গণনা 1-এর বেশি থাকলে সরাও।</details>

📄 `solutions/p30_first_non_repeating_stream.c`

<a id="p31--generate-the-binary-numbers-1n-with-a-queue"></a>
### P31 🟢 Queue দিয়ে বাইনারি সংখ্যা 1..n বানাও
📄 `solutions/p31_binary_numbers.c`

<a id="p32--reverse-the-first-k-elements-of-a-queue"></a>
### P32 🟢 Queue-এর প্রথম k-টি উপাদান উল্টাও
📄 `solutions/p32_reverse_first_k.c`

<a id="p33--interleave-the-first-half-of-a-queue-with-the-second-half"></a>
### P33 🟡 Queue-এর প্রথম অর্ধেক দ্বিতীয় অর্ধেকের সাথে পালা করে মেলাও
📄 `solutions/p33_interleave_halves.c`

---

<a id="f-applications"></a>
## F. প্রয়োগ

<a id="p34--sliding-window-maximum-in-on"></a>
### P34 🔴 O(n)-এ sliding window maximum
<details><summary>ইঙ্গিত</summary>সামনে থেকে পেছনে অবরোহী মানের index-এর deque রাখো। পেছন থেকে ছোট মান pop করো, আর front window ছাড়লেই pop করো।</details>

📄 `solutions/p34_sliding_window_max.c`

<a id="p35--rotting-oranges-multi-source-bfs"></a>
### P35 🟡 পচা কমলা (multi-source BFS)
<details><summary>ইঙ্গিত</summary>সময় 0-তে <b>প্রতিটি</b> পচা কমলা queue-তে রাখো। ঘরের BFS স্তর হলো সেটি পচার মিনিট।</details>

📄 `solutions/p35_rotting_oranges.c`

<a id="p36--shortest-path-in-a-binary-maze-8-directions"></a>
### P36 🟡 Binary maze-এ shortest path (8 দিক)
📄 `solutions/p36_shortest_path_maze.c`

<a id="p37--round-robin-cpu-scheduling-completion-and-waiting-times"></a>
### P37 🟡 Round-robin CPU scheduling: completion আর waiting time
<details><summary>ইঙ্গিত</summary>সামনের process min(q, remaining) সময় চালাও। শেষ না হলে আবার পেছনে enqueue করো।</details>

📄 `solutions/p37_round_robin.c`

### P38 🟡 Asteroid collision
<details><summary>ইঙ্গিত</summary>টিকে থাকাদের stack রাখো। বাঁয়ে-চলা stack-এর ওপরের ডানে-চলাদের সাথে লড়ে যতক্ষণ না সে মরে বা কোনো ডানে-চলা না থাকে।</details>

📄 `solutions/p38_asteroid_collision.c`

---

<a id="-done"></a>
### ✅ শেষ?
এর 30 বা বেশি সমাধান করো, P04, P13, P19 আর P34 (চারটি 🔴 চিরাচরিত) সহ, তারপর **Phase 8 — Hashing**-এ যাও।
