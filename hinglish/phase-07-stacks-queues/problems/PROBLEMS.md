# Phase 7 — Practice Problems (38)

**Is phase ki practice kaise karein:**
1. Code karne se pehle poochho: **"Mujhe agla kaunsa item chahiye — sabse naya (stack) ya sabse purana (queue)?"**
2. Chhote input ke liye stack/queue ki saamagri kaagaz par trace karo. Har push aur pop likho.
3. Monotonic-stack problems ke liye, likho *stack mein kya hai* (values ya indices? badhta ya ghatta?) aur *item kab pop hota hai*.
4. Har solution `rnd.h` use karke random inputs par dheeme brute-force version se khud ko check karta hai. Apne code ke saath bhi yahi karo.

Difficulty: 🟢 aasaan · 🟡 madhyam · 🔴 mushkil

| Section | Problems |
|---------|----------|
| A. Stack basics aur brackets | 1 – 8 |
| B. Expressions | 9 – 14 |
| C. Monotonic stack | 15 – 22 |
| D. Khaas stacks | 23 – 25 |
| E. Queues aur deques | 26 – 33 |
| F. Upyog | 34 – 38 |

```mermaid
flowchart TD
    A["problem"] --> B{"SABSE HAAL ki<br/>bina match cheez chahiye?"}
    B -- Haan --> C["stack<br/>(brackets, undo, nested decode)"]
    A --> D{"agla / pichhla<br/>bada ya chhota element chahiye?"}
    D -- Haan --> E["monotonic stack<br/>(indices store karo)"]
    A --> F{"precedence wale operators?"}
    F -- Haan --> G["shunting-yard:<br/>operator stack + output / value stack"]
    A --> H{"AAGMAN kram mein<br/>ya level dar level process?"}
    H -- Haan --> I["queue / BFS"]
    A --> J{"SLIDING window ka<br/>max ya min?"}
    J -- Haan --> K["monotonic deque"]
```

---

<a id="a-stack-basics--brackets"></a>
## A. Stack basics aur brackets

<a id="p01--reverse-a-string-and-an-array-using-a-stack"></a>
### P01 🟢 Stack use karke string aur array ulto
📄 `solutions/p01_reverse_with_stack.c`

### P02 🟢 Balanced brackets `()[]{}`
<details><summary>Hint</summary>Openers push karo. Closer par, top matching opener hona chahiye. Aakhir mein stack khaali hona chahiye.</details>

📄 `solutions/p02_balanced_brackets.c`

<a id="p03--minimum-number-of-brackets-to-add-to-make-a-string-of---valid"></a>
### P03 🟢 `(` `)` ki string ko valid banane ke liye jodne wale kam se kam brackets
<details><summary>Hint</summary>Asli stack nahi chahiye, bas bina match <code>(</code> ka counter. Bina khule <code>)</code> ko ek extra <code>(</code> chahiye.</details>

📄 `solutions/p03_min_add_to_valid.c`

<a id="p04--longest-valid-parentheses-substring"></a>
### P04 🔴 Sabse lambi valid parentheses substring
<details><summary>Hint</summary>Indices push karo, −1 ko "base" ki tarah shuru karke. <code>)</code> par pop karo. Agar stack khaali ho jaaye, is index ko naya base ki tarah push karo. Warna length <code>i − top</code> hai.</details>

📄 `solutions/p04_longest_valid_parentheses.c`

<a id="p05--repeatedly-remove-adjacent-equal-characters-abbaca--ca"></a>
### P05 🟢 Paas-paas ke barabar characters baar-baar hatao (`"abbaca"` → `"ca"`)
📄 `solutions/p05_remove_adjacent_duplicates.c`

<a id="p06--simplify-a-unix-path-abc--c"></a>
### P06 🟡 Unix path saral karo (`"/a/./b/../../c/"` → `"/c"`)
<details><summary>Hint</summary><code>/</code> par todo. Folder naam push karo, <code>..</code> par pop karo, aur <code>.</code> aur khaali hisse nazarandaaz karo.</details>

