# Phase 4 — अभ्यास प्रश्न (38)

**इस फ़ेज़ का अभ्यास कैसे करें:**
1. कोड करने से पहले, 3 recursion प्रश्नों का उत्तर दें: *सबसे छोटा इनपुट? कैसे छोटा करें? कैसे मिलाएँ?*
2. Backtracking के लिए उत्तर दें: *विकल्प क्या है? उसे अमान्य क्या बनाता है? समाधान कब पूरा है?*
3. Recursion tree के पहले दो स्तर काग़ज़ पर बनाएँ।
4. अपना उत्तर `../solutions/` में इस्तेमाल की गई गिनती या brute force से जाँचें।

कठिनाई: 🟢 आसान · 🟡 मध्यम · 🔴 कठिन

| सेक्शन | प्रश्न |
|---------|----------|
| A. मूल recursion | 1 – 8 |
| B. Tree recursion और memoization | 9 – 14 |
| C. उपसमुच्चय और subsequences | 15 – 20 |
| D. क्रमचय और संयोजन | 21 – 27 |
| E. प्रसिद्ध backtracking | 28 – 38 |

```mermaid
flowchart TD
    A["नया प्रश्न"] --> B{"क्या मुझे सभी समाधान चाहिए,<br/>या एक खोजना है?"}
    B -- "नहीं: छोटे मानों से एक<br/>मान निकालना है" --> C["साधारण recursion<br/>(+ memo अगर subproblems दोहराएँ)"]
    B -- "हाँ" --> D{"किस तरह का विकल्प?"}
    D -- "हर वस्तु लें / छोड़ें" --> E["उपसमुच्चय: pick / not-pick"]
    D -- "अगली कौन-सी वस्तु आए,<br/>क्रम मायने रखता है" --> F["क्रमचय: used[] या swap"]
    D -- "अगली कौन-सी वस्तु,<br/>क्रम मायने नहीं रखता" --> G["संयोजन: start index"]
    D -- "नियमों के तहत कुछ रखना" --> H["constraint backtracking<br/>(N-Queens, Sudoku, colouring)"]
    D -- "ग्रिड पर चलना" --> I["visited[] के साथ grid DFS"]
```

---

<a id="a-basic-recursion"></a>
## A. मूल recursion

<a id="p01--sequences-without-loops"></a>
### P01 🟢 बिना लूप के अनुक्रम
सिर्फ़ recursion से `1..n`, `n..1`, और "पहाड़" `1 2 … n … 2 1` बनाएँ।

<details><summary>संकेत</summary>पहाड़ को recursive call से <b>पहले</b> और <b>बाद</b> दोनों में काम चाहिए।</details>

📄 `solutions/p01_print_sequences.c`

<a id="p02--digits-recursively"></a>
### P02 🟢 अंक, recursively
अंक गिनें, उनका योग करें, संख्या उलटें, और जाँचें कि अंक non-decreasing हैं।

<details><summary>संकेत</summary>

उलटने के लिए, एक accumulator साथ ले जाएँ: `rev(n, acc) = rev(n/10, acc*10 + n%10)`।
</details>

📄 `solutions/p02_digits_recursive.c`

<a id="p03--powerx-n-for-any-integer-n"></a>
### P03 🟡 किसी भी पूर्णांक n के लिए power(x, n)
ऋणात्मक n, `LLONG_MIN` समेत, O(log |n|) calls से सँभालें।

<details><summary>संकेत</summary>

`n / 2` पर recurse करें, जो चिह्न रखता है। विषम n के लिए, x से गुणा करें (n > 0) या x से भाग दें (n < 0)। कभी `-n` न निकालें।
</details>

📄 `solutions/p03_power_recursive.c`

<a id="p04--reverse-a-string--check-a-palindrome-recursively"></a>
### P04 🟢 स्ट्रिंग उलटें / पैलिंड्रोम जाँचें, recursively
पैलिंड्रोम जाँच में non-letters और case को अनदेखा करें।

📄 `solutions/p04_reverse_string_recursive.c`

<a id="p05--sorted-check-first-and-last-occurrence-all-occurrences"></a>
### P05 🟡 Sorted जाँच, पहली और आख़िरी घटना, सभी घटनाएँ
<details><summary>संकेत</summary>

**आख़िरी** घटना के लिए, पहले बाकी ऐरे में खोजें। अगर वहाँ कुछ न मिले, तभी वर्तमान तत्व जाँचें।
</details>

