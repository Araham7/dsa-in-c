# Phase 11 — Greedy & Divide and Conquer

> **Is phase ka lakshya:** do bade **algorithm design paradigms** mein maahir bano.
> **Greedy:** har kadam par locally best choice karo aur kabhi peeche mat dekho. Yeh saral aur tez hai, par sahi
> **sirf** tab hai jab tum ise saabit kar sako. **Divide and conquer:** problem ko baanto, hisson ko recursively hal karo,
> results ko jodo. Tum greedy choices ko *saabit* karna seekhoge (exchange argument), dekhna ki greedy kab fail hota hai, aur
> **master theorem** se recursive algorithms analyse karna. Raaste mein: Huffman coding, interval scheduling, closest pair,
> Karatsuba, Strassen, median of medians aur fast exponentiation.
>
> **Andaazit samay:** 1.5–2 hafte
>
> **Zaroori pehle:** Phase 4 (recursion), Phase 5 (sorting, binary search, merge sort), Phase 9 (heaps), Phase 10 (DSU, MST).

---

<a id="how-to-use-this-folder"></a>
## Is folder ko kaise use karein

```
phase-11-greedy-divide-conquer/
├── README.md            <- theory (ye file), Mermaid diagrams ke saath
├── examples/            <- 17 example programs
├── problems/
│   └── PROBLEMS.md      <- hints ke saath 38 problems
├── solutions/           <- 38 solutions + heap.h, dsu.h, rnd.h, sab brute force se jaanche gaye
└── Makefile             <- make / make test / make clean
```

Is phase ka har greedy solution chhote random inputs par ek **exhaustive search** se jaancha gaya hai.
Is phase ki sabse zaroori aadat yahi hai: **greedy idea tab tak doshi hai jab tak begunah saabit na ho.**

---

<a id="table-of-contents"></a>
## Vishay suchi

