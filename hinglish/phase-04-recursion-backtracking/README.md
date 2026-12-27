# Phase 4 — Recursion aur Backtracking

> **Is phase ka lakshya:** recursion mein bharose se sochna, aur **backtracking** se
> saari sambhaavnaon (subsets, permutations, combinations, puzzles) mein search karna, aur dead ends ko jaldi kaatna.
> Recursion trees (Phase 9), graphs/DFS (Phase 10), divide and conquer
> (Phases 5 aur 11) aur dynamic programming (Phase 12) ki neev hai.
>
> **Andaazit samay:** 1.5–2 hafte
>
> **Pehle se zaroori:** Phase 0 (stack frames, pointers), Phase 1 (recurrences, recursion trees), Phase 2 (bitmasks).

---

<a id="how-to-use-this-folder"></a>
## Is folder ko kaise use karein

```
phase-04-recursion-backtracking/
├── README.md            <- theory (ye file), Mermaid diagrams ke saath
├── examples/            <- 18 example programs (har ek assert se khud check karta hai)
├── problems/
│   └── PROBLEMS.md      <- hints ke saath 38 problems
├── solutions/           <- 38 solutions, brute force ya jaani-maani ginti se verify kiye
└── Makefile             <- make / make test / make clean
```

---

<a id="table-of-contents"></a>
## Vishay suchi