📄 `solutions/p05_first_last_sorted.c`

<a id="p06--number-to-any-base-216-recursively"></a>
### P06 🟢 संख्या किसी भी आधार (2–16) में, recursively
<details><summary>संकेत</summary>पहले <code>n / b</code> पर recurse करें, फिर <code>n % b</code> का अंक लिखें।</details>

📄 `solutions/p06_to_base_recursive.c`

<a id="p07--josephus-problem"></a>
### P07 🟡 Josephus समस्या
n लोग एक घेरे में खड़े हैं, और हर k-वाँ व्यक्ति हटाया जाता है। कौन बचता है?

<details><summary>संकेत</summary>

J(1) = 0, और J(n) = (J(n−1) + k) mod n। पहले हटाने के बाद, घेरा k स्थान बाद "फिर से शुरू" होता है।
</details>

📄 `solutions/p07_josephus.c`

<a id="p08--ackermann-function-nested-recursion"></a>
### P08 🟡 Ackermann फ़ंक्शन (nested recursion)
A(1,n) = n+2, A(2,n) = 2n+3 और A(3,n) = 2ⁿ⁺³ − 3 जाँचें।

📄 `solutions/p08_ackermann_nested.c`

---

<a id="b-tree-recursion--memoization"></a>
## B. Tree recursion और memoization

<a id="p09--stairs-with-1-2-or-3-steps"></a>
### P09 🟢 1, 2 या 3 कदम वाली सीढ़ियाँ
<details><summary>संकेत</summary>ways(n) = ways(n−1) + ways(n−2) + ways(n−3)। इसे memoize करें।</details>

📄 `solutions/p09_stairs_123.c`

<a id="p10--tiling-a-2--n-board-with-dominoes"></a>
### P10 🟡 2 × n बोर्ड को डोमिनो से ढकना
<details><summary>संकेत</summary>

सबसे बायाँ स्तंभ या तो एक खड़े डोमिनो से ढकता है या दो लेटे हुए से: T(n) = T(n−1) + T(n−2)।
</details>

📄 `solutions/p10_domino_tiling.c`

<a id="p11--friends-pairing"></a>
### P11 🟡 दोस्त जोड़ियाँ
n दोस्तों में हर एक अकेला रहता है या ठीक एक दूसरे दोस्त के साथ जोड़ी बनाता है। कितनी व्यवस्थाएँ हैं?

<details><summary>संकेत</summary>f(n) = f(n−1) + (n−1)·f(n−2)</details>

📄 `solutions/p11_friends_pairing.c`

<a id="p12--grid-paths-with-obstacles-rightdown-moves-only"></a>
### P12 🟡 रुकावटों वाले grid paths (सिर्फ़ दाएँ/नीचे चाल)
<details><summary>संकेत</summary>paths(r, c) = paths(r+1, c) + paths(r, c+1)। रुके या बाहर के cells के लिए 0 लौटाएँ, और (r, c) पर memoize करें।</details>

📄 `solutions/p12_grid_paths_obstacles.c`

<a id="p13--binary-strings-without-two-consecutive-1s"></a>
### P13 🟢 बिना दो लगातार 1 वाली बाइनरी स्ट्रिंग
<details><summary>संकेत</summary><code>'0'</code> हमेशा अनुमत है। <code>'1'</code> सिर्फ़ तब अनुमत है जब पिछला अक्षर <code>'1'</code> न हो। गिनती एक Fibonacci संख्या है।</details>

📄 `solutions/p13_binary_no_consecutive_ones.c`

<a id="p14--integer-partitions"></a>
### P14 🔴 पूर्णांक विभाजन
n को धनात्मक पूर्णांकों के योग की तरह लिखने के तरीके गिनें, क्रम को अनदेखा करके। p(100) = 190,569,292।

<details><summary>संकेत</summary>

P(n, m) ≤ m वाले हिस्सों से विभाजन गिनता है, और P(n, m) = P(n−m, m) + P(n, m−1)। इसे memoize करें।
</details>

📄 `solutions/p14_integer_partitions.c`

---

<a id="c-subsets--subsequences"></a>
## C. उपसमुच्चय और subsequences

<a id="p15--power-set-stored-in-memory"></a>
### P15 🟡 मेमोरी में सहेजा power set
सभी 2ⁿ उपसमुच्चय heap ऐरे की तरह लौटाएँ, और जाँचें कि सब अलग हैं।