**Part A — Greedy**
1. [Greedy algorithm kya hai?](#1-what-is-greedy)
2. [Greedy kab kaam karta hai?](#2-when-does-greedy-work)
3. [Greedy choice saabit karna](#3-proving-greedy)
4. [Coin change: greedy fail ho sakta hai](#4-coin-change)
5. [Activity selection](#5-activity-selection)
6. [Interval patterns](#6-interval-patterns)
7. [Fractional vs 0/1 knapsack](#7-knapsack)
8. [Scheduling](#8-scheduling)
9. [Huffman coding](#9-huffman-coding)
10. ["Sabse door pahunch" greedy](#10-farthest-reach)
11. [Sorting, heaps aur two pointers ke saath greedy](#11-greedy-toolbox)
12. [Greedy ya DP?](#12-greedy-or-dp)

**Part B — Divide and conquer**

13. [Teen kadam](#13-three-steps)
14. [Recurrences aur master theorem](#14-master-theorem)
15. [Fast exponentiation](#15-fast-exponentiation)
16. [Closest pair of points](#16-closest-pair)
17. [Karatsuba aur Strassen](#17-karatsuba-and-strassen)
18. [Median of medians](#18-median-of-medians)
19. [Skyline aur majority](#19-skyline-and-majority)
20. [D&C jo tum pehle se jaante ho](#20-dc-you-already-know)
21. [Saaraansh aur aam bugs](#21-summary-and-common-bugs)
22. [Phase 11 checklist](#22-phase-11-checklist)

---

# Part A — Greedy

<a id="1-what-is-greedy"></a>
## 1. Greedy kya hai?

> **Greedy algorithm** kadam dar kadam solution banata hai. Har kadam par woh choice leta hai jo **abhi best** lagti hai
> aur **kabhi apna mann nahi badalta**.

> 🏠 **Asli zindagi ka udaharan:** dukaandaar chhutta deta hai. ₹2888 ke liye woh 2000, 500, 200, 100, 50, 20, 10, 5, 2, 1 deta hai:
> hamesha sabse bada note jo abhi bhi fit ho. Na aage ki planning, na note wapas lena.

```mermaid
flowchart TD
    S["khaali solution se shuru"] --> C{"choices bachi?"}
    C -- Nahi --> D["ho gaya"]
    C -- Haan --> B["ABHI best lagne wali choice chuno<br/>(kisi niyam se: sabse chhota, sabse pehla, sabse sasta...)"]
    B --> F{"ab bhi feasible?"}
    F -- Haan --> A["jodo - hamesha ke liye"]
    F -- Nahi --> X["chhodo - hamesha ke liye"]
    A --> C
    X --> C
```

Greedy algorithm aam taur par **sort + ek pass** (O(n log n)) ya **heap + ek pass** hota hai. Yeh tez aur chhota hai,
aur yeh **aksar galat** hota hai.

---

<a id="2-when-does-greedy-work"></a>
## 2. Greedy kab kaam karta hai?

Greedy sahi hai jab problem mein yeh dono hon:

| Property | Matlab |
|----------|---------|
| **Greedy-choice property** | koi optimal solution greedy choice se **shuru hota hai** |
| **Optimal substructure** | woh choice karne ke baad, jo bachta hai woh usi problem ki chhoti copy hai, aur use optimally hal karna kaam poora karta hai |

Agar sirf optimal substructure ho, to aam taur par **dynamic programming** (Phase 12) chahiye. DP saari choices try karta hai;
greedy ek par tik jaata hai.

---

<a id="3-proving-greedy"></a>
## 3. Greedy saabit karna

<a id="the-exchange-argument-the-most-used-proof"></a>
### Exchange argument (sabse zyada use hone wala proof)

```mermaid
flowchart LR
    O["KOI BHI optimal solution OPT lo"] --> D{"kya OPT greedy ki<br/>pehli choice se sahmat hai?"}
    D -- Haan --> R["baaki par recurse"]
    D -- Nahi --> S["OPT ki choice ko greedy ki choice se SWAP karo"]
    S --> N["dikhao ki result ab bhi valid hai<br/>aur bura nahi"]
    N --> R
```

Udaharan ke liye, activity selection mein, OPT ki pehli activity ko us activity se swap karo jo **sabse pehle khatam** hoti hai. Woh baad mein nahi khatam hoti,
isliye woh OPT ki rakhi kisi cheez se takra nahi sakti. Count same rehta hai.

<a id="greedy-stays-ahead"></a>
### "Greedy aage rehta hai"

Induction se dikhao ki har kadam ke baad, greedy ka aadha solution kisi bhi doosre algorithm ke barabar kadamon ke baad wale
solution jitna achha hai. Udaharan: k picks ke baad, greedy ki k-th activity OPT ki k-th se baad mein khatam nahi hoti.

<a id="the-practical-check"></a>
### Vyavhaarik jaanch

Ek **brute force** likho (saare subsets ya saare kram try karo) aur hazaaron chhote random inputs par compare karo.
Yahan har solution yahi karta hai. Example 02 dikhata hai ki "earliest start" aur "shortest first" theek lagte hain par
saikdon random cases mein fail hote hain.

---

## 4. Coin change

📄 Udaharan: `examples/01_coin_change_greedy.c`

| Coins | Amount | Greedy | Best |
|-------|--------|--------|------|
| Indian ₹ {1,2,5,10,20,50,100,200,500,2000} | koi bhi | optimal (0..3000 jaancha) | same |
| {1, 3, 4} | 6 | 4+1+1 = **3 coins** | 3+3 = **2 coins** |

Aise coin systems jahan greedy hamesha optimal ho **canonical** kehlaate hain. Asli currencies canonical hone ke liye banayi jaati hain.
Kisi bhi coin set ke liye tumhe DP chahiye (Phase 12).

> ⚠️ **Seekh:** wahi algorithm ek input parivaar ke liye sahi aur doosre ke liye galat ho sakta hai.
> Greedy idea par sirf isliye bharosa mat karo kyunki woh sawaal ke udaharan par chal gaya.

---

## 5. Activity selection

📄 Udaharan: `examples/02_activity_selection.c`

Problem: activities `[start, end)`. Overlap na karne wali **maximum sankhya** chuno.

**Greedy: END time se sort karo, aur har woh activity lo jo pichhli li gayi activity ke khatam hone ke baad shuru ho.**

```
time   0    2    4    6    8    10   12   14
A      [=======)                               ends 4  ✓ take
B           [====)                             ends 5  ✗ overlaps A
C         [===========)                        ends 6  ✗
D                  [===)                       ends 7  ✓ take (starts 5 ≥ 4)
E                          [=======)           ends 11 ✓ take
```

| Niyam | Optimal? | Counter-example idea |
|------|----------|----------------------|
| sabse pehle **end** | ✅ | (koi nahi, yeh saabit hai) |
| sabse pehle start | ❌ | ek lambi activity jo pehle shuru ho kai chhoti ko rok deti hai |
| sabse chhoti pehle | ❌ | ek chhoti activity jo do compatible lambi se overlap kare |
| sabse kam conflicts | ❌ | chaalaak constructions maujood hain |

> 🏠 **Asli zindagi ka udaharan:** ek seminar hall mein maximum talks fit karna.

---

## 6. Interval patterns

📄 Udaharan: `examples/04_interval_patterns.c`

| Sawaal | Kisse sort karo | Sweep |
|----------|---------|-------|
| overlapping intervals **merge** karo | start | aakhri merged interval badhao ya naya shuru karo |
| sabse kam **removals** taaki koi overlap na kare | end | n − (activity selection) |
| har interval ko bhedne wale sabse kam **points** | end | har aise interval ke end par point rakho jo abhi bheda nahi gaya |
| saari meetings ke liye sabse kam **rooms** | starts aur ends alag-alag | start par +1, end par −1; jawab maximum count hai |
| naya interval **insert** karo | (pehle se sorted) | pehle wale copy, overlaps merge, baad wale copy |

```mermaid
flowchart TD
    Q{"interval sawaal"} -- "overlapping jodo" --> M["START se sort, merge"]
    Q -- "rakho / bhedo / hatao" --> E["END se sort, greedy"]
    Q -- "ek saath kitne" --> W["events: +1 start, -1 end<br/>sort, running max"]
```

> ⚠️ Tay karo ki `[1, 3]` aur `[3, 5]` overlap karte hain ya nahi. Closed intervals ke liye woh point 3 share karte hain. Meetings
> `[s, e)` ke liye, 10:00 par khatam hone wali room ko 10:00 par shuru hone wali ke liye khaali karti hai. Zyadatar interval bugs `<` vs `<=` hote hain.

> 🏠 **Asli zindagi ka udaharan:** college ko kitne lecture halls chahiye (rooms); doctor ke booked slots merge karna (merge);
> sabse kam security guards rakhna taaki har shift mein ek ho (stabbing points).

---

## 7. Knapsack

📄 Udaharan: `examples/03_fractional_knapsack.c`

Capacity W ka ek bag aur (weight, value) wale items:

| Variant | Kya item ka hissa le sakte ho? | Algorithm |
|---------|------------------------|-----------|
| **fractional** (chawal, cheeni, sone ki dhool) | haan | value/weight se **greedy**, aakhri item fractionally |
| **0/1** (laptop, camera) | nahi | **DP** (Phase 12). Greedy fail: W=50, items (10,60), (20,100), (30,120) → greedy 160, best 220 |

> 💡 Ratios `v1/w1` aur `v2/w2` ko integers se compare karo: `v1 * w2` vs `v2 * w1`. Koi floating-point rounding nahi.

---

## 8. Scheduling

📄 Udaharan: `examples/07_scheduling_exchange.c`, `examples/05_job_sequencing.c`

| Lakshya (ek machine) | Greedy niyam | Kyun (exchange argument) |
|--------------------|-------------|-------------------------|
| **kul / average completion time** minimise karo | **shortest job first** | lambe job ko chhote se aage swap karne se chhote ko intezaar karna padta hai |
| **maximum lateness** minimise karo | **earliest deadline first** (lambaai nazarandaaz!) | galat kram wali jodi ko swap karne se sabse buri lateness kabhi nahi badhti |
| deadlines wale unit jobs, **profit** maximise karo | sabse zyada profit pehle, deadline se ≤ **aakhri khaali slot** mein | tight deadlines wale jobs ke liye shuru ke slots rakho |
| deadlines se pehle kiye jobs ki sankhya maximise karo (lambaai alag) | deadline se, **max-heap** ke saath; late ho to sabse lamba chhodo | problem 14 |

> 🏠 **Asli zindagi ka udaharan:** photocopy ki dukaan. Pehle 300-page thesis karne se har customer kul 1217 minute intezaar karta hai;
> pehle chhote jobs karne se yeh 320 hota hai (example 07).

**Union-find ke saath job sequencing:** "d se ≤ aakhri khaali slot" dhoondhne ke liye, `parent[t]` ko t se ≤ aakhri khaali slot ki taraf point karne do.
Slot t use karna use t−1 se jodta hai. Yeh peeche scan karne ke bajaye har job lagbhag O(1) hai (example 05).

---

## 9. Huffman coding

📄 Udaharan: `examples/06_huffman_coding.c`

**Lakshya:** har symbol ke liye binary code, jahan zyada aane wale symbols ko **chhote** codes milein, aur **koi code doosre ka
prefix na ho**. Tab bit stream bina separators ke decode ho sakti hai.

**Greedy:** baar-baar **do sabse kam aane wale** nodes merge karo (min-heap use karke).

```mermaid
flowchart TD
    R["35"] -->|0| X["15"]
    R -->|1| A["a: 20"]
    X -->|0| Y["7"]
    X -->|1| B["b: 8"]
    Y -->|0| C["c: 3"]
    Y -->|1| D["d: 4"]
```

Codes edges se padhe jaate hain: a = `1`, b = `01`, d = `001`, c = `000`.

- Kul encoded bits = saare **internal** nodes ke weights ka jod (merge costs). Example 06 ise assert karta hai.
- Example 06 35-character message ko **113 bits** mein encode karta hai, fixed 8-bit code ke 280 bits ke mukaable.
- Wahi "do sabse chhote merge karo" greedy **"minimum keemat par ropes jodo"** aur **sorted files ka optimal merge** hal karta hai.

> 🏠 **Asli zindagi ka udaharan:** ZIP/gzip, PNG, JPEG aur MP3 sab Huffman coding ko ek stage ki tarah use karte hain. Morse code bhi wahi idea follow karta hai:
> E (sabse aam letter) ek single dot hai.

---

<a id="10-farthest-reach"></a>
## 10. Sabse door pahunch

📄 Udaharan: `examples/08_jump_game_reach.c`

Kuch greedy algorithms bas track karte hain ki **tum kitni door ja sakte ho**:

| Problem | Greedy state |
|---------|--------------|
| jump game: kya tum aakhir tak pahunch sakte ho? | har i ≤ reach ke liye `reach = max(reach, i + a[i])` |
| sabse kam jumps | bina queue ke levels se BFS: k jumps se pahunchne laayak indices ki window [l, r] |
| gas station circuit | agar tank i par negative ho jaaye, i se pehle koi start kaam nahi karta, isliye i+1 se shuru karo |
| [0, T] cover karne ke liye sabse kam taps / video clips | start se sort, har baar sabse door end tak badhao |
| refuelling stops (problem 22) | stations paar karo, unhe max-heap mein yaad rakho, aur sirf zaroorat par **sabse bade** se refuel karo |

> 🏠 **Asli zindagi ka udaharan:** truck driver tay karta hai kaunse petrol pumps par ruke. Jitna ho sake door chalo,
> aur jab rukna hi pade, kaash tumne paar kiye sabse bade pump par bhara hota.

---

## 11. Greedy toolbox

| Tool | Aam greedy |
|------|----------------|
| ek key se **sort** | intervals, scheduling, assign cookies, boats |
| custom **comparator** | "digits se sabse bada number": a, b ko concatenations `ab` aur `ba` compare karke kram do |
| **heap** | hamesha agla sabse urgent / sasta / zyada aane wala process karo (Huffman, task scheduler, IPO) |
| sort ke baad **two pointers** | sabse bhaari ko sabse halke se jodo (boats), sabse chhote ko sabse chhote se milao (cookies) |
| **monotonic stack** | deletions ke baad lexicographically sabse chhota result (remove k digits, remove duplicate letters) |
| **counting** | string ko aise sajao ki koi do padosi match na karein: sabse zyada aane wala letter pehle rakho |

---

<a id="12-greedy-or-dp"></a>
## 12. Greedy ya DP?

```mermaid
flowchart TD
    P["optimisation problem"] --> Q{"kya koi natural 'best first' niyam hai?"}
    Q -- Nahi --> DP["DP try karo (Phase 12)"]
    Q -- Haan --> E{"kya tum ise saabit kar sakte ho?<br/>(exchange argument)"}
    E -- Haan --> G["GREEDY: sort/heap + ek pass"]
    E -- "pakka nahi" --> B["brute force likho,<br/>random inputs par compare karo"]
    B -- "hamesha match karta hai" --> G
    B -- "counter-example mila" --> DP
```

| Problem | Greedy? |
|---------|---------|
| fractional knapsack / 0-1 knapsack | ✅ / ❌ (DP) |
| activity selection / weighted activity selection (har ek ki value hai) | ✅ / ❌ (DP) |
| coin change, canonical / koi bhi coins | ✅ / ❌ (DP) |
| MST (Kruskal, Prim), Dijkstra | ✅ (dono greedy hain!) |
| negative edges ke saath shortest path | ❌ (Bellman-Ford DP jaisa hai) |
| longest increasing subsequence | ❌ (DP, ya patience sorting) |

---

# Part B — Divide and conquer

<a id="13-three-steps"></a>
## 13. Teen kadam

📄 Udaharan: `examples/09_dc_max_subarray.c`

```mermaid
flowchart TD
    P["size n ki problem"] --> D["DIVIDE<br/>size n/b ke a subproblems mein"]
    D --> C1["CONQUER<br/>har ek ko recursively hal karo"]
    D --> C2["..."]
    C1 --> M["COMBINE<br/>sub-answers ko f(n) time mein"]
    C2 --> M
    M --> A["jawab"]
```

| Algorithm | Divide | Combine |
|-----------|--------|---------|
| merge sort | beech mein todo | **merge**: O(n) |
| quick sort | **partition**: O(n) | kuch nahi |
| binary search | beech ko dekho, ek aadha rakho | kuch nahi |
| max subarray | beech mein todo | beech ko **paar karta** best jawab |
| closest pair | x se todo | line ke paas ki **strip** check karo |
| Karatsuba | digits todo | 3 products plus additions |

> 🏠 **Asli zindagi ka udaharan:** stadium ki bheed ginna. 4 supervisors mein se har ek ko stands ka ek chauthai do; har ek apna
> section leaders mein baant-ta hai, aur aage; phir wapas upar aate waqt counts jode jaate hain.

**Trick: extra jaankari return karo.** Agar har aadha (sum, best prefix, best suffix, best) return kare, to max-subarray combine
O(1) ban jaata hai aur poora algorithm O(n). Theek yahi segment-tree nodes rakhte hain (Phase 9, problem 36).

---

## 14. Master theorem

📄 Udaharan: `examples/15_master_theorem.c`

**T(n) = a·T(n/b) + O(n^d)** ke liye:

```mermaid
flowchart TD
    T["T(n) = a T(n/b) + n^d"] --> C{"a ko b^d se compare karo"}
    C -- "a < b^d" --> R1["Theta(n^d)<br/>top level haavi"]
    C -- "a = b^d" --> R2["Theta(n^d log n)<br/>har level barabar"]
    C -- "a > b^d" --> R3["Theta(n^(log_b a))<br/>leaves haavi"]
```

| Algorithm | a, b, d | Result |
|-----------|---------|--------|
| binary search | 1, 2, 0 | Θ(log n) |
| merge sort | 2, 2, 1 | Θ(n log n) |
| D&C max subarray (simple combine) | 2, 2, 1 | Θ(n log n) |
| D&C max subarray (4-value combine) | 2, 2, 0 | Θ(n) |
| Karatsuba | 3, 2, 1 | Θ(n^1.585) |
| Strassen | 7, 2, 2 | Θ(n^2.807) |
| naive block matrix multiply | 8, 2, 2 | Θ(n³) |

**Recursion-tree intuition:** level k mein aᵏ subproblems hain, har ek size n/bᵏ, (n/bᵏ)^d kaam karta hua. Isliye har level ka kaam
geometrically badhta hai, same rehta hai, ya ghatta hai, jo teen cases deta hai.

Saral roop se **cover nahi**: asamaan splits jaise median of medians, T(n) = T(n/5) + T(7n/10) + n. Wahan recursion
tree use karo: fractions jud kar 9/10 < 1 hote hain, isliye har level ghatta hai aur kul O(n) hai.

---

## 15. Fast exponentiation

📄 Udaharan: `examples/10_fast_power.c`

```c
u64 power(u64 x, u64 n, u64 m) {        // O(log n)
    u64 r = 1 % m; x %= m;
    while (n) { if (n & 1) r = r * x % m; x = x * x % m; n >>= 1; }
    return r;
}
```

- Recursive roop: `xⁿ = (x^(n/2))²` (n odd ho to x se guna). **Ek** recursive call karo aur use dobara use karo.
  Do calls O(n) wapas le aayengi.
- **Matrix exponentiation:** koi bhi linear recurrence (Fibonacci, tribonacci, lambai k ke paths ginna) matrix power ban jaata hai.
  Example 10 lagbhag 60 matrix multiplications mein F(10¹⁸) mod 10⁹+7 nikaalta hai.
- `uint64_t` mein guna karne se pehle dono factors 2³² se neeche rakho, warna product overflow hota hai.

> 🏠 **Asli zindagi ka udaharan:** jab bhi tum `https://` page kholte ho, RSA encryption mod n bahut badi powers nikaalta hai.

---

## 16. Closest pair

📄 Udaharan: `examples/11_closest_pair.c`

1. x se sort karo aur median x par todo.
2. d = left aur right ki sabse paas ki dooriyon mein se chhoti.
3. Sirf dividing line se d ke andar ke points (**strip**) behtar kar sakte hain. y se sorted, har strip point ko
   sirf un padosiyon se compare karna hai jinka y d ke andar ho (zyada se zyada lagbhag 7, packing argument).

Recursion ke dauraan y se merge karna (jaise merge sort karta hai) ise **O(n log n)** rakhta hai. Squared distances
`long long` mein compare karo, taaki na `sqrt` chahiye na floating point.

> 🏠 **Asli zindagi ka udaharan:** air-traffic control ki chetaavani jab do planes bahut paas hon; games mein collision checks.

---

<a id="17-karatsuba-and-strassen"></a>
## 17. Karatsuba aur Strassen

📄 Udaharan: `examples/12_karatsuba.c`, `examples/13_strassen.c`

Vishay: **kam recursive calls saste combine se behtar hain.**

**Karatsuba** (bade-number ka guna). x = a·B + b aur y = c·B + d ke saath:

```
ac,   bd,   (a+b)(c+d) − ac − bd = ad + bc      ← 3 multiplications instead of 4
T(n) = 3T(n/2) + O(n) = O(n^1.585)
```

**Strassen** (matrices): 8 ki jagah 7 block products, O(n^2.807) dete hue.

Dono ek cutoff (yahan 32) ke neeche saral tareeke par switch karte hain, kyunki chhote inputs ke liye recursion overhead haavi hota hai.

> 🏠 **Asli zindagi ka udaharan:** big-integer libraries (Python ka `int`, GMP) kuch sau digits wale numbers ke liye Karatsuba use karti hain,
> aur usse upar aur bhi tez FFT-based tareeke.

---

## 18. Median of medians

📄 Udaharan: `examples/14_median_of_medians.c`

Quickselect **average** par O(n) hai. O(n) ki **guarantee** ke liye, aisa pivot chuno jo saabit roop se beech ke paas ho:

1. 5 ke groups mein todo aur har group ka median lo.
2. Un medians ka median **recursively** pivot ki tarah lo.
3. Three-way partition karo aur **ek** taraf recurse karo.

Pivot ke har taraf kam se kam ~3n/10 elements hain, isliye T(n) ≤ T(n/5) + T(7n/10) + O(n) = **O(n)**.

---

<a id="19-skyline-and-majority"></a>
## 19. Skyline aur majority

📄 Udaharan: `examples/16_skyline.c`, `examples/17_majority_vote.c`

- **Skyline:** har aadhe ki outline nikaalo, phir do outlines ko do sorted lists ki tarah **merge** karo,
  max(h₁, h₂) rakhte hue. O(n log n).
- **Majority element** (n/2 se zyada occurrences):
  - D&C: poore ka majority kam se kam ek aadhe ka majority hona chahiye.
  - **Boyer-Moore voting**: alag elements ki jodiyan cancel hoti hain; O(n) time, O(1) memory.
    Hamesha doosre pass se **verify** karo, kyunki ho sakta hai koi majority ho hi na.

> 🏠 **Asli zindagi ka udaharan:** aircraft aur spacecraft mein triple-redundant sensors woh value lete hain jis par 3 mein se kam se kam 2 sahmat hon.
> Yeh majority voting hai.

---

<a id="20-dc-you-already-know"></a>
## 20. D&C jo tum pehle se jaante ho

| Phase | Algorithm | Divide and conquer? |
|-------|-----------|---------------------|
| 5 | binary search, merge sort, quick sort, quickselect | haan |
| 5 | counting inversions (merge sort ke andar) | haan |
| 9 | segment tree build/query | haan, index ranges par |
| 9 | tree recursion (height, diameter) | haan, left aur right subtrees |
| 11 | Part B mein sab kuch | haan |
| 12 | dynamic programming | D&C **plus memory**, jab subproblems overlap karein |

> 💡 **D&C vs DP:** agar subproblems **independent** hain (array ke do halves), D&C use karo. Agar same subproblem
> baar-baar aata hai (fib(n−1) aur fib(n−2) dono ko fib(n−3) chahiye), saada D&C exponential hai. Jawab rakho.
> Yahi DP hai.

---

<a id="21-summary-and-common-bugs"></a>
## 21. Saaraansh aur aam bugs

| Technique | Aam keemat | Mukhya idea |
|-----------|-------------|----------|
| greedy (sort + pass) | O(n log n) | ek saabit "best first" niyam |
| greedy (heap) | O(n log n) | hamesha best current option process karo |
| interval sweep | O(n log n) | start (merge) ya end (select) se sort |
| Huffman | O(n log n) | do sabse chhote merge karo |
| O(n) combine wala D&C | O(n log n) | merge sort pattern |
| fast power | O(log n) | square aur multiply |
| Karatsuba / Strassen | n^1.585 / n^2.807 | kam subproblems |
| median of medians | O(n) worst case | guaranteed achha pivot |

| Bug | Sudhaar |
|-----|-----|
| "udaharan par chal gaya" greedy | random chhote inputs par brute force se compare karo |
| galat key se intervals sort karna | merge: start; select/stab/remove: end |
| chhoote intervals ke liye `<` vs `<=` | pehle closed vs half-open tay karo |
| floats se ratios compare karna | `long long` mein cross-multiply karo |
| comparator `return a - b` overflow | `(a > b) - (a < b)` |
| fast power khud ko do baar call karta hai | half ek baar nikaalo, phir square karo |
| `x * x % m` mein overflow | x < 2³² rakho, ya `__int128` use karo |
| D&C base case gayab ya galat (n = 1 vs n = 2) | sizes 0, 1, 2, 3 explicitly test karo |
| bina memory ke overlapping subproblems par recurse karna | yeh DP hai (Phase 12) |
| Boyer-Moore result verify nahi kiya | hamesha doosra counting pass karo |

---

## 22. Phase 11 checklist

- [ ] Greedy-choice property aur optimal substructure samjhao
- [ ] Exchange argument se greedy choice saabit karo, aur ek ko brute force ke khilaaf test karo
- [ ] Ek aisa coin system dikhao jahan greedy change fail ho
- [ ] Activity selection, aur 4 interval patterns (merge, remove, stab, rooms)
- [ ] Fractional knapsack, aur samjhao 0/1 ko DP kyun chahiye
- [ ] Scheduling: SPT, EDF, DSU ke saath job sequencing
- [ ] Huffman codes banao; encode aur decode karo
- [ ] Farthest-reach greedy (jump game, gas station, refuelling)
- [ ] D&C: teen kadam; D&C max subarray, aur 4-value combine ise O(n) kaise banata hai
- [ ] Master theorem se recurrences hal karo (teeno cases)
- [ ] Fast exponentiation aur matrix exponentiation
- [ ] Closest pair, Karatsuba, Strassen, median of medians, skyline, majority vote
- [ ] `problems/PROBLEMS.md` ke 38 mein se kam se kam 30 problems hal karo

**Aage:** Phase 12 — Dynamic programming.