📄 `solutions/p06_simplify_path.c`

<a id="p07--decode-a-string-3a2c--accaccacc"></a>
### P07 🟡 String decode karo (`"3[a2[c]]"` → `"accaccacc"`)
<details><summary>Hint</summary><code>[</code> par, (current string, repeat count) push karo aur naye sire se shuru karo. <code>]</code> par, pop karo aur current string ko count baar popped wali mein jodo.</details>

📄 `solutions/p07_decode_string.c`

<a id="p08--compare-two-strings-typed-with-backspaces-"></a>
### P08 🟢 Backspaces (`#`) ke saath type ki do strings compare karo
📄 `solutions/p08_backspace_compare.c`

---

## B. Expressions

<a id="p09--infix--postfix-with-multi-digit-numbers-and-variables-output-as-tokens"></a>
### P09 🟡 Kai-digit numbers aur variables ke saath infix → postfix, tokens ke roop mein output
Udaharan: `"12 + a*(3 - b)"` → `"12 a 3 b - * +"`. Yaad rakho ki `^` right-associative hai.

<details><summary>Hint</summary>Tab tak pop karo jab tak top ki <b>zyada</b> precedence ho, ya <b>barabar</b> precedence aur naya operator left-associative ho.</details>

📄 `solutions/p09_infix_to_postfix.c`

<a id="p10--evaluate-postfix-with-negative-numbers-and-report-errors"></a>
### P10 🟡 Negative numbers ke saath postfix evaluate karo, aur errors batao
Batane wale errors: bahut kam operands, bache operands, zero se bhaag, aur galat token.

<details><summary>Hint</summary>Poore token ko number ki tarah padhne ke liye <code>strtoll</code> use karo, taaki "-3" number ho jabki akela "-" operator. Yaad rakho pehla pop <b>right</b> operand hai.</details>

📄 `solutions/p10_eval_postfix.c`

<a id="p11--evaluate-prefix-two-ways-right-to-left-with-a-stack-and-by-recursion"></a>
### P11 🟡 Prefix do tareekon se evaluate karo: stack ke saath right-to-left, aur recursion se
<details><summary>Hint</summary>Right se left scan karte hue, pehla pop <b>left</b> operand hai. Recursive version mein, eval() ek token padhta hai. Agar woh operator hai, eval() do operands ke liye khud ko do baar call karta hai.</details>

📄 `solutions/p11_eval_prefix.c`

<a id="p12--postfix--fully-parenthesised-infix-abc--abc"></a>
### P12 🟡 Postfix → poori tarah bracket wala infix (`"abc*+"` → `"(a+(b*c))"`)
<details><summary>Hint</summary>Strings ka stack use karo. Operator ke liye, b pop karo, phir a, aur "(" a op b ")" push karo.</details>

📄 `solutions/p12_postfix_to_infix.c`

<a id="p13--basic-calculator-----and-unary-minus--23-3----2"></a>
### P13 🔴 Basic calculator: `+ − ( )` aur unary minus (`"-(2+3)"`, `"3 - -(2)"`)
<details><summary>Hint</summary>Chalta result aur agle number ka sign rakho. "(" par, (result, sign) push karo aur reset. ")" par, result = saved + savedSign × result. "-" sign palat-ta hai.</details>

📄 `solutions/p13_basic_calculator.c`

<a id="p14--calculator-ii-----with-no-parentheses-35--2--5"></a>
### P14 🟡 Calculator II: bina parentheses ke `+ − * /` (`"3+5 / 2"` = 5)
<details><summary>Hint</summary>Terms ka stack use karo aur <b>pichhla</b> operator yaad rakho. + v push karta hai, − −v push karta hai, aur * ya / top ko wahin badalte hain. Jawab stack ka jod hai.</details>

📄 `solutions/p14_calculator_ii.c`

---

## C. Monotonic stack

<a id="p15--next-greater-element-to-the-right-and-previous-smaller-element-to-the-left"></a>
### P15 🟢 Right mein next greater element aur left mein previous smaller element
📄 `solutions/p15_next_greater.c`

