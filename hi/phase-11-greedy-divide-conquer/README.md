# Phase 11 — Greedy & Divide and Conquer

> **इस phase का लक्ष्य:** दो बड़े **algorithm design paradigms** में माहिर बनें।
> **Greedy:** हर कदम पर locally best choice करें और कभी पीछे न देखें। यह सरल और तेज़ है, पर सही
> **सिर्फ़** तब है जब आप इसे सिद्ध कर सकें। **Divide and conquer:** प्रश्न को बाँटें, हिस्सों को recursively हल करें,
> परिणामों को जोड़ें। आप greedy choices को *सिद्ध* करना सीखेंगे (exchange argument), देखना कि greedy कब fail होता है, और
> **master theorem** से recursive एल्गोरिदम analyse करना। रास्ते में: Huffman coding, interval scheduling, closest pair,
> Karatsuba, Strassen, median of medians और fast exponentiation।
>
> **अनुमानित समय:** 1.5–2 सप्ताह
>
> **पूर्वापेक्षाएँ:** Phase 4 (recursion), Phase 5 (sorting, binary search, merge sort), Phase 9 (heaps), Phase 10 (DSU, MST)।

---

<a id="how-to-use-this-folder"></a>
## इस फ़ोल्डर का उपयोग कैसे करें

```
phase-11-greedy-divide-conquer/
├── README.md            <- सिद्धांत (यह फ़ाइल), Mermaid diagrams के साथ
├── examples/            <- 17 उदाहरण प्रोग्राम
├── problems/
│   └── PROBLEMS.md      <- संकेतों के साथ 38 प्रश्न
├── solutions/           <- 38 समाधान + heap.h, dsu.h, rnd.h, सब brute force से जाँचे गए
└── Makefile             <- make / make test / make clean
```

इस phase का हर greedy समाधान छोटे random inputs पर एक **exhaustive search** से जाँचा गया है।
इस phase की सबसे ज़रूरी आदत यही है: **greedy विचार तब तक दोषी है जब तक बेगुनाह सिद्ध न हो।**

---

<a id="table-of-contents"></a>
## विषय सूची

