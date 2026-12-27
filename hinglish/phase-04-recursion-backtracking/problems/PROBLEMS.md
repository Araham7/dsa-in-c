# Phase 4 — Practice Problems (38)

**Is phase ki practice kaise karein:**
1. Code karne se pehle, 3 recursion sawaalon ka jawab do: *sabse chhota input? kaise chhota karein? kaise milayein?*
2. Backtracking ke liye jawab do: *vikalp kya hai? use invalid kya banata hai? solution kab poora hai?*
3. Recursion tree ke pehle do levels kaagaz par banao.
4. Apna jawab `../solutions/` mein use ki gayi ginti ya brute force se check karo.

Difficulty: 🟢 aasaan · 🟡 madhyam · 🔴 mushkil

| Section | Problems |
|---------|----------|
| A. Basic recursion | 1 – 8 |
| B. Tree recursion aur memoization | 9 – 14 |
| C. Subsets aur subsequences | 15 – 20 |
| D. Permutations aur combinations | 21 – 27 |
| E. Classic backtracking | 28 – 38 |

```mermaid
flowchart TD
    A["nayi problem"] --> B{"kya mujhe SAARE solutions chahiye,<br/>ya ek dhoondhna hai?"}
    B -- "nahi: chhoti values se EK<br/>value nikaalni hai" --> C["saadhaaran recursion<br/>(+ memo agar subproblems dohrayein)"]
    B -- "haan" --> D{"kis tarah ka vikalp?"}
    D -- "har item lo / chhodo" --> E["subsets: pick / not-pick"]
    D -- "agla kaunsa item aaye,<br/>kram maayne rakhta hai" --> F["permutations: used[] ya swap"]
    D -- "agla kaunsa item,<br/>kram maayne nahi rakhta" --> G["combinations: start index"]
    D -- "niyamon ke tahat kuch rakhna" --> H["constraint backtracking<br/>(N-Queens, Sudoku, colouring)"]
    D -- "grid par chalna" --> I["visited[] ke saath grid DFS"]
```

---

## A. Basic recursion

<a id="p01--sequences-without-loops"></a>
### P01 🟢 Bina loops ke sequences
Sirf recursion se `1..n`, `n..1`, aur "pahaad" `1 2 … n … 2 1` banao.

<details><summary>Hint</summary>Pahaad ko recursive call se <b>pehle</b> aur <b>baad</b> dono mein kaam chahiye.</details>

📄 `solutions/p01_print_sequences.c`

### P02 🟢 Digits, recursively
Digits gino, unka jod karo, number ulto, aur check karo ki digits non-decreasing hain.

<details><summary>Hint</summary>

Ulatne ke liye, ek accumulator saath le jao: `rev(n, acc) = rev(n/10, acc*10 + n%10)`.
</details>

📄 `solutions/p02_digits_recursive.c`

<a id="p03--powerx-n-for-any-integer-n"></a>
### P03 🟡 Kisi bhi integer n ke liye power(x, n)
Negative n, `LLONG_MIN` samet, O(log |n|) calls se sambhalo.

<details><summary>Hint</summary>

`n / 2` par recurse karo, jo sign rakhta hai. Odd n ke liye, x se guna karo (n > 0) ya x se bhaag do (n < 0). Kabhi `-n` mat nikaalo.
</details>

📄 `solutions/p03_power_recursive.c`

<a id="p04--reverse-a-string--check-a-palindrome-recursively"></a>
### P04 🟢 String ulto / palindrome check karo, recursively
Palindrome check mein non-letters aur case ko nazarandaaz karo.

📄 `solutions/p04_reverse_string_recursive.c`

<a id="p05--sorted-check-first-and-last-occurrence-all-occurrences"></a>
### P05 🟡 Sorted check, pehli aur aakhri ghatna, saari ghatnaayein
<details><summary>Hint</summary>