<a id="p16--next-greater-element-in-a-circular-array"></a>
### P16 🟡 Circular array mein next greater element
<details><summary>Hint</summary>i ko 2n−1 se 0 tak loop karo, a[i % n] use karke. Jawab sirf tab darj karo jab i < n.</details>

📄 `solutions/p16_next_greater_circular.c`

<a id="p17--daily-temperatures-how-many-days-until-a-warmer-day"></a>
### P17 🟢 Daily temperatures: garam din tak kitne din?
<details><summary>Hint</summary><b>Indices</b> store karo. Jab garam din index j pop kare, j ka jawab i − j hai.</details>

📄 `solutions/p17_daily_temperatures.c`

<a id="p18--online-stock-span-prices-arrive-one-per-day"></a>
### P18 🟡 Online stock span (keematein roz ek aati hain)
<details><summary>Hint</summary>(price, span) jodiyon ka stack use karo. Aaj ke ≤ price wali har jodi pop karo aur uska span aaj mein jodo.</details>

📄 `solutions/p18_stock_span.c`

<a id="p19--largest-rectangle-in-a-histogram-leftright-boundary-method"></a>
### P19 🔴 Histogram mein sabse bada rectangle (left/right-boundary tareeka)
<details><summary>Hint</summary>left[i] = previous smaller aur right[i] = next smaller dhoondho. Phir area = h[i] × (right − left − 1).</details>

📄 `solutions/p19_largest_rectangle.c`

<a id="p20--maximal-rectangle-of-1s-in-a-binary-matrix"></a>
### P20 🔴 Binary matrix mein 1s ka maximal rectangle
<details><summary>Hint</summary>Har row ke baad, heights[j] = us row par khatam lagaatar 1s. Tab har row ek histogram hai, isliye use P19 se hal karo.</details>

📄 `solutions/p20_maximal_rectangle.c`

<a id="p21--sum-of-minsubarray-over-all-subarrays-mod-1e97"></a>
### P21 🔴 Saare subarrays par min(subarray) ka jod, mod 1e9+7
<details><summary>Hint</summary>a[i] left × right subarrays ka minimum hai. Ek taraf <b>strict</b> aur doosri taraf <b>non-strict</b> use karo taaki barabari ek hi baar gini jaaye.</details>

📄 `solutions/p21_sum_subarray_minimums.c`

<a id="p22--remove-k-digits-to-get-the-smallest-number-1432219-k3--1219"></a>
### P22 🟡 Sabse chhota number paane ke liye k digits hatao (`"1432219"`, k=3 → `"1219"`)
<details><summary>Hint</summary>Greedy bano: jab tak pichhla digit current se bada ho aur k > 0, use pop karo. Bache k ko aakhir se hatao, phir aage ke zeros hatao.</details>

📄 `solutions/p22_remove_k_digits.c`

---

<a id="d-special-stacks"></a>
## D. Khaas stacks

<a id="p23--stack-with-o1-get_min-and-get_max-space-saving-version"></a>
### P23 🟡 O(1) get_min aur get_max wala stack (jagah bachaane wala version)
<details><summary>Hint</summary><code>mins</code> par sirf tab push karo jab x ≤ current min. Pop karte waqt, agar value uske top ke barabar ho to <code>mins</code> bhi pop karo.</details>

📄 `solutions/p23_min_max_stack.c`

<a id="p24--two-stacks-in-one-array-without-wasting-space"></a>
### P24 🟢 Ek array mein do stacks bina jagah barbaad kiye
<details><summary>Hint</summary>Ek stack left se badhta hai aur doosra right se. Array tabhi bhara hai jab dono tops milein.</details>

📄 `solutions/p24_two_stacks_one_array.c`

<a id="p25--sort-a-stack-a-using-one-extra-stack-b-using-only-recursion"></a>
### P25 🟡 Stack sort karo (a) ek extra stack se, (b) sirf recursion se
📄 `solutions/p25_sort_stack.c`

---

<a id="e-queues--deques"></a>
## E. Queues aur deques