<details><summary>संकेत</summary>दर्ज करते समय वर्तमान buffer कॉपी करें। पॉइंटर ख़ुद सहेजने से हर सहेजा उपसमुच्चय एक जैसा हो जाता है।</details>

📄 `solutions/p15_power_set.c`

<a id="p16--subsets-with-duplicates"></a>
### P16 🟡 डुप्लिकेट वाले उपसमुच्चय
`[1,2,2] → [] [1] [1,2] [1,2,2] [2] [2,2]`

<details><summary>संकेत</summary>Sort करें, फिर <code>i &gt; start</code> होने पर <code>a[i] == a[i-1]</code> छोड़ें।</details>

📄 `solutions/p16_subsets_with_duplicates.c`

<a id="p17--count-the-subsequences-with-sum-k"></a>
### P17 🟢 योग k वाले subsequences गिनें
तत्व ऋणात्मक हो सकते हैं।

📄 `solutions/p17_count_subsequences_sum_k.c`

<a id="p18--all-subsequences-of-a-string-distinct-ones-when-letters-repeat"></a>
### P18 🟢 स्ट्रिंग के सभी subsequences (अक्षर दोहराएँ तो अलग वाले)
📄 `solutions/p18_string_subsequences.c`

<a id="p19--subset-sum-with-pruning"></a>
### P19 🟡 Pruning के साथ subset sum
सिर्फ़ धनात्मक संख्याएँ। पहले मिले उपसमुच्चय पर रुकें।

<details><summary>संकेत</summary>घटते क्रम में sort करें, और prune करें जब बचा target अभी भी उपलब्ध सभी संख्याओं के योग से बड़ा हो।</details>

📄 `solutions/p19_subset_sum_pruned.c`

<a id="p20--partition-into-k-subsets-with-equal-sums"></a>
### P20 🔴 बराबर योग वाले k उपसमुच्चयों में partition
`[4,3,2,3,5,2,1], k=4 → हाँ`

<details><summary>संकेत</summary>

हर संख्या को k buckets में से एक में डालें, सबसे बड़ी संख्याएँ पहले। अगर किसी संख्या को *ख़ाली* bucket में डालना विफल हुआ, तो दूसरी ख़ाली bucket आज़माना बेकार है, इसलिए `break`।
</details>

📄 `solutions/p20_partition_k_equal.c`

---

<a id="d-permutations--combinations"></a>
## D. क्रमचय और संयोजन

<a id="p21--permutations-of-a-string-in-lexicographic-order"></a>
### P21 🟢 Lexicographic क्रम में स्ट्रिंग के क्रमचय
📄 `solutions/p21_permutations_string.c`

<a id="p22--unique-permutations-when-there-are-duplicates"></a>
### P22 🟡 डुप्लिकेट होने पर अद्वितीय क्रमचय
<details><summary>संकेत</summary>Sort करें, फिर <code>a[i]</code> छोड़ें अगर <code>a[i] == a[i-1]</code> और <code>a[i-1]</code> अभी इस्तेमाल नहीं हो रहा।</details>

📄 `solutions/p22_permutations_duplicates.c`

<a id="p23--the-k-th-permutation-without-generating-the-others"></a>
### P23 🔴 बाकी बनाए बिना k-वाँ क्रमचय
`n=4, k=9 → 2314`

<details><summary>संकेत</summary>

हर पहला अंक (n−1)! क्रमचयों के एक ब्लॉक की अगुवाई करता है, इसलिए पहला अंक बचे हुए अंकों में अंक संख्या (k−1)/(n−1)! है। बाकी पर recurse करें।
</details>

📄 `solutions/p23_kth_permutation.c`

<a id="p24--combinations-cn-k-with-pruning"></a>
### P24 🟢 Pruning के साथ संयोजन C(n, k)
मापें कि pruning कितने nodes बचाती है।

📄 `solutions/p24_combinations_nk.c`

<a id="p25--combination-sum-reuse-allowed"></a>
### P25 🟡 Combination sum (पुनः उपयोग अनुमत)
📄 `solutions/p25_combination_sum.c`

<a id="p26--combination-sum-ii-each-element-once-duplicates-in-the-input"></a>
### P26 🟡 Combination sum II (हर तत्व एक बार, इनपुट में डुप्लिकेट)
📄 `solutions/p26_combination_sum2.c`

