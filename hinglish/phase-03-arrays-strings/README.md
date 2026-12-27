# Phase 3 — Arrays aur Strings
<!-- visual-update-v1 -->

> **Is phase ka lakshya:** woh core *techniques* seekhna jo dheemi O(n²) ya O(n³) array aur string
> solutions ko O(n) ya O(n log n) mein badal deti hain: prefix sums, difference arrays, two pointers, sliding
> windows, Kadane ka algorithm, partitioning, aur classic string-matching algorithms (KMP,
> Rabin-Karp, Z). Lagbhag 40% interview questions in patterns par bane array/string questions hote hain.
>
> **Andaazit samay:** 2 hafte
>
> **Pehle se zaroori:** Phase 0 (arrays, strings, pointers), Phase 1 (complexity), Phase 2 (hashing ke liye modular arithmetic).

---

<a id="how-to-use-this-folder"></a>
## Is folder ko kaise use karein

```
phase-03-arrays-strings/
├── README.md            <- theory (ye file)
├── examples/            <- 18 example programs (har ek assert se khud check karta hai)
├── problems/
│   └── PROBLEMS.md      <- hints ke saath 39 problems
├── solutions/           <- 39 solutions, zyadatar brute force se cross-check kiye
└── Makefile             <- make / make test / make clean
```

**Is phase ka bada idea:** lagbhag har problem ke liye, pehle **brute force** likho, phir poochho:
*"Main kaunsa kaam dohra raha hoon?"* Neeche ki har technique ek khaas tarah ka dohraya kaam hatati hai.

| Dohraya kaam | Use hatane wali technique |
|---------------|---------------------------|
| ranges ko baar-baar jodna | prefix sums |
| range updates baar-baar lagana | difference array |
| sorted data mein saari jodiyan try karna | two pointers |
| har window dobara nikaalna | sliding window |
| subarray search dobara shuru karna | Kadane |
| mismatch ke baad text dobara padhna | KMP / Z-algorithm |
| har substring ke characters dobara compare karna | rolling hash (Rabin-Karp) |

---

<a id="table-of-contents"></a>
## Vishay suchi