**Aakhri** ghatna ke liye, pehle baaki array mein search karo. Agar wahan kuch na mile, tabhi current element check karo.
</details>

📄 `solutions/p05_first_last_sorted.c`

<a id="p06--number-to-any-base-216-recursively"></a>
### P06 🟢 Number kisi bhi base (2–16) mein, recursively
<details><summary>Hint</summary>Pehle <code>n / b</code> par recurse karo, phir <code>n % b</code> ka digit likho.</details>

📄 `solutions/p06_to_base_recursive.c`

### P07 🟡 Josephus problem
n log ek ghere mein khade hain, aur har k-th insaan hataya jaata hai. Kaun bachta hai?

<details><summary>Hint</summary>

J(1) = 0, aur J(n) = (J(n−1) + k) mod n. Pehle hatane ke baad, ghera k positions baad "dobara shuru" hota hai.
</details>

📄 `solutions/p07_josephus.c`

### P08 🟡 Ackermann function (nested recursion)
A(1,n) = n+2, A(2,n) = 2n+3 aur A(3,n) = 2ⁿ⁺³ − 3 verify karo.

📄 `solutions/p08_ackermann_nested.c`

---

<a id="b-tree-recursion--memoization"></a>
## B. Tree recursion aur memoization

<a id="p09--stairs-with-1-2-or-3-steps"></a>
### P09 🟢 1, 2 ya 3 kadam wali seedhiyan
<details><summary>Hint</summary>ways(n) = ways(n−1) + ways(n−2) + ways(n−3). Ise memoize karo.</details>

📄 `solutions/p09_stairs_123.c`

<a id="p10--tiling-a-2--n-board-with-dominoes"></a>
### P10 🟡 2 × n board ko dominoes se dhakna
<details><summary>Hint</summary>

Sabse baaya column ya to ek khade domino se dhakta hai ya do lete hue se: T(n) = T(n−1) + T(n−2).
</details>

📄 `solutions/p10_domino_tiling.c`

<a id="p11--friends-pairing"></a>
### P11 🟡 Dost jodiyaan
n doston mein har ek akela rehta hai ya theek ek doosre dost ke saath jodi banata hai. Kitni vyavasthaayein hain?

<details><summary>Hint</summary>f(n) = f(n−1) + (n−1)·f(n−2)</details>

📄 `solutions/p11_friends_pairing.c`

<a id="p12--grid-paths-with-obstacles-rightdown-moves-only"></a>
### P12 🟡 Rukaavaton wale grid paths (sirf right/neeche chaal)
<details><summary>Hint</summary>paths(r, c) = paths(r+1, c) + paths(r, c+1). Ruke ya bahar ke cells ke liye 0 return karo, aur (r, c) par memoize karo.</details>

📄 `solutions/p12_grid_paths_obstacles.c`

<a id="p13--binary-strings-without-two-consecutive-1s"></a>
### P13 🟢 Bina do lagaatar 1 wali binary strings
<details><summary>Hint</summary><code>'0'</code> hamesha allowed hai. <code>'1'</code> sirf tab allowed hai jab pichhla character <code>'1'</code> na ho. Ginti ek Fibonacci number hai.</details>

📄 `solutions/p13_binary_no_consecutive_ones.c`

### P14 🔴 Integer partitions
n ko positive integers ke jod ki tarah likhne ke tareeke gino, kram ko nazarandaaz karke. p(100) = 190,569,292.

<details><summary>Hint</summary>

P(n, m) ≤ m wale hisson se partitions ginta hai, aur P(n, m) = P(n−m, m) + P(n, m−1). Ise memoize karo.
</details>

📄 `solutions/p14_integer_partitions.c`

---

<a id="c-subsets--subsequences"></a>
## C. Subsets aur subsequences

<a id="p15--power-set-stored-in-memory"></a>
### P15 🟡 Memory mein store power set
Saare 2ⁿ subsets heap arrays ki tarah return karo, aur verify karo ki sab alag hain.

