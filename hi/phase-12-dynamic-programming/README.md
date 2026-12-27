# Phase 12 — Dynamic Programming

> **इस phase का लक्ष्य:** वे प्रश्न हल करना सीखना जो greedy नहीं कर सकता और brute force के लिए बहुत धीमे हैं।
> **Dynamic programming (DP)** = recursion + memory: प्रश्न को **overlapping** subproblems में तोड़ें, हर एक को
> **एक बार** हल करें, और उत्तर store करें। आप एक fixed **5-step recipe** सीखेंगे, दोनों style (memoization और tabulation),
> मेमोरी कैसे कम करें, असली solution कैसे दोबारा बनाएँ (सिर्फ़ उसका मान नहीं), और बड़े DP families:
> 1-D, knapsack, sequences (LIS, LCS, edit distance), grids, intervals, bitmasks, digits, trees, state machines
> और probability।
>
> **अनुमानित समय:** 3 हफ़्ते। यही वह phase है जो "DSA जानता है" को "कठिन प्रश्न हल कर सकता है" से अलग करता है।
>
> **पूर्व-आवश्यकताएँ:** Phase 4 (recursion), Phase 11 (greedy, D&C: और वे कभी-कभी क्यों fail होते हैं)।

---

<a id="how-to-use-this-folder"></a>
## इस फ़ोल्डर का उपयोग कैसे करें

```
phase-12-dynamic-programming/
├── README.md            <- सिद्धांत (यह फ़ाइल), Mermaid diagrams के साथ
├── examples/            <- 18 उदाहरण प्रोग्राम
├── problems/
│   └── PROBLEMS.md      <- संकेतों के साथ 38 प्रश्न
├── solutions/           <- 38 solutions, हर एक brute force से जाँचा गया
└── Makefile             <- make / make test / make clean
```

हर program अपने DP को छोटे random inputs पर एक **exhaustive search** से compare करता है।
वह brute force पहले लिखना DP खोजने का सबसे अच्छा तरीका है: brute force **ही** recursion है,
और DP वह recursion साथ में memory है।

---

<a id="table-of-contents"></a>
## विषय सूची