<a id="p27--combination-sum-iii-k-distinct-digits-from-19-summing-to-n"></a>
### P27 🟢 Combination sum III (1–9 से k अलग अंक जिनका योग n हो)
📄 `solutions/p27_combination_sum3.c`

---

<a id="e-classic-backtracking"></a>
## E. प्रसिद्ध backtracking

<a id="p28--n-queens-all-boards-and-counts-up-to-n--12-using-bitmasks"></a>
### P28 🔴 N-Queens: सभी बोर्ड, और bitmasks से N = 12 तक गिनती
<details><summary>संकेत</summary>

आक्रमित स्तंभों और विकर्णों के लिए तीन bitmasks रखें। ख़ाली ख़ाने `~(cols|d1|d2) & full` हैं। सबसे निचला `x & -x` से लें, और अगली पंक्ति पर जाते समय विकर्ण masks को 1 से खिसकाएँ।
</details>

📄 `solutions/p28_n_queens_boards.c`

<a id="p29--sudoku-solver-including-a-hardest-puzzle"></a>
### P29 🔴 Sudoku solver ("सबसे कठिन" पहेली समेत)
📄 `solutions/p29_sudoku_puzzles.c`

<a id="p30--rat-in-a-maze-all-paths-in-sorted-order"></a>
### P30 🟡 Rat in a maze: सभी रास्ते, sorted क्रम में
<details><summary>संकेत</summary>दिशाएँ वर्णानुक्रम में आज़माएँ (D, L, R, U), और हर cell को explore करने के बाद unmark करें।</details>

📄 `solutions/p30_rat_maze_paths.c`

<a id="p31--word-search-in-a-grid"></a>
### P31 🟡 ग्रिड में word search
<details><summary>संकेत</summary>वर्तमान cell को कुछ देर के लिए <code>'#'</code> से overwrite करें ताकि दोबारा इस्तेमाल न हो, और बाद में वापस करें।</details>

📄 `solutions/p31_word_search.c`

<a id="p32--generate-parentheses"></a>
### P32 🟢 कोष्ठक बनाएँ
📄 `solutions/p32_generate_parentheses.c`

<a id="p33--phone-number-letter-combinations"></a>
### P33 🟢 फ़ोन नंबर अक्षर संयोजन
📄 `solutions/p33_phone_letters.c`

<a id="p34--palindrome-partitioning"></a>
### P34 🟡 पैलिंड्रोम partitioning
`"aab" → [a,a,b] [aa,b]`

<details><summary>संकेत</summary>विकल्प यह है कि अगला टुकड़ा कहाँ ख़त्म हो। <code>pal[i][j]</code> पहले से निकालें ताकि हर जाँच O(1) हो।</details>

📄 `solutions/p34_palindrome_partitioning.c`

<a id="p35--m-colouring-of-a-graph"></a>
### P35 🔴 Graph का m-colouring
<details><summary>संकेत</summary>Vertex दर vertex रंगें, सिर्फ़ वे रंग इस्तेमाल करके जो किसी रंगे पड़ोसी के पास न हो। सबसे ज़्यादा degree वाले vertices से शुरू करें।</details>

📄 `solutions/p35_graph_coloring.c`

<a id="p36--word-break-ii-all-sentences"></a>
### P36 🔴 Word break II (सभी वाक्य)
<details><summary>संकेत</summary>"क्या स्थान i से suffix तोड़ा जा सकता है?" को memoize करें, ताकि आप कभी निराशाजनक स्थान explore न करें।</details>

📄 `solutions/p36_word_break_all.c`

<a id="p37--restore-ip-addresses"></a>
### P37 🟡 IP addresses वापस बनाएँ
<details><summary>संकेत</summary>

हर हिस्सा 1–3 अंक लेता है, मान ≤ 255 है, और आगे शून्य नहीं। जब बची लंबाई बचे हिस्सों में न समाए तो prune करें।
</details>

📄 `solutions/p37_restore_ip.c`

<a id="p38--number-of-islands-and-the-largest-island-area"></a>
### P38 🟡 द्वीपों की संख्या और सबसे बड़ा द्वीप क्षेत्रफल
<details><summary>संकेत</summary>ऐसा flood fill इस्तेमाल करें जो हर देखे cell को "डुबो" दे। Unmark करने की ज़रूरत नहीं।</details>

📄 `solutions/p38_number_of_islands.c`

---

<a id="-done"></a>
### ✅ पूरा हुआ?
इनमें से 30+ हल करें, फिर **Phase 5 — Searching और Sorting** पर जाएँ।