**Part A — Arrays**
1. [Arrays: memory aur operation ki keemat](#1-arrays-memory-and-costs)
2. [In-place badlaav](#2-in-place-modification)
3. [Prefix sums (1D aur 2D)](#3-prefix-sums)
4. [Difference arrays](#4-difference-arrays)
5. [Two pointers: ulte siron se](#5-two-pointers-opposite-ends)
6. [Two pointers: ek hi disha (read/write)](#6-two-pointers-same-direction)
7. [Sliding window: fixed size](#7-sliding-window-fixed-size)
8. [Sliding window: badalta size](#8-sliding-window-variable-size)
9. [Monotonic deque: window maximum](#9-monotonic-deque)
10. [Kadane ka algorithm](#10-kadanes-algorithm)
11. [Partitioning: Dutch National Flag](#11-dutch-national-flag)
12. [Boyer–Moore majority vote](#12-majority-vote)
13. [Sorting ek tool ke roop mein: intervals](#13-sorting-as-a-tool)
14. [Matrices](#14-matrices)

**Part B — Strings**

15. [String ki zaroori baatein dobara](#15-string-essentials)
16. [Frequency ginti](#16-frequency-counting)
17. [Palindromes: centre ke aas-paas phailao](#17-palindromes)
18. [Pattern matching: seedha tareeka](#18-naive-pattern-matching)
19. [KMP aur prefix function](#19-kmp)
20. [Rabin–Karp aur rolling hashes](#20-rabinkarp)
21. [Z-algorithm](#21-z-algorithm)
22. [Technique chunna](#22-choosing-a-technique)
23. [Phase 3 checklist](#23-phase-3-checklist)

---

# Part A — Arrays

<a id="1-arrays-memory-and-costs"></a>
## 1. Arrays: memory aur keemat

📄 Udaharan: `examples/01_array_operations.c`

> 🏠 **Asli zindagi ka udaharan:** ticket counter par line mein khade log. 5th insaan dhoondhna
> turant hai (5 jagah gino). Par agar kisi ko **position 2 par ghusaana** ho, to position 2 se
> aage sabko ek kadam peeche hatna padta hai, jo O(n) hai. Line ke **aakhir** mein judna muft hai.

Array barabar size ke elements ka ek **lagaatar (contiguous)** block hai. Element i
`base + i * sizeof(element)` par rehta hai, isliye access O(1) hai. Lagaatar hona hi wajah hai ki arrays **cache-friendly** hain:
CPU aas-paas ke elements ek saath load karta hai, jisse array loops asal mein bahut tez chalte hain.

| Operation | Keemat | Kyun |
|-----------|------|-----|
| read / write `a[i]` | O(1) | address ka hisaab |
| search (unsorted) | O(n) | sab kuch dekhna padta hai |
| search (sorted) | O(log n) | binary search (Phase 5) |
| position p par insert | O(n) | `a[p..n-1]` ko right shift, **peeche se shuru karke** |
| position p par delete | O(n) | `a[p+1..n-1]` ko left shift |
| aakhir mein insert / delete | O(1) | kuch shift nahi (dynamic array ke liye amortised O(1)) |

```
index 2 par 99 insert:
[10 20 30 40 __]   peeche se shift:  a[4]=a[3], a[3]=a[2]
[10 20 30 30 40]
[10 20 99 30 40]   phir a[2] likho
```

> ⚠️ Agar aap **aage** se shuru karke right shift karte ho, to copy karne se pehle values overwrite ho jaati hain.

**Bahut saare elements delete karna:** n baar delete call karna O(n²) hai. Ek read/write pass O(n) hai (section 6).

---

<a id="2-in-place-modification"></a>
## 2. In-place badlaav

"In place" matlab O(1) extra memory use karna: copy banane ki jagah input ko hi dobara jamaana.
Interviewers aksar ise maangte hain. Tools:

- do positions **swap** karo
- two pointers se range **ulto** (P0 problem 7)
- write pointer se **overwrite** karo (section 6)
- maujooda values mein **extra jaankari chhupao** (jaise index i ko visited mark karne ke liye `a[i]` negative karo,
  jab saari values positive hon; dekho Problem 5)

**Reversal trick:** array ko k se rotate karna = teen reversals (P0 problem 12). Sentence mein words ulatna =
poori string ulto, phir har word ulto (P0 problem 19).

---

## 3. Prefix sums

📄 Udaharan: `examples/02_prefix_sum.c`

> 🏠 **Asli zindagi ka udaharan:** ek **bank passbook**. Usmein sirf jama aur nikaasi nahi hoti; woh
> har entry ke baad chalta balance bhi dikhati hai. 1 March se 31 March ke beech kitna paisa aaya, ye jaanne ke liye
> aap har entry nahi jodte. Aap (31 March ka balance) − (28 February ka balance) lete ho. Wahi ghataav
> theek P[r+1] − P[l] hai.

```mermaid
flowchart LR
    A["a = 3, 1, 4, 1, 5, 9"] --> B["ek baar banao, O(n)<br/>P = 0, 3, 4, 8, 9, 14, 23"]
    B --> C["query sum(2..4)<br/>= P[5] − P[2]<br/>= 14 − 4 = 10"]
    B --> D["query sum(0..5)<br/>= P[6] − P[0] = 23"]
```

**Problem:** bahut saari queries "a[l..r] ka jod". Har range ko shuru se jodna har query mein O(n) hai.

**Pehle se nikaalo** P[i] = a[0] + a[1] + … + a[i−1], **P[0] = 0** ke saath:

```
index:     0   1   2   3   4   5
a     =  [ 3,  1,  4,  1,  5,  9 ]
P     =  [0, 3,  4,  8,  9, 14, 23]

sum(l..r) = P[r+1] − P[l]
sum(2..4) = P[5] − P[2] = 14 − 4 = 10      (4 + 1 + 5)
```

Setup O(n) hai, aur har query **O(1)**. Shuru ka 0 l = 0 ka special case hata deta hai.

<a id="things-prefix-sums-unlock"></a>
### Prefix sums se khulne wali cheezein

| Sawaal | Kaise |
|----------|-----|
| equilibrium index (left jod = right jod) | left = P[i], right = total − P[i+1] |
| woh subarrays jinka jod even hai | P[r+1] − P[l] even ⇔ P[r+1] aur P[l] ki parity same → jodiyan gino (Problem 8) |
| barabar 0 aur 1 wala sabse lamba subarray | 0 → −1 map karo, phir do barabar prefix sums jitni door ho sake dhoondho (Problem 9) |
| sum = k wale subarrays | jodiyan P[j] − P[i] = k gino, jiske liye hash map chahiye (Phase 8) |
| prefix products, prefix XOR, prefix max | alag operation ke saath wahi idea |

### 2D prefix sums

S[i][j] = (0,0) se (i−1, j−1) tak ke rectangle ka jod. **Inclusion–exclusion** se banao:

```
S[i][j] = g[i-1][j-1] + S[i-1][j] + S[i][j-1] − S[i-1][j-1]
                       (upar ka hissa) (baaya hissa) (do baar gina, ek baar hatao)
```

Rectangle (r1, c1)–(r2, c2) ka jod:

```
S[r2+1][c2+1] − S[r1][c2+1] − S[r2+1][c1] + S[r1][c1]
```

```
┌────────────┬─────────┐
│     A      │    B    │     rectangle D = poora − (A+B) − (A+C) + A
├────────────┼─────────┤
│     C      │    D    │
└────────────┴─────────┘
```

O(R·C) setup, har rectangle query O(1).

---

## 4. Difference arrays

📄 Udaharan: `examples/03_difference_array.c`

> 🏠 **Asli zindagi ka udaharan:** train ka conductor har station par sabko nahi ginta. Woh bas likhta hai
> "station 2 par +30 chadhe" aur "station 6 par −30 utre". Un notes ko station-dar-station jodne se
> har jagah train mein logon ki sankhya mil jaati hai. Har yatri samooh sirf **2 notes** mein darj hota hai,
> chahe woh kitne bhi stations safar karein.

```mermaid
flowchart LR
    U["update: a[l..r] mein v jodo"] --> D1["D[l] += v"]
    U --> D2["D[r+1] −= v"]
    D1 --> R["saare updates ke baad:<br/>a = D ka prefix sum"]
    D2 --> R
```

Ulti problem: bahut saare **updates** "a[l..r] mein v jodo", phir final array ek baar padho.

```
D[l] += v;      D[r + 1] -= v;          (D ka size n + 1)
phir a[i] = D[0] + D[1] + ... + D[i]    (D ka prefix sum)
```

```
n = 6, updates [1,3] par +2, [2,5] par +5
D = [0, 2, 5, 0, −2, 0, −5]
a = [0, 2, 7, 7,  5, 5]
```

Har update O(1) hai, aur dobara banana O(n). Classic upyog: flight bookings, car pooling, har point ko kitne
intervals dhakte hain ye ginna, aur meetings ka maximum overlap (Problem 7).

**Prefix sum aur difference array ek doosre ke ulte hain**: prefix-sum array ka difference wapas
original array deta hai, aur ulta bhi.

---

<a id="5-two-pointers-opposite-ends"></a>
## 5. Two pointers: ulte siron se

📄 Udaharan: `examples/04_two_pointers.c`

> 🏠 **Asli zindagi ka udaharan:** keemat ke hisaab se sorted gift items ki ek shelf, aur do gifts ke liye theek ₹900 ka budget.
> Ek dost sabse saste sire se shuru karta hai aur doosra sabse mehnge sire se. Agar dono keematon ka jod
> ₹900 se zyada ho, to mehenga item kisi ke saath jod nahi ban sakta, isliye woh dost ek kadam left jaata hai. Agar jod bahut
> kam ho, to sasta wala right jaata hai. Woh zyada se zyada n steps mein beech mein milte hain.

```mermaid
flowchart TD
    A["l = 0, r = n − 1"] --> B{"kya l, r se chhota hai?"}
    B -- Nahi --> N["koi jodi nahi mili"]
    B -- Haan --> C["s = a[l] + a[r]"]
    C --> D{"s ko target se compare karo"}
    D -- "barabar" --> F["jodi mil gayi"]
    D -- "s chhota" --> G["l++<br/>(bada jod chahiye)"] --> B
    D -- "s bada" --> H["r--<br/>(chhota jod chahiye)"] --> B
```

`l` ko shuru mein aur `r` ko aakhir mein rakho, phir unhe ek doosre ki taraf le jao. Ye tab kaam karta hai jab **har comparison
se ek sira hamesha ke liye chhoda ja sake**, jo sorted arrays mein aam taur par sach hai.

**Sum = target wali jodi (sorted array):**

```
a = [1 2 4 5 7 11], target 9
l=0 (1), r=5 (11): 12 > 9  → r--   (11 KISI bhi partner ke liye bahut bada, chhodo)
l=0 (1), r=4 (7) :  8 < 9  → l++   (1 KISI bhi partner ke liye bahut chhota)
l=1 (2), r=4 (7) :  9      → mil gaya
```

**Ye sahi kyun hai:** agar a[l] + a[r] > target, to a[r] plus ≥ a[l] wala kuch bhi bhi bahut bada hai. Kyunki a[r]
kisi bachi jodi ka hissa nahi ho sakta, use chhodna safe hai. Doosri disha ke liye bhi yahi tark chalta hai.

Har step ek pointer hilata hai → zyada se zyada n steps → **O(n) time, O(1) space** (brute force ka O(n²) ke mukaable).

| Problem | Hilane ka niyam |
|---------|-------------|
| pair sum (sorted) | sum < target → l++, sum > target → r-- |
| 3Sum | i fix karo, phir baaki par pair-sum chalao → O(n²) (Problem 10) |
| sabse zyada paani wala container | **chhoti** deewar hilao (Problem 11) |
| baarish ka paani rokna | chhote max wali side hilao (Problem 12) |
| reverse / palindrome check | compare/swap, phir dono hilao |
| sorted array ke squares | sabse bada square do siron mein se ek par hai (Problem 14) |

<a id="two-pointers-on-two-arrays"></a>
### Do arrays par two pointers

Do sorted arrays ko **merge** karo: har ek mein ek pointer, aur har baar chhota lo (merge sort ka merge step).
Aise array mein **in place** merge karne ke liye jiske aakhir mein khaali jagah ho, **peeche se** bharo taaki kuch overwrite na ho (Problem 13).

---

<a id="6-two-pointers-same-direction"></a>
## 6. Two pointers: ek hi disha

📄 Udaharan: `examples/05_fast_slow_pointers.c`

> 🏠 **Asli zindagi ka udaharan:** tokri se acche aam chhaant kar crate mein rakhna. Aapka **read** haath har
> aam ek-ek karke uthata hai. Aapka **write** haath sirf acche wale crate ke left se ek ke baad ek rakhta hai.
> Kharab aam bas kabhi rakhe hi nahi jaate. Acche wale apne asli kram mein rehte hain.

```mermaid
flowchart TD
    A["write = 0"] --> B["for read = 0 .. n−1"]
    B --> C{"a[read] rakhna hai?"}
    C -- Haan --> D["a[write] = a[read]<br/>write++"]
    C -- Nahi --> E["chhod do"]
    D --> B
    E --> B
    B -- "loop khatam" --> F["nayi length = write"]
```

Ek `read` pointer har element par jaata hai. Ek `write` pointer batata hai agla **rakha gaya** element kahan jaayega.

```
zeros hatao: [0 1 0 3 12]
read=1 (1)  → a[0]=1, write=1
read=3 (3)  → a[1]=3, write=2
read=4 (12) → a[2]=12, write=3
baaki ko zeros se bharo → [1 3 12 0 0]
```

O(n), O(1) space, aur ye **stable** hai (rakhe gaye elements apna kram rakhte hain).

Roop:
- sorted array se duplicates hatao (P0 problem 13)
- zyada se zyada k copies rakho: a[read] rakho agar `write < k || a[read] != a[write - k]`
- swaps se kisi condition ke hisaab se partition (stable nahi, par bharne ka step nahi chahiye)
- **linked lists par fast/slow pointers** (cycle detection, beech ka node) Phase 6 mein aate hain

---

## 7. Sliding window: fixed size

📄 Udaharan: `examples/06_sliding_window_fixed.c`

> 🏠 **Asli zindagi ka udaharan:** baarish ka 7-din ka moving average. Har naye din, aaj ki baarish jodo aur
> 7 din pehle ki reading hatao. Aap kabhi saare 7 din dobara nahi jodte.

Theek k lagaatar elements ki har window ke liye, window ko shuru se dobara mat nikaalo. Use **khiskao**:
right se aane wala element jodo aur left se jaane wala hatao.

```
a = [2 1 5 1 3 2], k = 3
[2 1 5] 1 3 2      sum 8
 2[1 5 1]3 2       sum 8 + 1 − 2 = 7
 2 1[5 1 3]2       sum 7 + 3 − 1 = 9   ← max
 2 1 5[1 3 2]      sum 9 + 2 − 5 = 6
```

```c
for (i = 0; i < k; i++) add(a[i]);       // pehli window
record();
for (i = k; i < n; i++) {
    add(a[i]);                           // aata hai
    remove(a[i - k]);                    // jaata hai
    record();
}
```

O(n·k) ki jagah **O(n)**. Window koi bhi state rakh sakti hai jo jodna aur hatana support kare: jod,
vowels ki ginti, frequency array (anagram search, Problem 20), vagairah.

---

<a id="8-sliding-window-variable-size"></a>
## 8. Sliding window: badalta size

📄 Udaharan: `examples/07_sliding_window_variable.c`

> 🏠 **Asli zindagi ka udaharan:** daal par chalta ek **ilii (caterpillar)**. Uska sir (r) aur patte khaane aage badhta hai.
> Jab usne bahut zyada kha liya (window invalid), uski poonchh (l) tab tak paas aati hai jab tak woh phir theek na mehsoos kare.
> Koi bhi sira kabhi peeche nahi jaata, isliye ilii O(n) chaalon mein daal paar karti hai.

```mermaid
flowchart TD
    A["l = 0, best = 0"] --> B["for r = 0 .. n−1"]
    B --> C["a[r] ko window mein jodo"]
    C --> D{"kya window valid hai?"}
    D -- Nahi --> E["a[l] hatao<br/>l++"] --> D
    D -- Haan --> F["best = max(best, r − l + 1)"]
    F --> B
    B -- "loop khatam" --> G["jawab = best"]
```

**Kaunsa window template use karein?**

```mermaid
flowchart TD
    Q{"problem kya poochh rahi hai?"} -- "size k ki har window" --> FX["fixed window<br/>right jodo, left hatao"]
    Q -- "X poora karne wali SABSE LAMBI window" --> LG["r badhao, l ghatao<br/>jab tak INVALID,<br/>phir darj karo"]
    Q -- "X poora karne wali SABSE CHHOTI window" --> SH["r badhao, aur jab tak VALID:<br/>darj karo, phir l ghatao"]
    Q -- "ghatane par shart toot-ti hai<br/>(jaise negative numbers, sum = k)" --> NO["sliding window FAIL<br/>prefix sums + hashing use karo"]
```

Ab window [l, r] ek shart sach rakhne ke liye **badhti** (r++) aur **ghatti** (l++) hai.

**Template: sabse lambi valid window**
```c
l = 0;
for (r = 0; r < n; r++) {
    add(a[r]);
    while (!valid()) remove(a[l++]);     // phir valid hone tak ghatao
    best = max(best, r - l + 1);
}
```

**Template: sabse chhoti valid window**
```c
l = 0;
for (r = 0; r < n; r++) {
    add(a[r]);
    while (valid()) {                    // valid: darj karo, phir ghatane ki koshish karo
        best = min(best, r - l + 1);
        remove(a[l++]);
    }
}
```

**Nested loop ke baavjood O(n) kyun:** l sirf aage badhta hai, aur poore run mein kul milaakar
zyada se zyada n baar hil sakta hai. Isliye kul kaam ≤ 2n hai.

**Ye kab kaam karta hai?** Shart **monotone** honi chahiye: valid window ko ghatane par woh valid rahe (ya
invalid ko badhane par woh invalid rahe). Udaharan:
- ✅ **non-negative** numbers ke saath "sum ≥ target"
- ✅ "koi character dohraaya nahi", "zyada se zyada k zeros", "t ke saare characters shaamil"
- ❌ negative numbers ke saath "sum = k". Ghatane se jod badh sakta hai, isliye uski jagah prefix sums + hashing (Phase 8) use karo.

**Bina dohraye characters wali sabse lambi substring** (`"abcabcbb"` → 3):
```
r ek char jodta hai; jab tak us char ki ginti > 1, s[l++] hatao
a b c → window "abc" (3) → a dohraaya → 'a' hatao → "bca" ...
```

---

## 9. Monotonic deque

📄 Udaharan: `examples/18_sliding_window_max.c`

> 🏠 **Asli zindagi ka udaharan:** chalti group photo mein sabse lambe khiladi ko dekhne ki line. Jab koi lamba insaan
> peeche judta hai, uske aage ke saare chhote log jab tak woh lamba wala maujood hai **kabhi sabse lambe nahi
> ho sakte**, isliye woh chale jaate hain. Aage wala insaan hamesha photo window mein bache logon mein sabse lamba hota hai.

**Size k ki har window ka maximum.** Saadhaaran sliding window ye nahi kar sakti: jab maximum window se nikal jaaye, naya maximum kya hai?

Aisa **indices ka deque rakho jinki values aage se peeche ghatti hain**:
1. i jodne se pehle, `a[back] <= a[i]` wala har peeche ka index pop karo. Woh elements purane *aur* bade nahi hain, isliye kabhi maximum nahi ban sakte.
2. i ko peeche push karo.
3. Agar aage ka index window se nikal gaya (`front <= i - k`), use pop karo.
4. Aage wala maximum hai.

```
a = [1 3 −1 −3 5 3 6 7], k = 3
i=0 (1):  dq=[1]
i=1 (3):  pop 1, dq=[3]
i=2 (−1): dq=[3,−1]        → max 3
i=3 (−3): dq=[3,−1,−3]     → max 3
i=4 (5):  pop all, dq=[5]  → max 5
i=5 (3):  dq=[5,3]         → max 5
i=6 (6):  pop all, dq=[6]  → max 6
i=7 (7):  dq=[7]           → max 7
```

Har index ek baar push aur zyada se zyada ek baar pop hota hai → **O(n)**. Yahi "monotonic" idea Phase 7 mein **monotonic
stack** deta hai (next greater element, stock span, largest rectangle).

---

<a id="10-kadanes-algorithm"></a>
## 10. Kadane ka algorithm

📄 Udaharan: `examples/08_kadane.c` (aur Phase 1, example 07)

> 🏠 **Asli zindagi ka udaharan:** aap dukaan chalate ho aur roz ka munaafa ya nuksaan likhte ho. Aapko lagaatar dinon
> ka sabse accha daur chahiye. Chalta total saath lekar dinon mein chalo. Agar chalta total kabhi
> **negative** ho jaaye, to ateet bas aapko neeche kheench raha hai, isliye agle din se naye sire se shuru karo. Ab tak ka sabse accha total yaad rakho.

```mermaid
flowchart TD
    A["cur = a[0], best = a[0]"] --> B["for i = 1 .. n−1"]
    B --> C{"cur + a[i], a[i] se kam?<br/>(ateet ek bojh hai)"}
    C -- Haan --> D["cur = a[i]<br/>(yahan se naya shuru)"]
    C -- Nahi --> E["cur = cur + a[i]<br/>(aage badhao)"]
    D --> F["best = max(best, cur)"]
    E --> F
    F --> B
    B -- "loop khatam" --> G["jawab = best"]
```

**Lagaatar subarray ka maximum jod.** Maano `cur` = index i par **khatam hone wale** subarray ka sabse accha jod:

> cur = max(a[i], cur + a[i])     best = max(best, cur)

```
a    = [−2  1 −3  4 −1  2  1 −5  4]
cur  = [−2  1 −2  4  3  5  6  1  5]
best = 6 (subarray 4 −1 2 1)
```

Kyun: i par khatam hone wala subarray ya to sirf `a[i]` hai, ya i−1 par khatam sabse acche subarray ko badhata hai. Agar woh sabse accha
negative hai, to use badhana sirf haalat bigaadta hai, isliye hum naye sire se shuru karte hain.

Ye sabse saral **dynamic programming** hai jo aapko milegi (Phase 12). Roop:

| Roop | Trick |
|---------|-------|
| indices return karo | yaad rakho current run kahan shuru hua |
| saare negative numbers | jawab = sabse bada akela element (upar ka template ise sambhalta hai) |
| circular array | max(normal Kadane, total − minimum subarray) — jab tak sab negative na hon (Problem 24) |
| maximum **product** subarray | i par khatam max aur min dono track karo, kyunki negative guna min max ban sakta hai (Problem 23) |
| kam se kam / zyada se zyada length k | prefix sums ke saath milao |

---

## 11. Dutch National Flag

📄 Udaharan: `examples/09_dutch_flag.c`

> 🏠 **Asli zindagi ka udaharan:** ek hi pass mein kapde teen dheron mein chhaantna: safed left deewar par, rangeen
> beech mein, gaadhe right deewar par. Aap ek baar mein ek kapda dekhte ho (`mid`). Jab aap kuch
> right deewar par phenkte ho, wahan se ek bina dekha kapda badle mein aata hai, isliye aage badhne se pehle naya kapda dekhna zaroori hai.

```mermaid
flowchart TD
    A["low = 0, mid = 0, high = n − 1"] --> B{"mid ≤ high ?"}
    B -- Nahi --> Z["sorted"]
    B -- Haan --> C{"a[mid] ?"}
    C -- "0" --> D["swap(a[low], a[mid])<br/>low++, mid++"] --> B
    C -- "1" --> E["mid++"] --> B
    C -- "2" --> F["swap(a[mid], a[high])<br/>high--<br/>(mid ko MAT hilao)"] --> B
```

0, 1 aur 2 wale array ko **ek pass, O(1) space** mein sort karo. Teen pointers rakho:

```
[ 0 0 0 | 1 1 1 | ? ? ? ? | 2 2 2 ]
          ^       ^       ^
         low     mid     high
```

| a[mid] | Kaam |
|--------|--------|
| 0 | swap(a[low], a[mid]); low++; mid++ |
| 1 | mid++ |
| 2 | swap(a[mid], a[high]); high-- (mid ko **mat** hilao: badle mein aayi value abhi dekhi nahi gayi) |

`mid <= high` tak loop chalao. Yahi 3-way partition (< pivot, = pivot, > pivot) bahut duplicates wale inputs par
Quick Sort ko tez banata hai (Phase 5).

---

## 12. Majority vote

📄 Udaharan: `examples/10_majority_vote.c`

> 🏠 **Asli zindagi ka udaharan:** ek chunaav jismein party X ka har voter kisi bhi doosri party ke theek ek voter ko
> cancel kar sakta hai (dono hall chhod dete hain). Agar X ke paas saare voters ke **aadhe se zyada** hain, to aakhir mein kuch X voters hall mein
> bache rehte hain, log chahe kisi bhi kram mein aayein. Algorithm is cancel karne ko ek akele counter se simulate karta hai.

O(n) time aur O(1) space mein **n/2 se zyada baar** aane wala element dhoondho (Boyer–Moore):

```c
cand = ?, count = 0
for x in a:
    if count == 0: cand = x
    count += (x == cand) ? 1 : −1
```

**Samajh:** har majority element ko ek alag element ke saath jodo aur dono cancel karo. Majority ke paas saare
elements ke aadhe se zyada hain, isliye kuch bachta hai. Bachne wala hi *akela sambhav* majority hai, isliye use doosre pass se check karo
jab majority maujood na bhi ho sakti ho.

**Saamanyikaran:** n/3 se zyada baar aane wale elements. Woh zyada se zyada 2 hain, isliye do counters ke saath **do**
candidates rakho (Problem 25).

---

<a id="13-sorting-as-a-tool"></a>
## 13. Sorting ek tool ke roop mein

📄 Udaharan: `examples/11_merge_intervals.c`

> 🏠 **Asli zindagi ka udaharan:** calendar mein meeting slots milaana. Jab meetings shuru ke samay se list ho jaati hain,
> to aap har meeting ko sirf **aakhri milaaye block** se compare karte ho, kabhi saari pichhli wali se nahi.

```mermaid
flowchart TD
    A["intervals ko start se sort karo"] --> B["merged = pehla interval"]
    B --> C["har agle interval ke liye"]
    C --> D{"start ≤ aakhri merged ka end?"}
    D -- Haan --> E["badhao:<br/>last.end = max(last.end, end)"]
    D -- Nahi --> F["naya merged interval shuru karo"]
    E --> C
    F --> C
```

Sorting ki keemat O(n log n) hai, par aksar ye baaki ko O(n) bana deti hai. Abhi ke liye C library ka `qsort` use karo. Phase 5
sikhata hai ki sorting kaise kaam karti hai.

| Sort karne ke baad... | ...ye aasaan ho jaata hai |
|------------------|----------------------|
| duplicates paas-paas baithte hain | duplicates dhoondhna/hatana |
| intervals start ke kram mein hain | merging: ek interval sirf **aakhri** merged wale se overlap kar sakta hai |
| jodiyan two pointers use kar sakti hain | pair sum, 3Sum |
| k-th sabse chhota index k−1 par hai | order statistics |

**Intervals merge karo:**
```
[1,3] [8,10] [2,6] [15,18] → sort → [1,3] [2,6] [8,10] [15,18]
[1,3] + [2,6] overlap (2 ≤ 3) → [1,6]; [8,10] 6 ke baad shuru → naya; ...
result: [1,6] [8,10] [15,18]
```

Structs ke liye comparator (Phase 0 se):
```c
int by_start(const void *x, const void *y) {
    const Interval *a = x, *b = y;
    return (a->start > b->start) - (a->start < b->start);
}
```

---

## 14. Matrices

📄 Udaharan: `examples/12_matrix_ops.c`

| Operation | Tareeka |
|-----------|--------|
| transpose (square, in place) | sirf j > i ke liye m[i][j] ↔ m[j][i] swap |
| 90° clockwise ghumao | transpose, phir har **row** ulto |
| 90° counter-clockwise ghumao | transpose, phir har **column** ulto |
| spiral kram | chaar seemayein top/bottom/left/right; → ↓ ← ↑ chalo aur ghatao |
| row- aur column-sorted matrix mein search | upar-daayein se shuru: bahut bada → left jao, bahut chhota → neeche jao → O(R + C) (Problem 30) |
| zero wali rows/columns ko zero karo, O(1) space | pehli row aur pehle column ko markers ki tarah use karo (Problem 31) |

```
1 2 3      transpose     1 4 7      reverse rows     7 4 1
4 5 6     ───────────►   2 5 8     ─────────────►    8 5 2
7 8 9                    3 6 9                       9 6 3
```

**Grid ke padosi:** (r, c) ke 4 padosiyon par jaane ke liye direction arrays use karo:
```c
int dr[] = {-1, 1, 0, 0}, dc[] = {0, 0, -1, 1};
for (int d = 0; d < 4; d++) { int nr = r + dr[d], nc = c + dc[d]; if (in bounds) ... }
```
Phase 10 mein grid BFS/DFS ke liye aap ise hamesha use karoge.

---

# Part B — Strings

<a id="15-string-essentials"></a>
## 15. String ki zaroori baatein

📄 Udaharan: `examples/13_string_basics.c`

Phase 0 se dobara: C string ek `char` array hai jo `'\0'` par khatam hota hai. Length n ki string ko n + 1 bytes chahiye.

| Jaal | Sudhaar |
|---------|-----|
| loop condition ke andar `strlen` → O(n²) | length ek baar store karo |
| loop mein `strcat` → O(n²) | write index rakho, ya StringBuilder use karo (P0 problem 31) |
| `char` signed ho sakta hai, isliye negative index ke saath `count[s[i]]` non-ASCII par crash karta hai | `(unsigned char)s[i]` se index karo |
| `strtok` string badalta hai aur khaali fields chhod deta hai | pehle copy karo, ya manual tokeniser likho |
| `==` se compare karna pointers compare karta hai | `strcmp` use karo |
| `snprintf` kaat sakta hai | uski return value check karo |

Output safe tareeke se banana: `snprintf(buf + k, cap - k, "%c%d", ch, count)` return karta hai ki woh kitne characters likhna chahta tha.

---

<a id="16-frequency-counting"></a>
## 16. Frequency ginti

Lowercase strings ke liye, `c - 'a'` se index kiya `int count[26]`. Kisi bhi byte ke liye, `(unsigned char)c` se index kiya `int count[256]`.
Frequency arrays **chhote alphabets ke liye hash map** ki tarah kaam karte hain, har update O(1).

| Problem | Idea |
|---------|------|
| anagram check | s ke liye +1, t ke liye −1, phir saari counts zero honi chahiye |
| pehla na dohraya char | gino, phir pehle count == 1 ke liye doosra pass |
| s mein p ke saare anagrams | size \|p\| ki fixed window, dono count arrays compare karo (ya "matches" counter rakho) (Problem 20) |
| t ke saare chars wali sabse chhoti window | variable window plus santusht characters ki ginti (Problem 18) |
| run-length encoding | barabar characters ke runs scan karo (Problem 33) |

---

## 17. Palindromes

📄 Udaharan: `examples/14_palindromes.c`

> 🏠 **Asli zindagi ka udaharan:** shaant taalaab mein patthar daalna. Lehar dono dishaon mein barabar phailti hai.
> Centre ke aas-paas phailana bhi wahi hai: jab tak dono taraf match ho, left aur right **saath** badhao.

Palindrome **check** karna: dono siron se two pointers (P0 problem 17).

**Sabse lambi palindromic substring — centre ke aas-paas phailao:** har palindrome ka ek centre hota hai, jo ya to ek character
(odd length) ya ek gap (even length) hai. Isse 2n − 1 centres milte hain. Jab tak siron match karein har ek se bahar phailao:

```
"babad", centre 1 ('a'): b·a·b ✔ → "bab" (3), phir dobara phailao: range se bahar
          centre 2 ('b'): a·b·a ✔ → "aba" (3)
```

O(n²) time, O(1) space. Brute force (har substring check) O(n³) hai. Wahi loop saari palindromic
substrings **ginta** bhi hai. Manacher ka algorithm ise O(n) mein karta hai (Phase 13).

**Zyada se zyada ek deletion ke saath valid palindrome:** pehle mismatch par, left character *ya* right wala
chhodkar try karo, aur baaki check karo (Problem 39).

---

<a id="18-naive-pattern-matching"></a>
## 18. Seedha pattern matching

Text t (length n) mein pattern p (length m) dhoondho: har start position try karo aur compare karo (P0 problem 21).

Worst case **O(n·m)**: t = `aaaaaaaa…a`, p = `aaab`. Har start fail hone se pehle m−1 characters match karta hai.
Mismatch ke baad, seedha tareeka ek se khiskata hai aur pehle dekhe characters **dobara padhta** hai.

---

## 19. KMP

📄 Udaharan: `examples/15_kmp.c`

> 🏠 **Asli zindagi ka udaharan:** aap lamba password `abababc` type kar rahe ho aur `ababab` type karne ke baad aakhri
> character par galti kar dete ho. Ek chalaak system dekhta hai ki aapne jo type kiya uska aakhir (`abab`) pehle se
> password ki **shuruaat** hai, isliye sab dobara type karne ki jagah aap wahin se aage badhte ho. Prefix function
> har position ke liye theek yahi rakhta hai ki "shuruaat ka kitna hissa pehle se ho chuka hai".

```mermaid
flowchart TD
    A["j = 0 (match hue pattern chars)"] --> B["har text char t[i] ke liye"]
    B --> C{"j 0 se bada AUR<br/>t[i] != p[j] ?"}
    C -- Haan --> D["j = pi[j−1]<br/>(peeche hato, border rakho)"] --> C
    C -- Nahi --> E{"t[i] == p[j] ?"}
    E -- Haan --> F["j++"]
    E -- Nahi --> G
    F --> G{"j == m ?"}
    G -- Haan --> H["match i par khatam<br/>j = pi[j−1]"] --> B
    G -- Nahi --> B
```

**Knuth–Morris–Pratt:** O(n + m). Text pointer kabhi peeche nahi jaata.

<a id="the-prefix-function"></a>
### Prefix function

> **π[i]** = p[0..i] ka sabse lamba **proper** prefix jo p[0..i] ka **suffix** bhi hai, uski length.

```
p  = a  b  a  b  a  c  a
i  = 0  1  2  3  4  5  6
π  = 0  0  1  2  3  0  1

π[4] = 3: "ababa" — prefix "aba" == suffix "aba"
π[5] = 0: "ababac" — koi prefix 'c' par khatam nahi hota
```

<a id="why-it-helps"></a>
### Ye kyun madad karta hai

Maano j characters match hue aur phir t[i] ≠ p[j]. Hum jaante hain text ke aakhri j characters p[0..j−1] ke barabar hain.
p ka sabse lamba prefix jo us block ka suffix bhi hai uski length π[j−1] hai, isliye hum **aise aage badh sakte hain jaise π[j−1]
characters match hue the**, text dobara padhe bina:

```
text:     a b a b a b a c a
pattern:  a b a b a c a
                    ✗ (b ≠ c) "ababa" match karne ke baad (j = 5)
π[4] = 3 → "aba" ko matched rakho:
text:     a b a b a b a c a
pattern:      a b a b a c a     ← 2 se khiskaaya, usi text position par compare jaari
```

<a id="computing-π-the-pattern-matched-against-itself"></a>
### π nikaalna (pattern ko khud se match karke)

```c
pi[0] = 0; k = 0;
for (i = 1; i < m; i++) {
    while (k > 0 && p[i] != p[k]) k = pi[k - 1];   // chhote border par wapas jao
    if (p[i] == p[k]) k++;
    pi[i] = k;
}
```

**O(m) kyun:** k har iteration mein zyada se zyada 1 badhta hai, aur har fallback use ghatata hai. Isliye kul
fallbacks ≤ m. Search loop n par wahi tark hai.

<a id="uses-of-the-prefix-function-beyond-search"></a>
### Search ke alawa prefix function ke upyog

| Sawaal | Jawab |
|----------|--------|
| t mein p ki saari ghatnaayein | `p + '#' + t` par π chalao; har position jahan π = m ek match hai |
| s ka sabse chhota period | n − π[n−1]; s dohraav se bana hai agar aur sirf agar n % (n − π[n−1]) == 0 (Problem 35) |
| aage characters jodkar sabse chhota palindrome | `s + '#' + reverse(s)` ka π |
| har prefix ki ghatnaon ki ginti | π links ke saath counts jodo |

---

## 20. Rabin–Karp

📄 Udaharan: `examples/16_rabin_karp.c`

> 🏠 **Asli zindagi ka udaharan:** do lambe documents ek jaise hain ya nahi, ye pehle unke page
> counts aur word counts compare karke check karna (ek jaldi "fingerprint"). Sirf fingerprints match hon tabhi dono ko shabd-dar-shabd padhte ho.
> Alag documents ka fingerprint same *ho sakta hai* (collision), isliye aakhri shabd-dar-shabd check kabhi nahi chhoda jaata.

```mermaid
flowchart TD
    A["pattern ka hash<br/>pehli window ka hash"] --> B{"hashes barabar?"}
    B -- Haan --> C{"characters barabar?<br/>(memcmp)"}
    C -- Haan --> D["match darj karo"]
    C -- Nahi --> E["collision: nazarandaaz"]
    B -- Nahi --> F
    D --> F["roll: left char hatao,<br/>agla char jodo, O(1)"]
    E --> F
    F --> G{"aur windows?"}
    G -- Haan --> B
    G -- Nahi --> H["ho gaya"]
```

String ko base B mein ek number maano, ek bade prime M ke modulo:

```
h(s[0..m−1]) = s[0]·B^(m−1) + s[1]·B^(m−2) + … + s[m−1]     (mod M)
```

**Rolling:** window ko ek step khiskane ke liye, O(1) mein:

```
h_new = (h_old − s[i]·B^(m−1)) · B + s[i+m]        (mod M)
```

Hashes compare karo, aur **sirf jab woh barabar hon** asli characters compare karo. Alag strings ka
hash same ho sakta hai (ek **collision**).

- Apekshit time O(n + m). Worst case O(n·m) hai agar har window collide kare, jo acche M ke saath bahut kam sambhav hai.
- B alphabet se bada chuno (131, 257), aur 10⁹ ke aas-paas ek prime M (Phase 2 ke modular arithmetic se).
  Extra suraksha ke liye **do alag moduli** use karo (double hash).
- Ghataav par dhyaan do: % lene se pehle M jodo taaki value kabhi negative na ho.

**Rabin–Karp KMP ko kahan harata hai:** **bahut saari** substrings compare karna, jaise "kya ye length-L substring dohraayi gayi?" (Problem 36),
"sabse lambi dohraayi substring" (L par binary search ke saath), aur barabar lengths wala multi-pattern search.

---

## 21. Z-algorithm

📄 Udaharan: `examples/17_z_algorithm.c`

> **Z[i]** = i se shuru hone wali sabse lambi substring ki length jo s ke **prefix** se match kare.

```
s = a a b x a a b
Z = - 1 0 0 3 1 0
```

Algorithm prefix se match karne wali sabse daayi window [l, r) rakhta hai. Uske andar i ke liye, Z[i] ≥ min(r − i, Z[i − l])
muft milta hai (woh hissa prefix ka pratibimb hai). Phir woh seedhe comparison se badhta hai. r sirf right jaata hai, isliye kul **O(n)** hai.

**Search:** `p + sep + t` par Z nikaalo, jahan sep aisa character hai jo kisi bhi string mein nahi. Z[i] ≥ m wala har i ek match hai.

KMP ka π aur Z barabar jaankari rakhte hain. Jo zyada swaabhaavik lage woh chuno: "position i par prefix match" wale sawaalon ke liye
Z par sochna aksar aasaan hota hai.

| | Seedha | KMP | Rabin–Karp | Z |
|---|---|---|---|---|
| Time | O(nm) | O(n+m) | O(n+m) apekshit | O(n+m) |
| Extra space | O(1) | O(m) | O(1) | O(n+m) |
| Deterministic | ✅ | ✅ | ❌ (collisions) | ✅ |
| Kiske liye best | chhote inputs | ek pattern, streaming text | bahut substrings / bahut patterns | prefix-match sawaal |

---

<a id="22-choosing-a-technique"></a>
## 22. Technique chunna

```mermaid
flowchart TD
    S["array / string problem"] --> Q1{"bahut range-sum<br/>queries ya updates?"}
    Q1 -- "queries" --> PS["prefix sums"]
    Q1 -- "updates" --> DA["difference array"]
    Q1 -- Nahi --> Q2{"lagaatar<br/>subarray / substring?"}
    Q2 -- Haan --> Q3{"size fixed (k)?"}
    Q3 -- Haan --> FW["fixed sliding window<br/>(max/min ke liye deque)"]
    Q3 -- Nahi --> Q4{"max sum ya product?"}
    Q4 -- Haan --> KD["Kadane"]
    Q4 -- Nahi --> VW["variable sliding window<br/>(agar shart monotone hai)"]
    Q2 -- Nahi --> Q5{"sorted, ya sort kar sakte ho?<br/>jodiyan ya triplets?"}
    Q5 -- Haan --> TP["two pointers"]
    Q5 -- Nahi --> Q6{"text mein pattern search?"}
    Q6 -- Haan --> KMP["KMP / Z / Rabin–Karp"]
    Q6 -- Nahi --> Q7{"intervals?"}
    Q7 -- Haan --> SI["start se sort, phir merge"]
    Q7 -- Nahi --> BF["brute force likho,<br/>dohraya kaam dhoondho"]
```

| Agar problem kehti hai... | Socho... |
|------------------------|----------|
| "range ka jod", bahut queries | prefix sums |
| "range mein jodo", bahut updates | difference array |
| sorted array + "jod wali pair/triplet" | two pointers |
| "elements ko in place hatao/hilao" | read/write pointers |
| "size k ka subarray/substring" | fixed sliding window |
| "sabse lamba/chhota subarray jismein…" (monotone shart) | variable sliding window |
| "har window ka max/min" | monotonic deque |
| "maximum subarray sum/product" | Kadane |
| "0, 1 aur 2" / "kisi value ke aas-paas partition" | Dutch National Flag |
| "n/2 (n/3) se zyada baar aata hai" | Boyer–Moore vote |
| "intervals", "meetings", "overlaps" | start se sort (+ difference array) |
| "text mein pattern dhoondho" | KMP / Z (ya Rabin–Karp) |
| "palindromic substring" | centre ke aas-paas phailao |
| "anagram", "permutation of" | frequency array (+ window) |

---

## 23. Phase 3 checklist

- [ ] Samjhao array mein insert/delete O(n) kyun hai, aur sahi disha mein shift karo
- [ ] 1D aur 2D prefix sums banao, inclusion–exclusion formula samet
- [ ] Difference array se range updates lagao
- [ ] Saabit karo ki sorted array par two pointers kabhi koi jodi nahi chhodte
- [ ] Kram rakhte hue in place filter karne ke liye read/write pointers use karo
- [ ] Dono sliding-window templates likho, aur samjhao woh O(n) kyun hain aur kab fail hote hain (negative numbers)
- [ ] Monotonic deque se window maximum implement karo
- [ ] Indices ke saath Kadane ka algorithm likho, circular aur product roop bhi
- [ ] Dutch National Flag aur Boyer–Moore majority vote implement karo
- [ ] qsort se intervals merge karo
- [ ] Matrix ko rotate, transpose aur spiral-walk karo
- [ ] `count[(unsigned char)c]` se characters gino
- [ ] Centres ke aas-paas phailakar sabse lambi palindromic substring dhoondho
- [ ] `aabaaab` jaise pattern ke liye KMP prefix function haath se nikaalo, aur KMP yaad se code karo
- [ ] Sahi rolling update aur collision check ke saath Rabin–Karp implement karo
- [ ] Z arrays nikaalo aur unhe search ke liye use karo
- [ ] `problems/PROBLEMS.md` ke 39 mein se kam se kam 30 problems hal karo

**Aage:** Phase 4 — Recursion aur Backtracking.