**भाग A — Greedy**
1. [Greedy एल्गोरिदम क्या है?](#1-what-is-greedy)
2. [Greedy कब काम करता है?](#2-when-does-greedy-work)
3. [Greedy choice सिद्ध करना](#3-proving-greedy)
4. [Coin change: greedy fail हो सकता है](#4-coin-change)
5. [Activity selection](#5-activity-selection)
6. [Interval patterns](#6-interval-patterns)
7. [Fractional बनाम 0/1 knapsack](#7-knapsack)
8. [Scheduling](#8-scheduling)
9. [Huffman coding](#9-huffman-coding)
10. ["सबसे दूर पहुँच" greedy](#10-farthest-reach)
11. [Sorting, heaps और two pointers के साथ greedy](#11-greedy-toolbox)
12. [Greedy या DP?](#12-greedy-or-dp)

**भाग B — Divide and conquer**

13. [तीन कदम](#13-three-steps)
14. [Recurrences और master theorem](#14-master-theorem)
15. [Fast exponentiation](#15-fast-exponentiation)
16. [Closest pair of points](#16-closest-pair)
17. [Karatsuba और Strassen](#17-karatsuba-and-strassen)
18. [Median of medians](#18-median-of-medians)
19. [Skyline और majority](#19-skyline-and-majority)
20. [D&C जो आप पहले से जानते हैं](#20-dc-you-already-know)
21. [सारांश और आम bugs](#21-summary-and-common-bugs)
22. [Phase 11 चेकलिस्ट](#22-phase-11-checklist)

---

# भाग A — Greedy

<a id="1-what-is-greedy"></a>
## 1. Greedy क्या है?

> **Greedy एल्गोरिदम** कदम दर कदम समाधान बनाता है। हर कदम पर वह choice लेता है जो **अभी best** लगती है
> और **कभी अपना मन नहीं बदलता**।

> 🏠 **असल ज़िंदगी का उदाहरण:** दुकानदार छुट्टा देता है। ₹2888 के लिए वह 2000, 500, 200, 100, 50, 20, 10, 5, 2, 1 देता है:
> हमेशा सबसे बड़ा नोट जो अभी भी fit हो। न आगे की planning, न नोट वापस लेना।

```mermaid
flowchart TD
    S["ख़ाली समाधान से शुरू"] --> C{"choices बचीं?"}
    C -- नहीं --> D["हो गया"]
    C -- हाँ --> B["अभी best लगने वाली choice चुनें<br/>(किसी नियम से: सबसे छोटा, सबसे पहला, सबसे सस्ता...)"]
    B --> F{"अब भी feasible?"}
    F -- हाँ --> A["जोड़ें - हमेशा के लिए"]
    F -- नहीं --> X["छोड़ें - हमेशा के लिए"]
    A --> C
    X --> C
```

Greedy एल्गोरिदम आम तौर पर **sort + एक pass** (O(n log n)) या **heap + एक pass** होता है। यह तेज़ और छोटा है,
और यह **अक्सर ग़लत** होता है।

---

<a id="2-when-does-greedy-work"></a>
## 2. Greedy कब काम करता है?

Greedy सही है जब प्रश्न में ये दोनों हों:

| Property | अर्थ |
|----------|---------|
| **Greedy-choice property** | कोई optimal समाधान greedy choice से **शुरू होता है** |
| **Optimal substructure** | वह choice करने के बाद, जो बचता है वह उसी प्रश्न की छोटी copy है, और उसे optimally हल करना काम पूरा करता है |

अगर सिर्फ़ optimal substructure हो, तो आम तौर पर **dynamic programming** (Phase 12) चाहिए। DP सभी choices आज़माता है;
greedy एक पर टिक जाता है।

---

<a id="3-proving-greedy"></a>
## 3. Greedy सिद्ध करना

<a id="the-exchange-argument-the-most-used-proof"></a>
### Exchange argument (सबसे ज़्यादा इस्तेमाल होने वाला proof)

```mermaid
flowchart LR
    O["कोई भी optimal समाधान OPT लें"] --> D{"क्या OPT greedy की<br/>पहली choice से सहमत है?"}
    D -- हाँ --> R["बाकी पर recurse"]
    D -- नहीं --> S["OPT की choice को greedy की choice से SWAP करें"]
    S --> N["दिखाएँ कि परिणाम अब भी valid है<br/>और बुरा नहीं"]
    N --> R
```

उदाहरण के लिए, activity selection में, OPT की पहली activity को उस activity से swap करें जो **सबसे पहले ख़त्म** होती है। वह बाद में नहीं ख़त्म होती,
इसलिए वह OPT की रखी किसी चीज़ से टकरा नहीं सकती। गिनती समान रहती है।

<a id="greedy-stays-ahead"></a>
### "Greedy आगे रहता है"

Induction से दिखाएँ कि हर कदम के बाद, greedy का आधा समाधान किसी भी दूसरे एल्गोरिदम के बराबर कदमों के बाद वाले
समाधान जितना अच्छा है। उदाहरण: k picks के बाद, greedy की k-वीं activity OPT की k-वीं से बाद में ख़त्म नहीं होती।

<a id="the-practical-check"></a>
### व्यावहारिक जाँच

एक **brute force** लिखें (सभी subsets या सभी क्रम आज़माएँ) और हज़ारों छोटे random inputs पर compare करें।
यहाँ हर समाधान यही करता है। उदाहरण 02 दिखाता है कि "earliest start" और "shortest first" ठीक लगते हैं पर
सैकड़ों random cases में fail होते हैं।

---

## 4. Coin change

📄 उदाहरण: `examples/01_coin_change_greedy.c`

| Coins | राशि | Greedy | Best |
|-------|--------|--------|------|
| भारतीय ₹ {1,2,5,10,20,50,100,200,500,2000} | कोई भी | optimal (0..3000 जाँचा) | समान |
| {1, 3, 4} | 6 | 4+1+1 = **3 coins** | 3+3 = **2 coins** |

ऐसे coin systems जहाँ greedy हमेशा optimal हो **canonical** कहलाते हैं। असली currencies canonical होने के लिए बनाई जाती हैं।
किसी भी coin set के लिए आपको DP चाहिए (Phase 12)।

> ⚠️ **सीख:** वही एल्गोरिदम एक input परिवार के लिए सही और दूसरे के लिए ग़लत हो सकता है।
> Greedy विचार पर सिर्फ़ इसलिए भरोसा न करें क्योंकि वह प्रश्न के उदाहरण पर चल गया।

---

## 5. Activity selection

📄 उदाहरण: `examples/02_activity_selection.c`

प्रश्न: activities `[start, end)`। Overlap न करने वाली **अधिकतम संख्या** चुनें।

**Greedy: END time से sort करें, और हर वह activity लें जो पिछली ली गई activity के ख़त्म होने के बाद शुरू हो।**

```
time   0    2    4    6    8    10   12   14
A      [=======)                               ends 4  ✓ take
B           [====)                             ends 5  ✗ overlaps A
C         [===========)                        ends 6  ✗
D                  [===)                       ends 7  ✓ take (starts 5 ≥ 4)
E                          [=======)           ends 11 ✓ take
```

| नियम | Optimal? | Counter-example विचार |
|------|----------|----------------------|
| सबसे पहले **end** | ✅ | (कोई नहीं, यह सिद्ध है) |
| सबसे पहले start | ❌ | एक लंबी activity जो पहले शुरू हो कई छोटी को रोक देती है |
| सबसे छोटी पहले | ❌ | एक छोटी activity जो दो compatible लंबी से overlap करे |
| सबसे कम conflicts | ❌ | चालाक constructions मौजूद हैं |

> 🏠 **असल ज़िंदगी का उदाहरण:** एक seminar hall में अधिकतम talks fit करना।

---

## 6. Interval patterns

📄 उदाहरण: `examples/04_interval_patterns.c`

| प्रश्न | किससे sort करें | Sweep |
|----------|---------|-------|
| overlapping intervals **merge** करें | start | आख़िरी merged interval बढ़ाएँ या नया शुरू करें |
| सबसे कम **removals** ताकि कोई overlap न करे | end | n − (activity selection) |
| हर interval को भेदने वाले सबसे कम **points** | end | हर ऐसे interval के end पर point रखें जो अभी भेदा नहीं गया |
| सभी meetings के लिए सबसे कम **rooms** | starts और ends अलग-अलग | start पर +1, end पर −1; उत्तर अधिकतम गिनती है |
| नया interval **insert** करें | (पहले से sorted) | पहले वाले copy, overlaps merge, बाद वाले copy |

```mermaid
flowchart TD
    Q{"interval प्रश्न"} -- "overlapping जोड़ें" --> M["START से sort, merge"]
    Q -- "रखें / भेदें / हटाएँ" --> E["END से sort, greedy"]
    Q -- "एक साथ कितने" --> W["events: +1 start, -1 end<br/>sort, running max"]
```

> ⚠️ तय करें कि `[1, 3]` और `[3, 5]` overlap करते हैं या नहीं। Closed intervals के लिए वे बिंदु 3 साझा करते हैं। Meetings
> `[s, e)` के लिए, 10:00 पर ख़त्म होने वाली room को 10:00 पर शुरू होने वाली के लिए ख़ाली करती है। ज़्यादातर interval bugs `<` बनाम `<=` होते हैं।

> 🏠 **असल ज़िंदगी का उदाहरण:** college को कितने lecture halls चाहिए (rooms); doctor के booked slots merge करना (merge);
> सबसे कम security guards रखना ताकि हर shift में एक हो (stabbing points)।

---

## 7. Knapsack

📄 उदाहरण: `examples/03_fractional_knapsack.c`

क्षमता W का एक bag और (weight, value) वाली वस्तुएँ:

| Variant | क्या वस्तु का हिस्सा ले सकते हैं? | एल्गोरिदम |
|---------|------------------------|-----------|
| **fractional** (चावल, चीनी, सोने की धूल) | हाँ | value/weight से **greedy**, आख़िरी वस्तु fractionally |
| **0/1** (laptop, camera) | नहीं | **DP** (Phase 12)। Greedy fail: W=50, items (10,60), (20,100), (30,120) → greedy 160, best 220 |

> 💡 Ratios `v1/w1` और `v2/w2` को integers से compare करें: `v1 * w2` बनाम `v2 * w1`। कोई floating-point rounding नहीं।

---

## 8. Scheduling

📄 उदाहरण: `examples/07_scheduling_exchange.c`, `examples/05_job_sequencing.c`

| लक्ष्य (एक machine) | Greedy नियम | क्यों (exchange argument) |
|--------------------|-------------|-------------------------|
| **कुल / औसत completion time** minimise करें | **shortest job first** | लंबे job को छोटे से आगे swap करने से छोटे को इंतज़ार करना पड़ता है |
| **maximum lateness** minimise करें | **earliest deadline first** (लंबाई अनदेखी!) | ग़लत क्रम वाली जोड़ी को swap करने से सबसे बुरी lateness कभी नहीं बढ़ती |
| deadlines वाले unit jobs, **profit** maximise करें | सबसे ज़्यादा profit पहले, deadline से ≤ **आख़िरी ख़ाली slot** में | tight deadlines वाले jobs के लिए शुरू के slots रखें |
| deadlines से पहले किए jobs की संख्या maximise करें (लंबाई अलग) | deadline से, **max-heap** के साथ; late हो तो सबसे लंबा छोड़ें | प्रश्न 14 |

> 🏠 **असल ज़िंदगी का उदाहरण:** photocopy की दुकान। पहले 300-page thesis करने से हर customer कुल 1217 मिनट इंतज़ार करता है;
> पहले छोटे jobs करने से यह 320 होता है (उदाहरण 07)।

**Union-find के साथ job sequencing:** "d से ≤ आख़िरी ख़ाली slot" खोजने के लिए, `parent[t]` को t से ≤ आख़िरी ख़ाली slot की ओर point करने दें।
Slot t इस्तेमाल करना उसे t−1 से जोड़ता है। यह पीछे scan करने की बजाय हर job लगभग O(1) है (उदाहरण 05)।

---

## 9. Huffman coding

📄 उदाहरण: `examples/06_huffman_coding.c`

**लक्ष्य:** हर symbol के लिए binary code, जहाँ ज़्यादा आने वाले symbols को **छोटे** codes मिलें, और **कोई code दूसरे का
prefix न हो**। तब bit stream बिना separators के decode हो सकती है।

**Greedy:** बार-बार **दो सबसे कम आने वाले** nodes merge करें (min-heap इस्तेमाल करके)।

```mermaid
flowchart TD
    R["35"] -->|0| X["15"]
    R -->|1| A["a: 20"]
    X -->|0| Y["7"]
    X -->|1| B["b: 8"]
    Y -->|0| C["c: 3"]
    Y -->|1| D["d: 4"]
```

Codes edges से पढ़े जाते हैं: a = `1`, b = `01`, d = `001`, c = `000`।

- कुल encoded bits = सभी **internal** nodes के weights का योग (merge costs)। उदाहरण 06 इसे assert करता है।
- उदाहरण 06 35-अक्षर message को **113 bits** में encode करता है, fixed 8-bit code के 280 bits के मुक़ाबले।
- वही "दो सबसे छोटे merge करें" greedy **"न्यूनतम लागत पर ropes जोड़ें"** और **sorted files का optimal merge** हल करता है।

> 🏠 **असल ज़िंदगी का उदाहरण:** ZIP/gzip, PNG, JPEG और MP3 सब Huffman coding को एक stage की तरह इस्तेमाल करते हैं। Morse code भी वही विचार अपनाता है:
> E (सबसे आम अक्षर) एक single dot है।

---

<a id="10-farthest-reach"></a>
## 10. सबसे दूर पहुँच

📄 उदाहरण: `examples/08_jump_game_reach.c`

कुछ greedy एल्गोरिदम बस track करते हैं कि **आप कितनी दूर जा सकते हैं**:

| प्रश्न | Greedy state |
|---------|--------------|
| jump game: क्या आप अंत तक पहुँच सकते हैं? | हर i ≤ reach के लिए `reach = max(reach, i + a[i])` |
| सबसे कम jumps | बिना queue के levels से BFS: k jumps से पहुँचने लायक indices की window [l, r] |
| gas station circuit | अगर tank i पर ऋणात्मक हो जाए, i से पहले कोई start काम नहीं करता, इसलिए i+1 से शुरू करें |
| [0, T] cover करने के लिए सबसे कम taps / video clips | start से sort, हर बार सबसे दूर end तक बढ़ाएँ |
| refuelling stops (प्रश्न 22) | stations पार करें, उन्हें max-heap में याद रखें, और सिर्फ़ ज़रूरत पर **सबसे बड़े** से refuel करें |

> 🏠 **असल ज़िंदगी का उदाहरण:** truck driver तय करता है कौन से petrol pumps पर रुके। जितना हो सके दूर चलें,
> और जब रुकना ही पड़े, काश आपने पार किए सबसे बड़े pump पर भरा होता।

---

## 11. Greedy toolbox

| Tool | आम greedy |
|------|----------------|
| एक key से **sort** | intervals, scheduling, assign cookies, boats |
| custom **comparator** | "अंकों से सबसे बड़ी संख्या": a, b को concatenations `ab` और `ba` compare करके क्रम दें |
| **heap** | हमेशा अगला सबसे urgent / सस्ता / ज़्यादा आने वाला process करें (Huffman, task scheduler, IPO) |
| sort के बाद **two pointers** | सबसे भारी को सबसे हल्के से जोड़ें (boats), सबसे छोटे को सबसे छोटे से मिलाएँ (cookies) |
| **monotonic stack** | deletions के बाद lexicographically सबसे छोटा परिणाम (remove k digits, remove duplicate letters) |
| **counting** | स्ट्रिंग को ऐसे सजाएँ कि कोई दो पड़ोसी मेल न खाएँ: सबसे ज़्यादा आने वाला अक्षर पहले रखें |

---

<a id="12-greedy-or-dp"></a>
## 12. Greedy या DP?

```mermaid
flowchart TD
    P["optimisation प्रश्न"] --> Q{"क्या कोई natural 'best first' नियम है?"}
    Q -- नहीं --> DP["DP आज़माएँ (Phase 12)"]
    Q -- हाँ --> E{"क्या आप इसे सिद्ध कर सकते हैं?<br/>(exchange argument)"}
    E -- हाँ --> G["GREEDY: sort/heap + एक pass"]
    E -- "पक्का नहीं" --> B["brute force लिखें,<br/>random inputs पर compare करें"]
    B -- "हमेशा मेल खाता है" --> G
    B -- "counter-example मिला" --> DP
```

| प्रश्न | Greedy? |
|---------|---------|
| fractional knapsack / 0-1 knapsack | ✅ / ❌ (DP) |
| activity selection / weighted activity selection (हर एक का मान है) | ✅ / ❌ (DP) |
| coin change, canonical / कोई भी coins | ✅ / ❌ (DP) |
| MST (Kruskal, Prim), Dijkstra | ✅ (दोनों greedy हैं!) |
| ऋणात्मक edges के साथ shortest path | ❌ (Bellman-Ford DP जैसा है) |
| longest increasing subsequence | ❌ (DP, या patience sorting) |

---

# भाग B — Divide and conquer

<a id="13-three-steps"></a>
## 13. तीन कदम

📄 उदाहरण: `examples/09_dc_max_subarray.c`

```mermaid
flowchart TD
    P["आकार n का प्रश्न"] --> D["DIVIDE<br/>आकार n/b के a subproblems में"]
    D --> C1["CONQUER<br/>हर एक को recursively हल करें"]
    D --> C2["..."]
    C1 --> M["COMBINE<br/>sub-answers को f(n) समय में"]
    C2 --> M
    M --> A["उत्तर"]
```

| एल्गोरिदम | Divide | Combine |
|-----------|--------|---------|
| merge sort | बीच में तोड़ें | **merge**: O(n) |
| quick sort | **partition**: O(n) | कुछ नहीं |
| binary search | बीच को देखें, एक आधा रखें | कुछ नहीं |
| max subarray | बीच में तोड़ें | बीच को **पार करता** best उत्तर |
| closest pair | x से तोड़ें | line के पास की **strip** जाँचें |
| Karatsuba | अंक तोड़ें | 3 products और additions |

> 🏠 **असल ज़िंदगी का उदाहरण:** stadium की भीड़ गिनना। 4 supervisors में से हर एक को stands का एक चौथाई दें; हर एक अपना
> section leaders में बाँटता है, और आगे; फिर वापस ऊपर आते समय गिनतियाँ जोड़ी जाती हैं।

**तरकीब: अतिरिक्त जानकारी लौटाएँ।** अगर हर आधा (sum, best prefix, best suffix, best) लौटाए, तो max-subarray combine
O(1) बन जाता है और पूरा एल्गोरिदम O(n)। ठीक यही segment-tree nodes रखते हैं (Phase 9, प्रश्न 36)।

---

## 14. Master theorem

📄 उदाहरण: `examples/15_master_theorem.c`

**T(n) = a·T(n/b) + O(n^d)** के लिए:

```mermaid
flowchart TD
    T["T(n) = a T(n/b) + n^d"] --> C{"a को b^d से compare करें"}
    C -- "a < b^d" --> R1["Theta(n^d)<br/>top level हावी"]
    C -- "a = b^d" --> R2["Theta(n^d log n)<br/>हर level बराबर"]
    C -- "a > b^d" --> R3["Theta(n^(log_b a))<br/>leaves हावी"]
```

| एल्गोरिदम | a, b, d | परिणाम |
|-----------|---------|--------|
| binary search | 1, 2, 0 | Θ(log n) |
| merge sort | 2, 2, 1 | Θ(n log n) |
| D&C max subarray (simple combine) | 2, 2, 1 | Θ(n log n) |
| D&C max subarray (4-value combine) | 2, 2, 0 | Θ(n) |
| Karatsuba | 3, 2, 1 | Θ(n^1.585) |
| Strassen | 7, 2, 2 | Θ(n^2.807) |
| naive block matrix multiply | 8, 2, 2 | Θ(n³) |

**Recursion-tree intuition:** level k में aᵏ subproblems हैं, हर एक आकार n/bᵏ, (n/bᵏ)^d काम करता हुआ। इसलिए हर level का काम
geometrically बढ़ता है, समान रहता है, या घटता है, जो तीन मामले देता है।

सरल रूप से **cover नहीं**: असमान splits जैसे median of medians, T(n) = T(n/5) + T(7n/10) + n। वहाँ recursion
tree इस्तेमाल करें: fractions जुड़कर 9/10 < 1 होते हैं, इसलिए हर level घटता है और कुल O(n) है।

---

## 15. Fast exponentiation

📄 उदाहरण: `examples/10_fast_power.c`

```c
u64 power(u64 x, u64 n, u64 m) {        // O(log n)
    u64 r = 1 % m; x %= m;
    while (n) { if (n & 1) r = r * x % m; x = x * x % m; n >>= 1; }
    return r;
}
```

- Recursive रूप: `xⁿ = (x^(n/2))²` (n विषम हो तो x से गुणा)। **एक** recursive call करें और उसे दोबारा इस्तेमाल करें।
  दो calls O(n) वापस ले आएँगी।
- **Matrix exponentiation:** कोई भी linear recurrence (Fibonacci, tribonacci, लंबाई k के paths गिनना) matrix power बन जाता है।
  उदाहरण 10 लगभग 60 matrix multiplications में F(10¹⁸) mod 10⁹+7 निकालता है।
- `uint64_t` में गुणा करने से पहले दोनों factors 2³² से नीचे रखें, वरना product overflow होता है।

> 🏠 **असल ज़िंदगी का उदाहरण:** जब भी आप `https://` page खोलते हैं, RSA encryption mod n बहुत बड़ी घातें निकालता है।

---

## 16. Closest pair

📄 उदाहरण: `examples/11_closest_pair.c`

1. x से sort करें और median x पर तोड़ें।
2. d = बाएँ और दाएँ की सबसे पास की दूरियों में से छोटी।
3. सिर्फ़ dividing line से d के अंदर के बिंदु (**strip**) बेहतर कर सकते हैं। y से sorted, हर strip बिंदु को
   सिर्फ़ उन पड़ोसियों से compare करना है जिनका y d के अंदर हो (अधिकतम लगभग 7, packing argument)।

Recursion के दौरान y से merge करना (जैसे merge sort करता है) इसे **O(n log n)** रखता है। Squared distances
`long long` में compare करें, ताकि न `sqrt` चाहिए न floating point।

> 🏠 **असल ज़िंदगी का उदाहरण:** air-traffic control की चेतावनी जब दो planes बहुत पास हों; games में collision checks।

---

<a id="17-karatsuba-and-strassen"></a>
## 17. Karatsuba और Strassen

📄 उदाहरण: `examples/12_karatsuba.c`, `examples/13_strassen.c`

विषय: **कम recursive calls सस्ते combine से बेहतर हैं।**

**Karatsuba** (बड़ी संख्या का गुणा)। x = a·B + b और y = c·B + d के साथ:

```
ac,   bd,   (a+b)(c+d) − ac − bd = ad + bc      ← 3 multiplications instead of 4
T(n) = 3T(n/2) + O(n) = O(n^1.585)
```

**Strassen** (matrices): 8 की जगह 7 block products, O(n^2.807) देते हुए।

दोनों एक cutoff (यहाँ 32) के नीचे सरल तरीके पर switch करते हैं, क्योंकि छोटे inputs के लिए recursion overhead हावी होता है।

> 🏠 **असल ज़िंदगी का उदाहरण:** big-integer libraries (Python का `int`, GMP) कुछ सौ अंकों वाली संख्याओं के लिए Karatsuba इस्तेमाल करती हैं,
> और उससे ऊपर और भी तेज़ FFT-based तरीके।

---

## 18. Median of medians

📄 उदाहरण: `examples/14_median_of_medians.c`

Quickselect **औसतन** O(n) है। O(n) की **गारंटी** के लिए, ऐसा pivot चुनें जो सिद्ध रूप से बीच के पास हो:

1. 5 के groups में तोड़ें और हर group का median लें।
2. उन medians का median **recursively** pivot की तरह लें।
3. Three-way partition करें और **एक** ओर recurse करें।

Pivot के हर ओर कम से कम ~3n/10 तत्व हैं, इसलिए T(n) ≤ T(n/5) + T(7n/10) + O(n) = **O(n)**।

---

<a id="19-skyline-and-majority"></a>
## 19. Skyline और majority

📄 उदाहरण: `examples/16_skyline.c`, `examples/17_majority_vote.c`

- **Skyline:** हर आधे की outline निकालें, फिर दो outlines को दो sorted lists की तरह **merge** करें,
  max(h₁, h₂) रखते हुए। O(n log n)।
- **Majority element** (n/2 से ज़्यादा occurrences):
  - D&C: पूरे का majority कम से कम एक आधे का majority होना चाहिए।
  - **Boyer-Moore voting**: अलग तत्वों की जोड़ियाँ cancel होती हैं; O(n) समय, O(1) मेमोरी।
    हमेशा दूसरे pass से **verify** करें, क्योंकि हो सकता है कोई majority हो ही न।

> 🏠 **असल ज़िंदगी का उदाहरण:** aircraft और spacecraft में triple-redundant sensors वह मान लेते हैं जिस पर 3 में से कम से कम 2 सहमत हों।
> यह majority voting है।

---

<a id="20-dc-you-already-know"></a>
## 20. D&C जो आप पहले से जानते हैं

| Phase | एल्गोरिदम | Divide and conquer? |
|-------|-----------|---------------------|
| 5 | binary search, merge sort, quick sort, quickselect | हाँ |
| 5 | counting inversions (merge sort के अंदर) | हाँ |
| 9 | segment tree build/query | हाँ, index ranges पर |
| 9 | tree recursion (height, diameter) | हाँ, left और right subtrees |
| 11 | भाग B में सब कुछ | हाँ |
| 12 | dynamic programming | D&C **और मेमोरी**, जब subproblems overlap करें |

> 💡 **D&C बनाम DP:** अगर subproblems **independent** हैं (ऐरे के दो halves), D&C इस्तेमाल करें। अगर समान subproblem
> बार-बार आता है (fib(n−1) और fib(n−2) दोनों को fib(n−3) चाहिए), सादा D&C exponential है। उत्तर रखें।
> यही DP है।

---

<a id="21-summary-and-common-bugs"></a>
## 21. सारांश और आम bugs

| तकनीक | आम लागत | मुख्य विचार |
|-----------|-------------|----------|
| greedy (sort + pass) | O(n log n) | एक सिद्ध "best first" नियम |
| greedy (heap) | O(n log n) | हमेशा best current option process करें |
| interval sweep | O(n log n) | start (merge) या end (select) से sort |
| Huffman | O(n log n) | दो सबसे छोटे merge करें |
| O(n) combine वाला D&C | O(n log n) | merge sort pattern |
| fast power | O(log n) | square और multiply |
| Karatsuba / Strassen | n^1.585 / n^2.807 | कम subproblems |
| median of medians | O(n) worst case | गारंटीकृत अच्छा pivot |

| Bug | सुधार |
|-----|-----|
| "उदाहरण पर चल गया" greedy | random छोटे inputs पर brute force से compare करें |
| ग़लत key से intervals sort करना | merge: start; select/stab/remove: end |
| छूते intervals के लिए `<` बनाम `<=` | पहले closed बनाम half-open तय करें |
| floats से ratios compare करना | `long long` में cross-multiply करें |
| comparator `return a - b` overflow | `(a > b) - (a < b)` |
| fast power ख़ुद को दो बार call करता है | half एक बार निकालें, फिर square करें |
| `x * x % m` में overflow | x < 2³² रखें, या `__int128` इस्तेमाल करें |
| D&C base case ग़ायब या ग़लत (n = 1 बनाम n = 2) | sizes 0, 1, 2, 3 explicitly जाँचें |
| बिना मेमोरी के overlapping subproblems पर recurse करना | यह DP है (Phase 12) |
| Boyer-Moore परिणाम verify नहीं किया | हमेशा दूसरा counting pass करें |

---

<a id="22-phase-11-checklist"></a>
## 22. Phase 11 चेकलिस्ट

- [ ] Greedy-choice property और optimal substructure समझाएँ
- [ ] Exchange argument से greedy choice सिद्ध करें, और एक को brute force के विरुद्ध जाँचें
- [ ] एक ऐसा coin system दिखाएँ जहाँ greedy change fail हो
- [ ] Activity selection, और 4 interval patterns (merge, remove, stab, rooms)
- [ ] Fractional knapsack, और समझाएँ 0/1 को DP क्यों चाहिए
- [ ] Scheduling: SPT, EDF, DSU के साथ job sequencing
- [ ] Huffman codes बनाएँ; encode और decode करें
- [ ] Farthest-reach greedy (jump game, gas station, refuelling)
- [ ] D&C: तीन कदम; D&C max subarray, और 4-value combine इसे O(n) कैसे बनाता है
- [ ] Master theorem से recurrences हल करें (तीनों मामले)
- [ ] Fast exponentiation और matrix exponentiation
- [ ] Closest pair, Karatsuba, Strassen, median of medians, skyline, majority vote
- [ ] `problems/PROBLEMS.md` के 38 में से कम से कम 30 प्रश्न हल करें

**आगे:** Phase 12 — Dynamic programming।