<details><summary>Hint</summary>Darj karte waqt current buffer copy karo. Pointer khud store karne se har saved subset ek jaisa ho jaata hai.</details>

📄 `solutions/p15_power_set.c`

<a id="p16--subsets-with-duplicates"></a>
### P16 🟡 Duplicates wale subsets
`[1,2,2] → [] [1] [1,2] [1,2,2] [2] [2,2]`

<details><summary>Hint</summary>Sort karo, phir <code>i &gt; start</code> hone par <code>a[i] == a[i-1]</code> chhodo.</details>

📄 `solutions/p16_subsets_with_duplicates.c`

<a id="p17--count-the-subsequences-with-sum-k"></a>
### P17 🟢 Jod k wale subsequences gino
Elements negative ho sakte hain.

📄 `solutions/p17_count_subsequences_sum_k.c`

<a id="p18--all-subsequences-of-a-string-distinct-ones-when-letters-repeat"></a>
### P18 🟢 String ke saare subsequences (letters dohrayein to alag wale)
📄 `solutions/p18_string_subsequences.c`

<a id="p19--subset-sum-with-pruning"></a>
### P19 🟡 Pruning ke saath subset sum
Sirf positive numbers. Pehla mila subset par ruko.

<details><summary>Hint</summary>Ghatte kram mein sort karo, aur prune karo jab bacha target abhi bhi uplabdh saare numbers ke jod se bada ho.</details>

📄 `solutions/p19_subset_sum_pruned.c`

<a id="p20--partition-into-k-subsets-with-equal-sums"></a>
### P20 🔴 Barabar jod wale k subsets mein partition
`[4,3,2,3,5,2,1], k=4 → haan`

<details><summary>Hint</summary>

Har number ko k buckets mein se ek mein daalo, sabse bade numbers pehle. Agar kisi number ko *khaali* bucket mein daalna fail hua, to doosri khaali bucket try karna bekaar hai, isliye `break`.
</details>

📄 `solutions/p20_partition_k_equal.c`

---

<a id="d-permutations--combinations"></a>
## D. Permutations aur combinations

<a id="p21--permutations-of-a-string-in-lexicographic-order"></a>
### P21 🟢 Lexicographic kram mein string ke permutations
📄 `solutions/p21_permutations_string.c`

<a id="p22--unique-permutations-when-there-are-duplicates"></a>
### P22 🟡 Duplicates hone par unique permutations
<details><summary>Hint</summary>Sort karo, phir <code>a[i]</code> chhodo agar <code>a[i] == a[i-1]</code> aur <code>a[i-1]</code> abhi use nahi ho raha.</details>

📄 `solutions/p22_permutations_duplicates.c`

<a id="p23--the-k-th-permutation-without-generating-the-others"></a>
### P23 🔴 Baaki banaaye bina k-th permutation
`n=4, k=9 → 2314`

<details><summary>Hint</summary>

Har pehla digit (n−1)! permutations ke ek block ki aguaai karta hai, isliye pehla digit bache hue digits mein digit number (k−1)/(n−1)! hai. Baaki par recurse karo.
</details>

📄 `solutions/p23_kth_permutation.c`

<a id="p24--combinations-cn-k-with-pruning"></a>
### P24 🟢 Pruning ke saath combinations C(n, k)
Maapo ki pruning kitne nodes bachaati hai.

📄 `solutions/p24_combinations_nk.c`

<a id="p25--combination-sum-reuse-allowed"></a>
### P25 🟡 Combination sum (dobara use allowed)
📄 `solutions/p25_combination_sum.c`

<a id="p26--combination-sum-ii-each-element-once-duplicates-in-the-input"></a>
### P26 🟡 Combination sum II (har element ek baar, input mein duplicates)
📄 `solutions/p26_combination_sum2.c`