**Part A — Recursion**
1. [Recursion kya hai?](#1-what-is-recursion)
2. [Call stack: asal mein kya hota hai](#2-the-call-stack)
3. [Recursive tareeke se kaise sochein (leap of faith)](#3-how-to-think-recursively)
4. [Call se pehle vs baad ka kaam](#4-work-before-vs-after-the-call)
5. [Arrays aur strings par recursion](#5-recursion-on-arrays-and-strings)
6. [Ganitiya recursion](#6-mathematical-recursion)
7. [Recursion ke prakaar](#7-types-of-recursion)
8. [Tree recursion aur memoization](#8-tree-recursion-and-memoization)
9. [Tower of Hanoi](#9-tower-of-hanoi)
10. [Recursion vs iteration](#10-recursion-vs-iteration)

**Part B — Backtracking**

11. [Pick / not-pick pattern: subsets](#11-pick--not-pick-subsets)
12. [Backtracking kya hai?](#12-what-is-backtracking)
13. [Backtracking template](#13-the-backtracking-template)
14. [Permutations](#14-permutations)
15. [Combinations aur combination sum](#15-combinations)
16. [Duplicates sambhalna](#16-handling-duplicates)
17. [Constraint problems: N-Queens aur Sudoku](#17-n-queens-and-sudoku)
18. [Grid backtracking: mazes aur word search](#18-grid-backtracking)
19. [String backtracking: parentheses, partitions](#19-string-backtracking)
20. [Pruning: backtracking ko tez banana](#20-pruning)
21. [Recursive algorithms ki complexity](#21-complexity)
22. [Aam galtiyan](#22-common-mistakes)
23. [Phase 4 checklist](#23-phase-4-checklist)

---

# Part A — Recursion

<a id="1-what-is-recursion"></a>
## 1. Recursion kya hai?

📄 Udaharan: `examples/01_factorial_trace.c`

> **Recursion** = ek function jo problem ko usi problem ke **chhote** version par **khud ko** call karke hal karta hai.

> 🏠 **Asli zindagi ka udaharan:** aap railway ticket counter ki lambi line mein khade ho aur apni
> position jaanna chahte ho. Aapko aage nahi dikhta. To aap aage wale se poochhte ho: "aapki position kya hai?" Unhe bhi nahi pata,
> to woh apne aage wale se poochhte hain, aur aise hi. Bilkul aage wala kehta hai "1" (**base case**).
> Phir har insaan mile jawab mein 1 jodta hai aur peeche bhej deta hai. Aakhir mein aapko apni position pata chalti hai.
> Kisi ko poori line dekhne ki zaroorat nahi padi. Har insaan ne thodi chhoti problem hal ki.

Har recursive function ke do hisse hote hain:

| Hissa | Matlab | Factorial |
|------|---------|-----------|
| **Base case** | sabse chhota input, seedha jawab, aage koi call nahi | `fact(1) = 1` |
| **Recursive case** | chhote input par le jao aur uska jawab use karo | `fact(n) = n × fact(n−1)` |

```mermaid
flowchart TD
    A["f(input)"] --> B{"kya input itna chhota hai<br/>ki seedha jawab de sakein?"}
    B -- "Haan (base case)" --> C["jawab return karo"]
    B -- "Nahi" --> D["input ko CHHOTA karo"]
    D --> E["f(chhota input) call karo<br/>bharosa rakho ki sahi jawab dega"]
    E --> F["us jawab ko<br/>apne hisse se milao"]
    F --> G["result return karo"]
```

**Base case ke bina** (ya aise input ke saath jo kabhi chhota na ho), function tab tak khud ko call karta rehta hai jab tak
stack khatam na ho jaaye: ek **stack overflow** (segmentation fault).

---

<a id="2-the-call-stack"></a>
## 2. Call stack

📄 Udaharan: `examples/01_factorial_trace.c` (calls ko indentation ke saath print karta hai)

Har call ko apna **stack frame** milta hai jismein parameters aur local variables ki apni copy hoti hai (Phase 0, section 2).
Calls base case tak **neeche** jaati hain, aur phir jawab **upar** wapas aate hain:

```mermaid
sequenceDiagram
    participant M as main
    participant F4 as fact(4)
    participant F3 as fact(3)
    participant F2 as fact(2)
    participant F1 as fact(1)
    M->>F4: call
    F4->>F3: fact(3) chahiye
    F3->>F2: fact(2) chahiye
    F2->>F1: fact(1) chahiye
    F1-->>F2: base case: 1
    F2-->>F3: 2 × 1 = 2
    F3-->>F4: 3 × 2 = 6
    F4-->>M: 4 × 6 = 24
```

Example ka output:

```
call fact(4)
    call fact(3)
        call fact(2)
            call fact(1)
            base case -> return 1
        return 2 * 1 = 2
    return 3 * 2 = 6
return 4 * 6 = 24
```

Jab `fact(1)` chalta hai, stack par **chaar frames** hote hain. Maximum gehraai hi recursion ki **space complexity** hai:
yahan O(n).

---

<a id="3-how-to-think-recursively"></a>
## 3. Recursive tareeke se kaise sochein

Shuruaati logon ki sabse aam galti har call ko dimaag mein trace karne ki koshish hai. Mat karo. Use karo
**leap of faith (bharose ki chhalaang)**:

> **Maan lo function chhote inputs ke liye pehle se sahi kaam karta hai.** Bas poochho: "Agar koi mujhe
> chhoti problem ka jawab de de, to main apna jawab kaise banaun?"

> 🏠 **Asli zindagi ka udaharan:** 100 dukaanon ki kul bikri maangi gayi manager saari 100 par nahi jaati. Woh
> dukaan 1 khud ginti hai aur ek assistant se "baaki 99 ka total" maangti hai. Woh assistant par bharosa karti hai
> (jo apne assistant ke saath yahi karta hai). Use bas do numbers jodne hain.

**3-sawaal wali recipe:**

```mermaid
flowchart TD
    Q1["1. SABSE CHHOTA input kya hai<br/>jiska seedha jawab de sakoon?"] --> Q2["2. Input ko CHHOTA kaise karoon?<br/>(n−1, n/2, array+1, lo+1..hi−1)"]
    Q2 --> Q3["3. Chhote jawab ko current element ke saath<br/>kaise MILAAOON?"]
    Q3 --> W["likho: agar base to jawab return<br/>warna return combine(hissa, f(chhota))"]
```

**Example: array ka jod**
1. Sabse chhota: khaali array ka jod 0 hai.
2. Chhota: pehle element ke bina array, `n − 1` elements ke saath `a + 1`.
3. Milao: `a[0] + sum(baaki)`.

```c
long long sum(const int *a, int n) {
    if (n == 0) return 0;
    return a[0] + sum(a + 1, n - 1);
}
```

---

<a id="4-work-before-vs-after-the-call"></a>
## 4. Call se pehle vs baad ka kaam

📄 Udaharan: `examples/02_head_vs_tail.c`

Recursive call ke hisaab se kaam kahan rakhte ho, isse output ka **kram** badalta hai:

```c
void print_down(int n) { if (n == 0) return; printf("%d ", n); print_down(n - 1); }  // 5 4 3 2 1
void print_up(int n)   { if (n == 0) return; print_up(n - 1); printf("%d ", n); }    // 1 2 3 4 5
```

```mermaid
flowchart LR
    subgraph BEFORE["call se PEHLE kaam"]
        direction TB
        a1["print 3"] --> a2["call(2)"] --> a3["print 2"] --> a4["call(1)"] --> a5["print 1"]
    end
    subgraph AFTER["call ke BAAD kaam"]
        direction TB
        b1["call(2)"] --> b2["call(1)"] --> b3["print 1<br/>(lautte hue)"] --> b4["print 2"] --> b5["print 3"]
    end
```

> 🏠 **Asli zindagi ka udaharan:** seedhiyan utarte hue har seedhi ka number bolne se
> "5, 4, 3, 2, 1" milta hai. Agar utarte waqt chup raho aur **wapas chadhte** waqt har number bolo, to milta hai
> "1, 2, 3, 4, 5". "Wapas aate hue" kiya kaam hi wahi tareeka hai jisse recursion cheezon ko **ulat-ta** hai: string
> ulta print karna, ya linked list ko aakhir se (Phase 6).

---

<a id="5-recursion-on-arrays-and-strings"></a>
## 5. Arrays aur strings par recursion

📄 Udaharan: `examples/03_arrays_strings_recursive.c`

Array ko chhota karne ke do tareeke:

| Nazariya | Kaise chhota | Udaharan |
|------|-----------|----------|
| **pehla + baaki** | `a + 1, n − 1` | sum, max, count, is_sorted, linear search |
| **range lo..hi** | `lo + 1, hi − 1` ya aadha karna | reverse, palindrome, binary search |

```c
int is_palindrome(const char *s, int lo, int hi) {
    if (lo >= hi) return 1;                   // 0 ya 1 characters
    if (s[lo] != s[hi]) return 0;             // mismatch: jaldi ruko
    return is_palindrome(s, lo + 1, hi - 1);  // andar check karo
}
```

---

<a id="6-mathematical-recursion"></a>
## 6. Ganitiya recursion

📄 Udaharan: `examples/04_math_recursive.c`, `examples/05_binary_search_recursive.c`

| Function | Recurrence | Time |
|----------|------------|------|
| factorial | n · f(n−1) | O(n) |
| power (tez) | half = p(x, n/2); half² (n odd ho to · x) | O(log n) |
| gcd | gcd(b, a mod b) | O(log n) |
| digits ka jod | n % 10 + f(n / 10) | O(digits) |
| binary roop | f(n / 2), phir n % 2 print karo | O(log n) |
| binary search | ek aadhe mein search | O(log n) |

> ⚠️ Fast power mein, `power(x, n/2)` **ek baar** nikaalo aur store karo. Ise do baar call karne se
> T(n) = 2T(n/2) + 1 = O(n) milta hai (Phase 1, problem 36).

---

<a id="7-types-of-recursion"></a>
## 7. Recursion ke prakaar

📄 Udaharan: `examples/08_mutual_recursion.c`

| Prakaar | Aakaar | Udaharan |
|------|-------|---------|
| **Linear** | ek recursive call | factorial, sum |
| **Tail** | recursive call **aakhri** kaam hai | gcd, print_down |
| **Head** | recursive call pehle aata hai, kaam baad mein | print_up |
| **Tree / multiple** | do ya zyada calls | Fibonacci, Hanoi, subsets |
| **Indirect / mutual** | A, B ko call karta hai, B, A ko | is_even/is_odd, expression parser |
| **Nested** | argument khud ek recursive call hai | Ackermann: A(m−1, A(m, n−1)) |

**Mutual recursion** parsing mein swaabhaavik roop se aata hai. Example ke calculator mein, `expr` `term` ko call karta hai,
`term` `factor` ko, aur `factor` bracket wale sub-expression ke liye phir se `expr` ko:

```mermaid
flowchart LR
    E["expr<br/>+ aur − sambhalta hai"] --> T["term<br/>* aur / sambhalta hai"]
    T --> F["factor<br/>ek number ya ( expr )"]
    F -- "'(' dikhta hai" --> E
```

C mein, pehle function se pehle prototype (`int is_odd(int n);`) declare karo, taaki compiler jaane ki doosra maujood hai.

---

<a id="8-tree-recursion-and-memoization"></a>
## 8. Tree recursion aur memoization

📄 Udaharan: `examples/06_climbing_stairs_memo.c`

**Seedhiyan chadhna:** aap ek baar mein 1 ya 2 seedhi le sakte ho. n seedhiyan chadhne ke kitne tareeke hain?
Aakhri kadam ya to 1 tha ya 2, isliye ways(n) = ways(n−1) + ways(n−2).

```mermaid
flowchart TD
    A["ways(5)"] --> B["ways(4)"]
    A --> C["ways(3)"]
    B --> D["ways(3)"]
    B --> E["ways(2)"]
    C --> F["ways(2)"]
    C --> G["ways(1)"]
    D --> H["ways(2)"]
    D --> I["ways(1)"]
    style C fill:#ffd6d6
    style D fill:#ffd6d6
    style E fill:#fff3c4
    style F fill:#fff3c4
    style H fill:#fff3c4
```

Wahi subproblems (highlighted) baar-baar hal hote hain, isliye calls ki sankhya exponentially badhti hai (≈ 1.618ⁿ).

**Memoization:** har jawab pehli baar nikaalne par store karo, aur uske baad stored jawab return karo.

```c
long long memo[100];               // shuru mein -1 se bhara
long long ways(int n) {
    if (n <= 1) return 1;
    if (memo[n] != -1) return memo[n];            // pehle se hal
    return memo[n] = ways(n - 1) + ways(n - 2);   // ek baar hal karo, store karo
}
```

> 🏠 **Asli zindagi ka udaharan:** maths homework karta student har jawab ek notebook mein likhta hai. Jab baad ka
> sawaal pehle ka result maange, to woh dobara hal karne ki jagah dekh leta hai. Wahi notebook memo table hai.

Example ka maapa hua: n = 35 ke liye, saadhaaran recursion **29,860,703** calls karta hai aur memoized version **69**.
Ye idea Phase 12 mein **Dynamic Programming** ban jaata hai.

---

## 9. Tower of Hanoi

📄 Udaharan: `examples/07_tower_of_hanoi.c`

n disks ko rod A se rod C par le jao. Ek baar mein sirf ek disk hila sakte ho, aur bada disk kabhi chhote par nahi rakh sakte.

```mermaid
flowchart TD
    S["hanoi(n, A se C, B use karke)"] --> B{"n == 0 ?"}
    B -- Haan --> R["kuch karna nahi"]
    B -- Nahi --> S1["1. hanoi(n−1, A se B, C use karke)<br/>chhote tower ko raaste se hatao"]
    S1 --> S2["2. disk n ko A se C par le jao<br/>sabse bada disk apni aakhri jagah pahunchta hai"]
    S2 --> S3["3. hanoi(n−1, B se C, A use karke)<br/>chhote tower ko uske upar rakho"]
```

Aapko kabhi alag-alag chaalein plan nahi karni padti. Bharosa rakho ki `hanoi(n−1, …)` chhote tower ko hila sakta hai, aur
poora hal apne aap nikal aata hai. Chaalein: T(n) = 2T(n−1) + 1 = **2ⁿ − 1**.

Example rods ko arrays ki tarah simulate karta hai aur 1 se 16 tak har n ke liye **har chaal ke baad assert** karta hai ki koi niyam nahi toota.

---

## 10. Recursion vs iteration

📄 Udaharan: `examples/09_recursion_to_iteration.c`

| | Recursion | Iteration |
|---|---|---|
| Trees, graphs, backtracking ke liye code ki spashtata | ✅ swaabhaavik | ❌ explicit stack chahiye |
| Extra memory | O(depth) stack | aam taur par O(1) |
| Khatra | depth ≈ 10⁵ ya zyada ho to stack overflow | koi nahi |
| Speed | thoda function-call overhead | thoda tez |

- **Tail recursion** seedha loop mein badalta hai (gcd → `while (b) {...}`). Compilers aksar `-O2` par ye apne aap karte hain.
- **Koi bhi** recursion "abhi baaki kaam" ko apne **khud ke stack** (ek array) par push karke badla ja sakta hai.
  Example ise divide-and-conquer sum ke liye karta hai. Phase 10 ise DFS ke liye karta hai.

**Thumb rule:** recursion tab use karo jab problem swaabhaavik roop se recursive ho (trees, backtracking, divide and conquer)
aur depth kam ho (kuch hazaar tak). Bade n par saral linear processes ke liye loops use karo.

---

# Part B — Backtracking

## 11. Pick / not-pick (subsets)

📄 Udaharan: `examples/10_subsets_pick_not_pick.c`

n items ke **saare subsets** banane ke liye, har item par ek haan/nahi faisla lo:

```mermaid
flowchart TD
    R["shuru: {}<br/>item 1 tay karo"] -- 1 lo --> A["{1}<br/>item 2 tay karo"]
    R -- 1 chhodo --> B["{}<br/>item 2 tay karo"]
    A -- 2 lo --> C["{1,2}"]
    A -- 2 chhodo --> D["{1}"]
    B -- 2 lo --> E["{2}"]
    B -- 2 chhodo --> F["{}"]
    C -- 3 lo --> G["{1,2,3}"]
    C -- 3 chhodo --> H["{1,2}"]
    D -- 3 lo --> I["{1,3}"]
    D -- 3 chhodo --> J["{1}"]
    E -- 3 lo --> K["{2,3}"]
    E -- 3 chhodo --> L["{2}"]
    F -- 3 lo --> M["{3}"]
    F -- 3 chhodo --> N["{}"]
```

```c
void subsets(int i) {
    if (i == n) { print(chosen); return; }   // saare n faisle ho gaye
    chosen[k++] = a[i];  subsets(i + 1);     // a[i] LO
    k--;                 subsets(i + 1);     // MAT LO (pehle lena undo karo)
}
```

**2ⁿ leaves**, isliye time O(2ⁿ · n) hai. Ye Phase 2 ke bitmask loop ka recursive version hai.
Wahi tree "kitne subsets ka jod k hai?", "kya kisi subset ka jod k hai?", aur bahut saare sawaalon ka jawab deta hai.

---

<a id="12-what-is-backtracking"></a>
## 12. Backtracking kya hai?

> **Backtracking** = solution **kadam dar kadam** banao. Jab ek adhoora solution ab kisi
> valid jawab tak nahi le ja sakta, **aakhri kadam undo karo** aur agla vikalp try karo.

> 🏠 **Asli zindagi ka udaharan:** bhoolbhulaiya mein ghoomna. Har mod par aap ek raasta chunte ho. Agar dead end aaye, to aap
> aakhri mod tak **wapas** chalte ho aur wahan doosra raasta try karte ho. Aap kabhi pehle se band raasta
> nahi khojte. Yahi backtracking hai, aur dekhe gaye galiyaron par chalk ke nishaan hi `visited` array hai.

Saare adhoore solutions milkar ek **state-space tree** banate hain. Backtracking is tree par depth-first chaal hai
jo safal na ho sakne wali shaakhaon ko **kaat (prune)** deti hai:

```mermaid
flowchart TD
    R["khaali solution"] --> A["vikalp 1"]
    R --> B["vikalp 2"]
    R --> C["vikalp 3"]
    A --> A1["ab tak valid"]
    A --> A2["niyam todta hai<br/>PRUNED"]
    A1 --> S1["poora solution ✔"]
    B --> B1["niyam todta hai<br/>PRUNED"]
    C --> C1["ab tak valid"]
    C1 --> C2["dead end<br/>wapas jao"]
    style A2 fill:#ffd6d6
    style B1 fill:#ffd6d6
    style C2 fill:#ffd6d6
    style S1 fill:#d6f5d6
```

---

<a id="13-the-backtracking-template"></a>
## 13. Backtracking template

Lagbhag har backtracking solution ka aakaar yahi hota hai:

```c
void backtrack(state) {
    if (state is a complete solution) {
        record it;
        return;
    }
    for (each choice available in this state) {
        if (choice breaks a rule) continue;   // PRUNE
        make the choice;                      // CHOOSE
        backtrack(new state);                 // EXPLORE
        undo the choice;                      // UN-CHOOSE (backtrack)
    }
}
```

```mermaid
flowchart TD
    A["backtrack(state)"] --> B{"poora solution?"}
    B -- Haan --> C["darj karo, return"]
    B -- Nahi --> D["har sambhav vikalp ke liye"]
    D --> E{"kya ye niyam todta hai?"}
    E -- Haan --> D
    E -- Nahi --> F["CHOOSE: state par lagao"]
    F --> G["EXPLORE: backtrack(naya state)"]
    G --> H["UN-CHOOSE: state theek waisa hi wapas karo"]
    H --> D
    D -- "koi vikalp nahi bacha" --> I["caller ko return karo"]
```

**Kisi bhi backtracking solution ko design karne ke teen sawaal:**
1. Har step par **vikalp** kya hai? (kaunsa item, kaunsa column, kaunsa digit, kaunsi disha)
2. Kya cheez vikalp ko **invalid** banati hai? (wahi aapki pruning hai)
3. Solution kab **poora** hota hai?

---

## 14. Permutations

📄 Udaharan: `examples/11_permutations.c`

Saare n! kram. Do standard tareeke hain:

| Tareeka | Idea | Undo step |
|--------|------|-----------|
| `used[]` array | position `pos` ko kisi bhi abhi tak na use kiye item se bharo | `used[i] = 0` |
| swapping | `a[pos]` ko har `a[i]` (i ≥ pos) se swap karo, phir `pos + 1` par recurse | wapas swap |

```mermaid
flowchart TD
    R["_ _ _"] --> A["1 _ _"]
    R --> B["2 _ _"]
    R --> C["3 _ _"]
    A --> A1["1 2 _"] --> A11["1 2 3"]
    A --> A2["1 3 _"] --> A21["1 3 2"]
    B --> B1["2 1 _"] --> B11["2 1 3"]
    B --> B2["2 3 _"] --> B21["2 3 1"]
    C --> C1["3 1 _"] --> C11["3 1 2"]
    C --> C2["3 2 _"] --> C21["3 2 1"]
```

> 🏠 **Asli zindagi ka udaharan:** 3 mehmaanon ko 3 kursiyon par bithana. Kursi 1 ke 3 vikalp, phir kursi 2 ke bache hue
> mehmaanon mein se 2, aur kursi 3 ko jo bacha: 3 × 2 × 1 = 6 vyavasthaayein.

Time: O(n · n!). Ise sirf lagbhag n ≤ 10 ke liye use karo.

---

## 15. Combinations

📄 Udaharan: `examples/12_combinations.c`, `examples/13_combination_sum.c`

n mein se k chunne ke liye jahan **kram maayne nahi rakhta**, {1,2} aur {2,1} dono banane se bachne ke liye
**hamesha badhte kram mein chuno**: x chunne ke baad, agla chunav x + 1 se shuru hota hai.

| Problem | Agla start index | Kyun |
|---------|------------------|-----|
| combinations (har item ek baar) | `i + 1` | items dohra nahi sakte |
| combination sum (asimit dobara use) | `i` | wahi item phir chuna ja sakta hai |
| duplicates wale subsets / comb. sum II | `i + 1`, aur barabar padosi chhodo | dekho section 16 |

**Combination sum mein pruning:** pehle candidates sort karo. Jab `c[i] > remaining`, har baad ka
candidate bhi bahut bada hai, isliye `continue` ki jagah `break` karo.

---

<a id="16-handling-duplicates"></a>
## 16. Duplicates sambhalna

Agar input mein duplicates hain (jaise `[1, 2, 2]`), to saadhaaran algorithms dohraaye jawab dete hain ({1,2} do baar).
Sudhaar:

1. Input ko **sort** karo taaki barabar values paas-paas hon.
2. Ek level ke vikalpon ke loop mein, **usi level par pichhli value ke barabar value chhodo**:

```c
for (int i = start; i < n; i++) {
    if (i > start && a[i] == a[i - 1]) continue;   // is level par same value pehle hi try ho chuki
    ...
}
```

```mermaid
flowchart TD
    R["level: agla element chuno<br/>1, 2, 2' mein se"] --> A["1"]
    R --> B["2"]
    R --> C["2' (usi level par 2 jaisi value)<br/>CHHODA"]
    B --> B1["2, 2'<br/>(allowed: gehra level)"]
    style C fill:#ffd6d6
```

Niyam duplicates ko **bhai-behnon ke beech** (same level) chhodta hai, raaste ke saath nahi. Isliye [2, 2] ab bhi ek baar banta hai.
Duplicates wale permutations ke liye: `a[i]` chhodo agar woh `a[i−1]` ke barabar hai aur `a[i−1]` abhi use **nahi** ho raha.

---

<a id="17-n-queens-and-sudoku"></a>
## 17. N-Queens aur Sudoku

📄 Udaharan: `examples/14_n_queens.c`, `examples/15_sudoku_solver.c`

### N-Queens

N × N board par N queens aise rakho ki koi do ek doosre par hamla na karein.
**Har row mein ek queen** rakho, har column try karte hue. Position safe hai agar uska column aur dono diagonals khaali hon:

| Line | Uske saath sthir | Array |
|------|------------------|-------|
| column | c | `col[c]` |
| "/" diagonal | r + c | `diag1[r + c]` |
| "\\" diagonal | r − c (N−1 se khiskao taaki ≥ 0 ho) | `diag2[r − c + N − 1]` |

Ye teen arrays har safety check ko **O(1)** banate hain. Solutions ki sankhya: N=4 → 2, N=8 → 92, N=10 → 724 (example se verify).

```
 . Q . .        4-Queens, 2 solutions mein se ek
 . . . Q
 Q . . .
 . . Q .
```

### Sudoku

Ek khaali cell dhoondho, uski row, column aur box se allowed har digit try karo, recurse karo, aur fail hone par mitao.

```mermaid
flowchart TD
    A["solve()"] --> B{"koi khaali cell?"}
    B -- Nahi --> C["hal ho gaya: true return"]
    B -- Haan --> D["SABSE KAM allowed digits wala<br/>khaali cell chuno"]
    D --> E["har allowed digit d ke liye"]
    E --> F["d rakho"]
    F --> G{"solve() safal?"}
    G -- Haan --> C
    G -- Nahi --> H["d mitao"] --> E
    E -- "koi digit nahi bacha" --> I["false return<br/>(caller apna agla digit try karta hai)"]
```

Example mein use hue do speed-ups:
- **bitmasks** `row_used[r]`, `col_used[c]`, `box_used[b]` "kya d allowed hai?" ko ek bit test bana dete hain (Phase 2).
- **sabse constrained cell pehle** (MRV heuristic): sirf 1 vikalp wala cell majboor hai. Majboor cells pehle bharne se
  tree laakhon nodes se kuch sau tak sikud jaata hai.

---

## 18. Grid backtracking

📄 Udaharan: `examples/16_rat_in_maze.c`, `examples/18_flood_fill.c`

Grid par, vikalp **4 dishaayein** hain. Direction arrays (Phase 3) aur ek `visited` array use karo:

```c
visited[r][c] = 1;                          // chuno
for (d = 0; d < 4; d++) { ... explore(nr, nc); }
visited[r][c] = 0;                          // un-choose: doosre raaste is cell ko use kar sakte hain
```

| Kaam | Explore ke baad unmark karein? |
|------|-------------------------|
| **saare raaste** list karo (rat in a maze, word search) | **Haan**, kyunki cell kisi aur raaste ka hissa ho sakta hai |
| **flood fill** / islands ginna / reachability | **Nahi**, kyunki har cell ko kul milaakar sirf ek baar dekhna hai |

Doosri tarah saadhaaran DFS hai (Phase 10), aur O(R·C) mein chalti hai. Pehli tarah exponential ho sakti hai.

> 🏠 **Flood fill ka asli zindagi ka udaharan:** MS Paint ka paint-bucket tool. Kisi area par click karne se
> same rang ka har juda pixel naye rang ka ho jaata hai. Har pixel apne padosiyon ko rangta hai, jo apne padosiyon ko, jab tak
> koi seema phailaav na rok de.

---

## 19. String backtracking

📄 Udaharan: `examples/17_generate_parentheses.c`

| Problem | Har step par vikalp | Validity check |
|---------|--------------------|----------------|
| parentheses banao | `(` ya `)` jodo | open < n; close < open |
| phone letter combinations | current digit ke liye ek letter | koi nahi |
| palindrome partitioning | agla tukda kahan khatam ho | tukda palindrome hona chahiye |
| IP addresses wapas banao | agle hisse ke liye 1, 2 ya 3 digits | value ≤ 255, aage zero nahi |
| word break (saare sentences) | agla kaunsa dictionary word aata hai | word yahan match hona chahiye |

**Parentheses banao (n = 2):**

```mermaid
flowchart TD
    R["(khaali)<br/>open=0 close=0"] --> A["(<br/>1,0"]
    A --> B["((<br/>2,0"]
    A --> C["()<br/>1,1"]
    B --> D["(()<br/>2,1"] --> E["(())  ✔"]
    C --> F["()(<br/>2,1"] --> G["()()  ✔"]
```

Shuru mein `)` jaisi shaakhaayein kabhi banti hi nahi, kyunki constraints unhe banne se pehle hi kaat dete hain.
Results ki sankhya **Catalan number** hai: 1, 1, 2, 5, 14, 42, 132, …

---

## 20. Pruning

Backtracking exponential ho sakta hai, aur **pruning** hi use vyavahaarik banati hai. Prune karne ke tareeke:

| Technique | Udaharan |
|-----------|---------|
| Constraints recurse karne se **pehle** check karo, leaf par nahi | N-Queens: rakhne se pehle column/diagonals test karo |
| **Sort** karo aur vikalp seema paar kare to `break` | combination sum |
| Bacha hua gino: agar bache items bachi jagahein nahi bhar sakte to ruko | combinations: `x ≤ n − (k − size) + 1` |
| Bounds: agar best case bhi current best ko na hara sake to ruko | barabar subsets mein partition: bucket overflow ho to ruko |
| Sabse constrained vikalp pehle | Sudoku MRV, graph colouring |
| Symmetry | N-Queens: sirf pehli row ka left aadha hal karo, phir ginti double karo |

> 🏠 **Asli zindagi ka udaharan:** 4-digit lock code dhoondhna jahan aap jaante ho ki digits ka jod 10 hai. Jaise hi
> pehle do digits ka jod 12 ho jaaye, aakhri do try karne ka koi matlab nahi. Aapne ek kadam mein 100 combinations prune kar diye.

---

## 21. Complexity

| Algorithm | Time | Extra space (stack) |
|-----------|------|---------------------|
| linear recursion (factorial, sum) | O(n) | O(n) |
| halving recursion (binary search, power) | O(log n) | O(log n) |
| Tower of Hanoi | O(2ⁿ) | O(n) |
| naive Fibonacci / stairs | O(φⁿ) ≈ O(1.618ⁿ) | O(n) |
| memoized Fibonacci / stairs | O(n) | O(n) |
| saare subsets | O(2ⁿ · n) | O(n) |
| saare permutations | O(n! · n) | O(n) |
| combinations C(n, k) | O(C(n,k) · k) | O(k) |
| N-Queens | ≤ O(n!) (pruning ke saath bahut kam) | O(n) |
| Sudoku | worst case exponential, pruning ke saath vyavhaar mein bahut chhota | O(81) |
| flood fill | O(R · C) | O(R · C) worst case gehraai |

**Backtracking algorithm ka andaaza kaise lagayein:** (leaves ya solutions ki sankhya) × (har leaf par kaam), jahan
leaves ki sankhya lagbhag (har step ke vikalp)^(gehraai) hai.

---

<a id="22-common-mistakes"></a>
## 22. Aam galtiyan

| Galti | Lakshan | Sudhaar |
|---------|---------|-----|
| base case gayab ya galat | stack overflow / segfault | sabse chhota input pehle sambhalo |
| input chhota nahi hota | anant recursion | har call base case ki taraf badhni chahiye |
| vikalp **undo** karna bhoolna | galat ya gayab jawab | har "choose" ka ek matching "un-choose" ho |
| galat kram mein undo | bigda state | jo kiya uska theek ulta undo karo |
| shared buffer ka **pointer** jawab ki tarah save karna | saare saved jawab ek jaise dikhte hain | darj karte waqt current solution ki **copy** karo |
| same subproblem par do baar recurse | exponential time | memoize karo, ya ek baar nikaalkar store karo |
| bade inputs par gehra recursion (n = 10⁶) | crash | iterative version ya explicit stack use karo |
| tests ke beech global counters reset nahi | galat total | har call se pehle state reset karo |
| output mein duplicates | dohraaye jawab | sort + barabar siblings chhodo (section 16) |

**Debugging tip:** ek `depth` parameter jodo aur `"%*s"` indentation print karo (jaise example 01 mein) taaki calls ka tree dikhe.

---

## 23. Phase 4 checklist

- [ ] Kisi bhi recursive function ka base case aur recursive case pehchaano
- [ ] `fact(4)` ka call stack banao aur batao har frame mein kya hai
- [ ] Leap of faith use karo: sum/max/reverse/palindrome bina trace kiye recursively likho
- [ ] Kaam call se pehle vs baad aane par output ka kram predict karo
- [ ] Fast power, gcd aur binary search recursively likho
- [ ] Mutual recursion samjhao aur expression evaluator likho
- [ ] fib(5) ka recursion tree banao aur memoization jodo
- [ ] Tower of Hanoi hal karo aur 2ⁿ − 1 chaalein saabit karo
- [ ] Explicit stack ke saath recursion ko loop mein badlo
- [ ] Subsets (pick/not-pick), permutations (do tareeke) aur combinations banao
- [ ] Backtracking template yaad se likho: choose → explore → un-choose
- [ ] Sort + skip-equal-siblings se duplicate jawab hatao
- [ ] O(1) safety checks ke saath N-Queens, aur bitmasks ke saath Sudoku hal karo
- [ ] Grid backtracking karo aur jaano visited cells ko kab unmark karna hai
- [ ] Kam se kam teen pruning techniques lagao
- [ ] `problems/PROBLEMS.md` ke 38 mein se kam se kam 30 problems hal karo

**Aage:** Phase 5 — Searching aur Sorting.