<a id="p26--design-a-circular-queue-enqueue-dequeue-front-rear-full-empty"></a>
### P26 🟢 Circular queue design karo (enqueue, dequeue, front, rear, full, empty)
📄 `solutions/p26_circular_queue.c`

<a id="p27--design-a-circular-deque"></a>
### P27 🟡 Circular deque design karo
<details><summary>Hint</summary>head ko peeche le jaane ke liye <code>(head − 1 + k) % k</code> use karo. + k index ko negative hone se rokta hai.</details>

📄 `solutions/p27_circular_deque.c`

<a id="p28--queue-using-two-stacks-and-count-the-moves-to-prove-o1-amortised"></a>
### P28 🟡 Do stacks se queue, aur O(1) amortised saabit karne ke liye moves gino
📄 `solutions/p28_queue_two_stacks.c`

<a id="p29--stack-using-one-queue"></a>
### P29 🟢 Ek queue se stack
<details><summary>Hint</summary>x enqueue karne ke baad, purane size elements ko peeche ghumao. x ab aage hai.</details>

📄 `solutions/p29_stack_one_queue.c`

<a id="p30--first-non-repeating-character-in-a-stream"></a>
### P30 🟡 Stream mein pehla na dohraya character
<details><summary>Hint</summary>Ek count array aur candidates ki queue rakho. Jab tak front ki count 1 se zyada ho, use hatao.</details>

📄 `solutions/p30_first_non_repeating_stream.c`

<a id="p31--generate-the-binary-numbers-1n-with-a-queue"></a>
### P31 🟢 Queue se binary numbers 1..n banao
📄 `solutions/p31_binary_numbers.c`

<a id="p32--reverse-the-first-k-elements-of-a-queue"></a>
### P32 🟢 Queue ke pehle k elements ulto
📄 `solutions/p32_reverse_first_k.c`

<a id="p33--interleave-the-first-half-of-a-queue-with-the-second-half"></a>
### P33 🟡 Queue ke pehle aadhe ko doosre aadhe ke saath baari-baari milao
📄 `solutions/p33_interleave_halves.c`

---

<a id="f-applications"></a>
## F. Upyog

<a id="p34--sliding-window-maximum-in-on"></a>
### P34 🔴 O(n) mein sliding window maximum
<details><summary>Hint</summary>Aage se peeche ghatti values wale indices ka deque rakho. Peeche se chhoti values pop karo, aur front ko window se bahar khiskte hi pop karo.</details>

📄 `solutions/p34_sliding_window_max.c`

<a id="p35--rotting-oranges-multi-source-bfs"></a>
### P35 🟡 Sadte santre (multi-source BFS)
<details><summary>Hint</summary>Time 0 par <b>har</b> sada santra queue mein daalo. Cell ka BFS level woh minute hai jab woh sadta hai.</details>

📄 `solutions/p35_rotting_oranges.c`

<a id="p36--shortest-path-in-a-binary-maze-8-directions"></a>
### P36 🟡 Binary maze mein shortest path (8 dishaayein)
📄 `solutions/p36_shortest_path_maze.c`

<a id="p37--round-robin-cpu-scheduling-completion-and-waiting-times"></a>
### P37 🟡 Round-robin CPU scheduling: completion aur waiting times
<details><summary>Hint</summary>Aage wale process ko min(q, remaining) ke liye chalao. Agar khatam nahi hua, use phir peeche enqueue karo.</details>

📄 `solutions/p37_round_robin.c`

### P38 🟡 Asteroid collision
<details><summary>Hint</summary>Bachne walon ka stack rakho. Left jaane wala stack ke upar ke right jaane walon se tab tak ladta hai jab tak woh mar na jaaye ya koi right jaane wala na bache.</details>

📄 `solutions/p38_asteroid_collision.c`

---

<a id="-done"></a>
### ✅ Ho gaya?
Inmein se 30 ya zyada hal karo, P04, P13, P19 aur P34 (chaar 🔴 classics) samet, phir **Phase 8 — Hashing** par jao.