<a id="p27--combination-sum-iii-k-distinct-digits-from-19-summing-to-n"></a>
### P27 🟢 Combination sum III (1–9 se k alag digits jinka jod n ho)
📄 `solutions/p27_combination_sum3.c`

---

## E. Classic backtracking

<a id="p28--n-queens-all-boards-and-counts-up-to-n--12-using-bitmasks"></a>
### P28 🔴 N-Queens: saare boards, aur bitmasks se N = 12 tak ginti
<details><summary>Hint</summary>

Hamle wale columns aur diagonals ke liye teen bitmasks rakho. Khaali khaane `~(cols|d1|d2) & full` hain. Sabse neeche wala `x & -x` se lo, aur agli row par jaate waqt diagonal masks ko 1 se khiskao.
</details>

📄 `solutions/p28_n_queens_boards.c`

<a id="p29--sudoku-solver-including-a-hardest-puzzle"></a>
### P29 🔴 Sudoku solver ("sabse mushkil" puzzle samet)
📄 `solutions/p29_sudoku_puzzles.c`

<a id="p30--rat-in-a-maze-all-paths-in-sorted-order"></a>
### P30 🟡 Rat in a maze: saare raaste, sorted kram mein
<details><summary>Hint</summary>Dishaayein alphabetical kram mein try karo (D, L, R, U), aur har cell ko explore karne ke baad unmark karo.</details>

📄 `solutions/p30_rat_maze_paths.c`

<a id="p31--word-search-in-a-grid"></a>
### P31 🟡 Grid mein word search
<details><summary>Hint</summary>Current cell ko kuch der ke liye <code>'#'</code> se overwrite karo taaki dobara use na ho, aur baad mein wapas karo.</details>

📄 `solutions/p31_word_search.c`

<a id="p32--generate-parentheses"></a>
### P32 🟢 Parentheses banao
📄 `solutions/p32_generate_parentheses.c`

### P33 🟢 Phone number letter combinations
📄 `solutions/p33_phone_letters.c`

### P34 🟡 Palindrome partitioning
`"aab" → [a,a,b] [aa,b]`

<details><summary>Hint</summary>Vikalp ye hai ki agla tukda kahan khatam ho. <code>pal[i][j]</code> pehle se nikaalo taaki har check O(1) ho.</details>

📄 `solutions/p34_palindrome_partitioning.c`

<a id="p35--m-colouring-of-a-graph"></a>
### P35 🔴 Graph ka m-colouring
<details><summary>Hint</summary>Vertex dar vertex rango, sirf woh rang use karke jo kisi range padosi ke paas na ho. Sabse zyada degree wale vertices se shuru karo.</details>

📄 `solutions/p35_graph_coloring.c`

<a id="p36--word-break-ii-all-sentences"></a>
### P36 🔴 Word break II (saare sentences)
<details><summary>Hint</summary>"Kya position i se suffix toda ja sakta hai?" ko memoize karo, taaki aap kabhi naummeed positions explore na karo.</details>

📄 `solutions/p36_word_break_all.c`

<a id="p37--restore-ip-addresses"></a>
### P37 🟡 IP addresses wapas banao
<details><summary>Hint</summary>

Har hissa 1–3 digits leta hai, value ≤ 255 hai, aur aage zero nahi. Jab bachi length bache hisson mein fit na ho to prune karo.
</details>

📄 `solutions/p37_restore_ip.c`

<a id="p38--number-of-islands-and-the-largest-island-area"></a>
### P38 🟡 Islands ki sankhya aur sabse bada island area
<details><summary>Hint</summary>Aisa flood fill use karo jo har dekhe cell ko "dubo" de. Unmark karne ki zaroorat nahi.</details>

📄 `solutions/p38_number_of_islands.c`

---

<a id="-done"></a>
### ✅ Ho gaya?
Inmein se 30+ hal karo, phir **Phase 5 — Searching aur Sorting** par jao.