**भाग A — विचार**
1. [Dynamic programming क्या है?](#1-what-is-dp)
2. [5-step DP recipe](#2-the-recipe)
3. [Memoization बनाम tabulation](#3-memo-vs-table)
4. [Solution दोबारा बनाना](#4-rebuilding)
5. [मेमोरी बचाना](#5-saving-memory)

**भाग B — DP families**

6. [1-D DP और counting](#6-one-d-dp)
7. [Coin change: min, combinations, sequences](#7-coin-change)
8. [0/1 knapsack](#8-knapsack)
9. [Unbounded और bounded knapsack](#9-unbounded-knapsack)
10. [Longest increasing subsequence](#10-lis)
11. [LCS और edit distance](#11-lcs-and-edit-distance)
12. [Grid DP](#12-grid-dp)
13. [Interval DP](#13-interval-dp)
14. [Bitmask DP](#14-bitmask-dp)
15. [Digit DP](#15-digit-dp)
16. [Tree DP](#16-tree-dp)
17. [State-machine DP](#17-state-machine-dp)
18. [State बदलना: egg drop](#18-changing-the-state)
19. [Probability और expected value](#19-probability)

**भाग C — सब कुछ एक साथ जोड़ना**

20. [State कैसे खोजें](#20-finding-the-state)
21. [DP बनाम greedy बनाम D&C बनाम backtracking](#21-dp-vs-others)
22. [सारांश और आम bugs](#22-summary-and-common-bugs)
23. [Phase 12 checklist](#23-phase-12-checklist)

---

# भाग A — विचार

<a id="1-what-is-dp"></a>
## 1. DP क्या है?

📄 उदाहरण: `examples/01_fibonacci_four_ways.c`

```c
long long fib(int n) { return n < 2 ? n : fib(n - 1) + fib(n - 2); }
```

`fib(32)` **7,049,155** calls करता है। क्यों? `fib(30)` `fib(31)` के अंदर निकलता है और फिर सीधे `fib(32)` से भी।
वही छोटे सवाल बार-बार पूछे जाते हैं।

```mermaid
flowchart TD
    F5["fib(5)"] --> F4["fib(4)"]
    F5 --> F3a["fib(3)"]
    F4 --> F3b["fib(3)"]
    F4 --> F2a["fib(2)"]
    F3a --> F2b["fib(2)"]
    F3a --> F1a["fib(1)"]
    F3b --> F2c["fib(2)"]
    F3b --> F1b["fib(1)"]
    style F3a fill:#ffd6d6
    style F3b fill:#ffd6d6
    style F2a fill:#fff3c4
    style F2b fill:#fff3c4
    style F2c fill:#fff3c4
```

हर उत्तर पहली बार लिख लें, और `fib(32)` **63** calls लेता है। यही dynamic programming है।

DP तब काम करता है जब प्रश्न में ये **दोनों** हों:

| Property | अर्थ |
|----------|---------|
| **Optimal substructure** | best उत्तर छोटे subproblems के best उत्तरों से बनता है |
| **Overlapping subproblems** | वही subproblems बार-बार आते हैं (वरना सादा D&C काफ़ी है) |

> 🏠 **असल ज़िंदगी का उदाहरण:** लंबा maths paper हल करता छात्र हर sub-question का उत्तर margin में लिखता है।
> जब बाद के सवाल को "question 3(b) का मान" चाहिए, वह उसे दोबारा हल करने की जगह पढ़ लेता है।

---

<a id="2-the-recipe"></a>
## 2. Recipe

📄 उदाहरण: `examples/02_climbing_stairs.c`

**हर** DP प्रश्न के लिए ये पाँच कदम इस्तेमाल करें। Coding से पहले उन्हें लिख लें।

```mermaid
flowchart LR
    S["1. STATE<br/>dp[...] का अर्थ क्या है?"] --> T["2. TRANSITION<br/>छोटे states से dp"]
    T --> B["3. BASE CASES<br/>सबसे छोटे states"]
    B --> O["4. ORDER<br/>dependencies पहले निकालें"]
    O --> A["5. ANSWER<br/>कौन सा state?"]
```

1 या 2 के steps से सीढ़ियाँ चढ़ना:

| कदम | Climbing stairs |
|------|-----------------|
| state | `dp[i]` = step i पर खड़े होने के तरीकों की संख्या |
| transition | `dp[i] = dp[i-1] + dp[i-2]` (**आख़िरी move** 1-step था या 2-step) |
| base | `dp[0] = 1` (नीचे होने का एक तरीका: कुछ न करें) |
| order | i = 1, 2, …, n |
| answer | `dp[n]` |

> 💡 Transition लगभग हमेशा यह पूछने से आता है **"आख़िरी decision क्या था?"** या **"पहले item के साथ
> मैं क्या करूँ?"**। फिर उस सवाल के हर संभव उत्तर को cover करें।

---

<a id="3-memo-vs-table"></a>
## 3. Memo बनाम table

| | Memoization (top-down) | Tabulation (bottom-up) |
|--|-------------------------|------------------------|
| कैसे | सादा recursion साथ में एक `memo[]` जाँच | loops जो `dp[]` को dependency क्रम में भरते हैं |
| लिखना | सबसे आसान: brute force में बस मेमोरी जोड़ें | आपको fill order निकालना पड़ता है |
| निकाले गए states | सिर्फ़ जो सच में चाहिए | सभी |
| recursion depth | stack overflow कर सकता है (गहरी chains) | कोई नहीं |
| memory tricks (rolling rows) | कठिन | आसान |
| speed | function-call overhead | आमतौर पर तेज़, cache-friendly |

**आम workflow:** brute-force recursion लिखें, memoization जोड़ें, test करें, फिर अगर speed या कम मेमोरी
चाहिए तो table में बदलें। यहाँ हर उदाहरण testing के लिए एक brute force रखता है।

> ⚠️ Memo arrays को ऐसे मान से initialise करें जो **कभी** असली उत्तर न हो सके, जैसे −1 (`memset(memo, -1, ...)`),
> और 0 से नहीं अगर 0 एक valid उत्तर है।

---

<a id="4-rebuilding"></a>
## 4. दोबारा बनाना

Table **मान** देता है, पर लोगों को आमतौर पर **solution** चाहिए: कौन से items, कौन सा path, कौन से edits।
दो standard तरीके हैं:
1. **Table पर उल्टा चलें:** हर state पर जाँचें किस transition ने उसका मान बनाया।
   Knapsack में, अगर `dp[i][c] != dp[i-1][c]`, item i लिया गया था।
2. **Choice store करें** (`choice[a]`, `split[i][j]`, `parent[]`) भरते समय, फिर उसे follow करें।

उदाहरण 03 (इस्तेमाल हुए coins), 04 (knapsack items), 05 (rod pieces), 06 (एक असली LIS), 07 (एक असली LCS),
08 (edit script), 11 (bracketing) और 13 (TSP tour) सब अपने solutions दोबारा बनाते हैं।

> 💡 Space-optimised table (§5) से दोबारा नहीं बना सकते, क्योंकि पुरानी rows चली गईं। पूरा table रखें, या
> choices store करें, जब आपको ख़ुद solution चाहिए।

---

<a id="5-saving-memory"></a>
## 5. मेमोरी बचाना

अगर row i सिर्फ़ row i−1 इस्तेमाल करती है, **दो rows** रखें, या **एक row** भी:

```mermaid
flowchart TD
    Q{"dp[i][c] सिर्फ़ row i-1 इस्तेमाल करता है?"} -- हाँ --> R["2 rows रखें: prev, cur"]
    R --> O{"सिर्फ़ dp[i-1][c] और dp[i-1][c - w] इस्तेमाल करता है?"}
    O -- हाँ --> One["एक row:<br/>0/1 knapsack -> c नीचे की ओर loop<br/>unbounded -> c ऊपर की ओर loop"]
    Q -- नहीं --> K["पूरा table रखें"]
```

| प्रश्न | पूरा table | Optimised |
|---------|-----------|-----------|
| Fibonacci | O(n) | O(1): दो variables |
| knapsack | O(nW) | O(W): एक row |
| LCS लंबाई | O(mn) | O(min(m, n)): दो rows |
| grid paths | O(RC) | O(C): एक row |

---

# भाग B — DP families

## 6. One-D DP

`dp[i]` कुछ पहले के मानों पर निर्भर करता है:

| प्रश्न | Transition |
|---------|-----------|
| climbing stairs | `dp[i] = dp[i-1] + dp[i-2]` |
| house robber (कोई दो पास के घर नहीं) | `dp[i] = max(dp[i-1], dp[i-2] + money[i])` |
| decode ways ("12" → AB या L) | `dp[i] = (one digit valid ? dp[i-1]) + (two digits valid ? dp[i-2])` |
| word break | `dp[i] = OR over j < i of (dp[j] && s[j..i) in dict)` |
| max subarray (Kadane) | `best_end[i] = max(a[i], best_end[i-1] + a[i])` |
| max product subarray | max और min **दोनों** track करें (ऋणात्मक उन्हें पलट देता है) |

---

## 7. Coin change

📄 उदाहरण: `examples/03_coin_change_dp.c`

Phase 11 ने coins {1, 3, 4} के लिए greedy को fail होते दिखाया। DP कोई भी coin set संभाल लेता है:

| सवाल | Transition | Loop क्रम |
|----------|-----------|-----------|
| सबसे कम coins | `best[a] = 1 + min(best[a - c])` | कोई भी |
| **combinations** की संख्या (1+2 = 2+1) | `dp[a] += dp[a - c]` | **coins बाहर**, amounts अंदर |
| **sequences** की संख्या (1+2 ≠ 2+1) | `dp[a] += dp[a - c]` | **amounts बाहर**, coins अंदर |

> ⚠️ Code की line वही है। सिर्फ़ दो loops का क्रम अलग है, और उत्तर अलग हैं: {1, 2, 5} के साथ amount 5 के लिए
> 4 combinations और 9 sequences हैं। यह एक classic interview जाल है।

---

## 8. Knapsack

📄 उदाहरण: `examples/04_knapsack_01.c`

**0/1 knapsack:** (weight, value) वाले n items, capacity W, हर item अधिकतम एक बार।

```
dp[i][c] = max( dp[i-1][c],                       // item i छोड़ें
                dp[i-1][c - w[i]] + v[i] )        // item i लें (अगर w[i] <= c)
```

```mermaid
flowchart LR
    S["dp[i][c]"] --> K["item i छोड़ें<br/>dp[i-1][c]"]
    S --> T["item i लें<br/>dp[i-1][c - w] + v"]
    K --> M["max"]
    T --> M
```

- समय O(nW)। यह **pseudo-polynomial** है: W = 10⁵ के लिए ठीक, W = 10¹⁸ के लिए बेकार।
- **एक row:** `c` को W से w[i] तक **नीचे** loop करें, ताकि `dp[c - w]` में अब भी पिछली row का मान हो।
- Knapsack pattern उम्मीद से ज़्यादा cover करता है: subset sum (value = weight, सवाल हाँ/नहीं है),
  बराबर आधों में partition, +/− चिह्नों के साथ target sum, और 2-D capacities (ones-and-zeroes)।

> 🏠 **असल ज़िंदगी का उदाहरण:** 7 kg cabin bag में सबसे काम की चीज़ें भरना; fixed budget में projects चुनना।

**Bitsets के साथ subset sum** (उदाहरण 10): पहुँचने लायक sums को bits की तरह रखें और `bits |= bits << x` करें।
यह हर CPU operation में 64 sums process करता है, जो C में बड़ा speed-up है।

---

## 9. Unbounded knapsack

📄 उदाहरण: `examples/05_unbounded_knapsack_rod.c`

| Variant | हर item | c पर one-row loop |
|---------|-----------|---------------------|
| 0/1 | अधिकतम एक बार | **नीचे की ओर** |
| unbounded | कितनी भी बार | **ऊपर की ओर** (dp[c − w] में पहले से item i हो सकता है) |
| bounded (k copies) | अधिकतम k[i] बार | 1, 2, 4, … copies में तोड़ें ("binary splitting"), फिर 0/1 |

**Rod cutting** unbounded knapsack है: लंबाई L का टुकड़ा price[L] में बिकता है, इसलिए
`best[n] = max over L of price[L] + best[n − L]`।

---

## 10. LIS

📄 उदाहरण: `examples/06_lis.c`

**Longest increasing subsequence।** इसका contiguous होना ज़रूरी नहीं।

| तरीका | विचार | समय |
|--------|------|------|
| DP | `dp[i]` = **i पर ख़त्म** होने वाला LIS = 1 + max dp[j] जहाँ j < i और a[j] < a[i]; उत्तर = सभी dp[i] का **max** | O(n²) |
| patience sorting | `tails[k]` = लंबाई k+1 के increasing subsequence का सबसे छोटा संभव आख़िरी मान; हर x को उसमें binary-search करें | O(n log n) |

```
x:      10   9   2   5   3   7   101  18
tails:  10 → 9 → 2 → 2,5 → 2,3 → 2,3,7 → 2,3,7,101 → 2,3,7,18      लंबाई 4
```

`tails` ख़ुद LIS **नहीं** है। असली वाला दोबारा बनाने के लिए parent links (indices) रखें।
संबंधित प्रश्न: Russian-doll envelopes (चालाकी से sort, फिर LIS), LIS की संख्या, pairs की सबसे लंबी chain,
और non-decreasing subsequences (`upper_bound` इस्तेमाल करें)।

---

<a id="11-lcs-and-edit-distance"></a>
## 11. LCS और edit distance

📄 उदाहरण: `examples/07_lcs.c`, `examples/08_edit_distance.c`

दो strings का अर्थ **prefixes** से indexed एक 2-D table: `dp[i][j]` `a[0..i)` और `b[0..j)` के बारे में है।

```mermaid
flowchart TD
    Q{"a[i-1] == b[j-1]?"} -- हाँ --> D["dp[i-1][j-1] इस्तेमाल करें<br/>(LCS: +1, edit: +0)"]
    Q -- नहीं --> C["तीन पड़ोसियों को जोड़ें:<br/>dp[i-1][j] (a से हटाएँ)<br/>dp[i][j-1] (b से हटाएँ)<br/>dp[i-1][j-1] (replace)"]
```

| प्रश्न | अक्षर मेल खाते | अक्षर अलग | Base |
|---------|---------|---------|------|
| **LCS** | `dp[i-1][j-1] + 1` | `max(dp[i-1][j], dp[i][j-1])` | 0 |
| **edit distance** | `dp[i-1][j-1]` | `1 + min(replace, delete, insert)` | `dp[i][0] = i`, `dp[0][j] = j` |
| shortest common supersequence | LCS से: m + n − LCS | — | — |
| distinct subsequences (गिनती) | `dp[i-1][j-1] + dp[i-1][j]` | `dp[i-1][j]` | `dp[i][0] = 1` |
| wildcard / regex matching | (text prefix, pattern prefix) पर boolean dp | — | ख़ाली pattern सिर्फ़ ख़ाली text से मेल खाता है |

> 🏠 **असल ज़िंदगी का उदाहरण:** `git diff` (दो files की lines का LCS), "क्या आपका मतलब था…?" सुझाने वाले spell-checkers
> (edit distance), और DNA comparison।

---

## 12. Grid DP

📄 उदाहरण: `examples/09_grid_paths.c`

सिर्फ़ दाएँ या नीचे चलते हुए, हर cell ऊपर वाले और बाएँ वाले cell पर निर्भर करता है:

```
ways[r][c] = ways[r-1][c] + ways[r][c-1]       (obstacle पर 0)
cost[r][c] = grid[r][c] + min(cost[r-1][c], cost[r][c-1])
```

जाँच: बिना obstacles के, ways = C(R+C−2, R−1)। दूसरे grid DPs में 1s का सबसे बड़ा square
(`1 + min(left, up, diagonal)`), dungeon game (exit से **उल्टा** भरें), और cherry pickup
(दो walkers एक साथ चलते हैं, इसलिए state (step, r1, r2) है) शामिल हैं।

---

## 13. Interval DP

📄 उदाहरण: `examples/11_matrix_chain.c`, `examples/12_palindrome_dp.c`

**State:** `dp[i][j]` = range i..j का best उत्तर। **Transition:** range के अंदर split point k, या **आख़िर** में
संभाला जाने वाला तत्व, चुनें। **Order:** interval **लंबाई** से, सबसे छोटा पहले।

```mermaid
flowchart TD
    A["dp[i][j]"] --> K["i..j-1 में हर split k आज़माएँ"]
    K --> L["dp[i][k]"]
    K --> R["dp[k+1][j]"]
    K --> C["+ उन्हें जोड़ने की cost"]
    L --> M["k पर min / max लें"]
    R --> M
    C --> M
```

| प्रश्न | "k" का अर्थ |
|---------|----------------|
| matrix-chain order | आख़िरी गुणा k पर बाँटता है |
| burst balloons | balloon k (i, j) में **आख़िर** में फूटा |
| stick काटने की न्यूनतम cost | range में पहला cut |
| longest palindromic subsequence | दोनों ends मिलाएँ, या एक छोड़ें |
| palindrome partitioning (min cuts) | आख़िरी palindrome टुकड़ा i पर शुरू होता है |
| stone game (दो players) | बायाँ या दायाँ end लें |

Cost आमतौर पर O(n³) है। Matrix chain के लिए क्रम बहुत मायने रखता है: ((A1 A2) A3) की cost 4500 है, और A1(A2 A3) की 27000।

---

## 14. Bitmask DP

📄 उदाहरण: `examples/13_bitmask_tsp.c`

जब n ≤ ~20, items का एक **set** एक integer में आ जाता है: bit i set मतलब item i set में है।

**Travelling salesman (Held-Karp):** `dp[mask][v]` = city 0 से सबसे छोटा path जो ठीक `mask` की cities
visit करता है और v पर ख़त्म होता है।

```
dp[mask | 1<<u][u] = min(dp[mask][v] + d[v][u])     हर u के लिए जो mask में नहीं
```

Cost O(2ⁿ · n²) है। 15 cities के लिए यह लगभग 7 million steps है, brute force के 87 billion orders के मुक़ाबले।
दूसरे bitmask प्रश्न: assignment problem (n workers, n jobs), "सभी nodes visit करें" (Phase 10),
और k बराबर-sum groups में बाँटना।

> 🔧 Phase 2 की bit tricks यहाँ ज़रूरी हैं: `mask >> i & 1`, `mask | 1 << i`, `mask & (mask − 1)`, `__builtin_popcount`।

---

## 15. Digit DP

📄 उदाहरण: `examples/14_digit_dp.c`

सवाल: "[0, N] में कितनी संख्याओं में property P है?" जहाँ N 10¹⁸ तक, इसलिए आप उन पर loop नहीं कर सकते।
N के अंकों पर **बाएँ से** चलें state **(position, अब तक की जानकारी, tight)** के साथ:
- `tight` = अब तक के सभी अंक N के अंकों के बराबर, इसलिए अगला अंक अधिकतम N का अंक हो सकता है
- एक बार छोटा अंक रख दिया तो आप **free** हैं: तब से 0–9
- कुछ प्रश्नों को `started` भी चाहिए, क्योंकि leading zeros असली अंक नहीं हैं

सिर्फ़ non-tight states memoise करें (tight path एक single path है)। Range [L, R] के लिए count(R) − count(L − 1) निकालें।

> 🏠 **असल ज़िंदगी का उदाहरण:** एक range में किसी नियम को satisfy करने वाले valid registration numbers या meter readings गिनना।

---

## 16. Tree DP

📄 उदाहरण: `examples/15_tree_dp.c`

हर node को उसके children से निकालें (post-order), अक्सर **हर node पर दो मान** के साथ:

```
take[v] = w[v] + Σ skip[child]                 (v चुना: children नहीं हो सकते)
skip[v] = Σ max(take[child], skip[child])      (v नहीं चुना: children free हैं)
```

> 🏠 **असल ज़िंदगी का उदाहरण:** "company party"। कुल मज़ा maximise करने के लिए employees को बुलाएँ, पर कोई भी
> अपने direct boss के साथ नहीं आता। यह org-chart tree में maximum-weight independent set है।

दूसरे tree DPs: minimum vertex cover, tree diameter (Phase 9), और **rerooting** (हर node से distances का sum,
problem 34): एक pass नीचे और एक pass ऊपर।

---

## 17. State-machine DP

📄 उदाहरण: `examples/16_stock_state_machine.c`

हर दिन आप कुछ **states** में से एक में होते हैं, और DP हर state के लिए best मान रखता है:

```mermaid
flowchart LR
    F["FREE<br/>(कोई share नहीं)"] -- "buy: -price" --> H["HOLD"]
    H -- "sell: +price - fee" --> C["COOL<br/>(अभी बेचा)"]
    C -- "अगले दिन" --> F
    F -- "आराम" --> F
    H -- "आराम" --> H
```

Stock प्रश्न (unlimited trades, एक fee, एक cooldown, अधिकतम K trades) सिर्फ़ **states और arrows** में अलग हैं।

> 🔧 **Embedded नज़रिया:** यह एक finite state machine है (जैसी आप firmware में लिखते हैं) जिसके हर state से एक "अब तक की best cost"
> जुड़ी है। Communication receivers में Viterbi decoder भी ऐसे ही काम करता है।

---

<a id="18-changing-the-state"></a>
## 18. State बदलना

📄 उदाहरण: `examples/17_egg_drop.c`

**Egg drop:** k अंडे और n floors के साथ, सबसे ऊँचा safe floor खोजने के लिए worst-case drops की न्यूनतम संख्या निकालें।

| State | Transition | Cost |
|-------|-----------|------|
| `E[k][n]` = ज़रूरी drops | `1 + min over x of max(E[k-1][x-1], E[k][n-x])` | O(k n²) |
| `f[m][k]` = m drops के साथ संभाले जा सकने वाले floors | `f[m-1][k-1] + 1 + f[m-1][k]` | O(k · answer) |

दूसरा संस्करण "3 अंडे, 10⁹ floors" (1818 drops) तुरंत उत्तर देता है। **सीख:** अगर DP बहुत धीमा है, roles
बदलकर देखें: उत्तर को index बनाएँ और कुछ और को stored मान।

---

## 19. Probability

📄 उदाहरण: `examples/18_probability_dp.c`

- **Distributions:** `ways[i][s]` = i पासों का total s आने के तरीकों की संख्या। Integers से गिनें, आख़िर में भाग दें।
- **Expected value:** E = Σ P(outcome) × (cost + E[next state])। अगर states एक DAG बनाते हैं, उसे क्रम से भरें।
  अगर वे loop करते हैं (random walk), आपको equations का system मिलता है: उसे हल करें, या converge होने तक iterate करें।
- उदाहरण 18 हर formula को random numbers वाले simulation से जाँचता है।

---

# भाग C — सब कुछ एक साथ जोड़ना

<a id="20-finding-the-state"></a>
## 20. State खोजना

```mermaid
flowchart TD
    P["प्रश्न"] --> A{"input एक ऐरे/स्ट्रिंग है,<br/>decisions बाएँ से दाएँ?"}
    A -- हाँ --> A1["dp[i] = prefix (या suffix) i का उत्तर<br/>छोटा extra जोड़ें: आख़िरी choice, इस्तेमाल हुआ count..."]
    P --> B{"दो strings/ऐरे?"}
    B -- हाँ --> B1["दोनों के prefixes पर dp[i][j]"]
    P --> C{"capacity के अंदर subset चुनना?"}
    C -- हाँ --> C1["dp[i][capacity]  (knapsack)"]
    P --> D{"sub-range का उत्तर,<br/>उसे तोड़कर?"}
    D -- हाँ --> D1["intervals पर dp[i][j]"]
    P --> E{"n <= 20, 'कौन से इस्तेमाल हुए'?"}
    E -- हाँ --> E1["dp[mask][...]"]
    P --> F{"N तक संख्याएँ गिनना?"}
    F -- हाँ --> F1["digit DP (pos, tight, ...)"]
    P --> G{"tree?"}
    G -- हाँ --> G1["dp[node][कुछ states]"]
```

**State में वह सब होना चाहिए जिस पर भविष्य निर्भर करता है, और उससे ज़्यादा कुछ नहीं।** अगर दो अलग histories एक ही
state तक ले जाती हैं पर बाद में अलग decisions चाहिए, तो आपकी जानकारी अधूरी है। उसे state में जोड़ें।
अगर state space बहुत बड़ा है, एक समझदार state खोजें (§18)।

---

<a id="21-dp-vs-others"></a>
## 21. DP बनाम दूसरे

| Technique | कब इस्तेमाल करें | उदाहरण |
|-----------|----------|---------|
| greedy | एक locally best choice साबित रूप से सुरक्षित है | activity selection, Huffman |
| divide & conquer | subproblems **independent** हैं | merge sort, closest pair |
| **DP** | subproblems **overlap** करते हैं और आपको सभी choices पर best/count चाहिए | knapsack, edit distance |
| backtracking | आपको **सभी** solutions चाहिए, या constraints जटिल हैं और DP state बहुत बड़ा होगा | N-queens, sudoku |

| Phase 11 का प्रश्न जहाँ greedy fail होता है | यहाँ DP solution |
|------------------------------|------------------|
| coin change, कोई भी coins | उदाहरण 03 |
| 0/1 knapsack | उदाहरण 04 |
| weighted activity selection | प्रश्न 38 |

---

<a id="22-summary-and-common-bugs"></a>
## 22. सारांश और आम bugs

| Family | State | समय |
|--------|-------|------|
| 1-D | dp[i] | O(n)–O(n²) |
| knapsack | dp[i][c] → dp[c] | O(nW) |
| LIS | dp[i], या tails[] | O(n²), O(n log n) |
| LCS / edit | dp[i][j] | O(mn) |
| grid | dp[r][c] | O(RC) |
| interval | dp[i][j] + एक split | O(n³) |
| bitmask | dp[mask][v] | O(2ⁿ n²) |
| digit | (pos, info, tight) | O(digits · info · 10) |
| tree | dp[v][k] | O(n) |

| Bug | सुधार |
|-----|-----|
| 0 valid उत्तर होने पर भी memo 0 से initialise | −1 या अलग "computed" flag इस्तेमाल करें |
| ग़लत base case (गिनती में 1 की जगह dp[0] = 0) | "कुछ न करने के कितने तरीके?" 1 है |
| ग़लत क्रम में भरना (बिना भरी cell इस्तेमाल करना) | जाँचें: क्या हर dependency पहले आती है? |
| 0/1 knapsack loop ऊपर जा रहा है | नीचे जाएँ (ऊपर = unbounded) |
| combinations बनाम sequences की गड़बड़ | coins बाहर = combinations |
| जब कहीं भी ख़त्म हो सकता है (LIS) तब dp[n−1] से उत्तर पढ़ना | सभी i पर max लें |
| INF + cost overflow | जोड़ने से पहले INF जाँचें; `long long` और INF ≈ 10¹⁸ / 4 इस्तेमाल करें |
| counting overflow | हर जोड़ पर `% MOD` इस्तेमाल करें |
| string index और dp index के बीच off-by-one | dp[i] लंबाई i के prefix के बारे में है, यानी अक्षर i−1 |
| state में जानकारी अधूरी | उसे जोड़ें (आख़िरी choice, इस्तेमाल हुआ count, tight, ...) |
| state बहुत बड़ा | state बदलें (egg drop), या bitsets / rolling rows इस्तेमाल करें |

---

## 23. Phase 12 checklist

- [ ] Overlapping subproblems और optimal substructure समझाएँ; recursion को memoization और फिर table में बदलें
- [ ] नए प्रश्नों पर 5-step recipe (state, transition, base, order, answer) लागू करें
- [ ] Table या stored choices से solution (items, path, edit script) दोबारा बनाएँ
- [ ] Rolling rows से मेमोरी कम करें; जानें कब loop की दिशा मायने रखती है
- [ ] 1-D DP: stairs, house robber, decode ways, word break, max product
- [ ] Coin change: min, combinations, sequences (और loop क्रम क्यों मायने रखता है)
- [ ] 0/1, unbounded और bounded knapsack; subset sum (bitsets के साथ) और partition
- [ ] O(n²) और O(n log n) में LIS, reconstruction के साथ
- [ ] LCS, edit distance, distinct subsequences, wildcard/regex matching
- [ ] Grid DP, interval DP (matrix chain, burst balloons, palindromes)
- [ ] Bitmask DP (TSP), digit DP, tree DP (rerooting समेत), state-machine DP
- [ ] State बदलकर धीमे DP को बेहतर करें (egg drop); probability और expectation DPs
- [ ] `problems/PROBLEMS.md` के 38 में से कम से कम 30 प्रश्न हल करें

**आगे:** Phase 13 — Advanced topics।
