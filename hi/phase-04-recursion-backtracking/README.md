# Phase 4 — Recursion और Backtracking

> **इस फ़ेज़ का लक्ष्य:** recursion में भरोसे से सोचना, और **backtracking** से
> सभी संभावनाओं (उपसमुच्चय, क्रमचय, संयोजन, पहेलियाँ) में खोजना, और dead ends को जल्दी काटना।
> Recursion trees (Phase 9), graphs/DFS (Phase 10), divide and conquer
> (Phases 5 और 11) और dynamic programming (Phase 12) की नींव है।
>
> **अनुमानित समय:** 1.5–2 सप्ताह
>
> **पूर्व-आवश्यकताएँ:** Phase 0 (stack frames, पॉइंटर), Phase 1 (recurrences, recursion trees), Phase 2 (bitmasks)।

---

<a id="how-to-use-this-folder"></a>
## इस फ़ोल्डर का उपयोग कैसे करें

```
phase-04-recursion-backtracking/
├── README.md            <- सिद्धांत (यह फ़ाइल), Mermaid diagrams के साथ
├── examples/            <- 18 उदाहरण प्रोग्राम (हर एक assert से ख़ुद जाँचता है)
├── problems/
│   └── PROBLEMS.md      <- संकेतों के साथ 38 प्रश्न
├── solutions/           <- 38 समाधान, brute force या ज्ञात गिनती से जाँचे
└── Makefile             <- make / make test / make clean
```

---

<a id="table-of-contents"></a>
## विषय सूची

**भाग A — Recursion**
1. [Recursion क्या है?](#1-what-is-recursion)
2. [Call stack: असल में क्या होता है](#2-the-call-stack)
3. [Recursive तरीके से कैसे सोचें (leap of faith)](#3-how-to-think-recursively)
4. [Call से पहले बनाम बाद का काम](#4-work-before-vs-after-the-call)
5. [ऐरे और स्ट्रिंग पर recursion](#5-recursion-on-arrays-and-strings)
6. [गणितीय recursion](#6-mathematical-recursion)
7. [Recursion के प्रकार](#7-types-of-recursion)
8. [Tree recursion और memoization](#8-tree-recursion-and-memoization)
9. [Tower of Hanoi](#9-tower-of-hanoi)
10. [Recursion बनाम iteration](#10-recursion-vs-iteration)

**भाग B — Backtracking**

11. [Pick / not-pick pattern: उपसमुच्चय](#11-pick--not-pick-subsets)
12. [Backtracking क्या है?](#12-what-is-backtracking)
13. [Backtracking template](#13-the-backtracking-template)
14. [क्रमचय (Permutations)](#14-permutations)
15. [संयोजन और combination sum](#15-combinations)
16. [डुप्लिकेट सँभालना](#16-handling-duplicates)
17. [Constraint प्रश्न: N-Queens और Sudoku](#17-n-queens-and-sudoku)
18. [Grid backtracking: भूलभुलैया और word search](#18-grid-backtracking)
19. [String backtracking: कोष्ठक, partitions](#19-string-backtracking)
20. [Pruning: backtracking को तेज़ बनाना](#20-pruning)
21. [Recursive एल्गोरिदम की complexity](#21-complexity)
22. [आम ग़लतियाँ](#22-common-mistakes)
23. [Phase 4 जाँच-सूची](#23-phase-4-checklist)

---

# भाग A — Recursion

<a id="1-what-is-recursion"></a>
## 1. Recursion क्या है?

📄 उदाहरण: `examples/01_factorial_trace.c`

> **Recursion** = एक फ़ंक्शन जो समस्या को उसी समस्या के **छोटे** संस्करण पर **ख़ुद को** बुलाकर हल करता है।

> 🏠 **असल ज़िंदगी का उदाहरण:** आप रेलवे टिकट काउंटर की लंबी कतार में खड़े हैं और अपना
> स्थान जानना चाहते हैं। आपको आगे नहीं दिखता। तो आप आगे वाले से पूछते हैं: "आपका स्थान क्या है?" उन्हें भी नहीं पता,
> तो वे अपने आगे वाले से पूछते हैं, और ऐसे ही। बिल्कुल आगे वाला कहता है "1" (**base case**)।
> फिर हर व्यक्ति मिले उत्तर में 1 जोड़ता है और पीछे भेज देता है। अंत में आपको अपना स्थान पता चलता है।
> किसी को पूरी कतार देखने की ज़रूरत नहीं पड़ी। हर व्यक्ति ने थोड़ी छोटी समस्या हल की।

हर recursive फ़ंक्शन के दो हिस्से होते हैं:

| हिस्सा | अर्थ | Factorial |
|------|---------|-----------|
| **Base case** | सबसे छोटा इनपुट, सीधा उत्तर, आगे कोई call नहीं | `fact(1) = 1` |
| **Recursive case** | छोटे इनपुट पर ले जाएँ और उसका उत्तर इस्तेमाल करें | `fact(n) = n × fact(n−1)` |

```mermaid
flowchart TD
    A["f(input)"] --> B{"क्या इनपुट इतना छोटा है<br/>कि सीधा उत्तर दे सकें?"}
    B -- "हाँ (base case)" --> C["उत्तर लौटाएँ"]
    B -- "नहीं" --> D["इनपुट को छोटा करें"]
    D --> E["f(छोटा इनपुट) बुलाएँ<br/>भरोसा रखें कि सही उत्तर देगा"]
    E --> F["उस उत्तर को<br/>अपने हिस्से से मिलाएँ"]
    F --> G["परिणाम लौटाएँ"]
```

**Base case के बिना** (या ऐसे इनपुट के साथ जो कभी छोटा न हो), फ़ंक्शन तब तक ख़ुद को बुलाता रहता है जब तक
stack ख़त्म न हो जाए: एक **stack overflow** (segmentation fault)।

---

<a id="2-the-call-stack"></a>
## 2. Call stack

📄 उदाहरण: `examples/01_factorial_trace.c` (calls को indentation के साथ प्रिंट करता है)

हर call को अपना **stack frame** मिलता है जिसमें पैरामीटर और local variables की अपनी प्रति होती है (Phase 0, खंड 2)।
Calls base case तक **नीचे** जाती हैं, और फिर उत्तर **ऊपर** वापस आते हैं:

```mermaid
sequenceDiagram
    participant M as main
    participant F4 as fact(4)
    participant F3 as fact(3)
    participant F2 as fact(2)
    participant F1 as fact(1)
    M->>F4: call
    F4->>F3: fact(3) चाहिए
    F3->>F2: fact(2) चाहिए
    F2->>F1: fact(1) चाहिए
    F1-->>F2: base case: 1
    F2-->>F3: 2 × 1 = 2
    F3-->>F4: 3 × 2 = 6
    F4-->>M: 4 × 6 = 24
```

उदाहरण का आउटपुट:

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

जब `fact(1)` चलता है, stack पर **चार frames** होते हैं। अधिकतम गहराई ही recursion की **space complexity** है:
यहाँ O(n)।

---

<a id="3-how-to-think-recursively"></a>
## 3. Recursive तरीके से कैसे सोचें

शुरुआती लोगों की सबसे आम ग़लती हर call को दिमाग़ में trace करने की कोशिश है। मत करें। इस्तेमाल करें
**leap of faith (भरोसे की छलाँग)**:

> **मान लें फ़ंक्शन छोटे इनपुट के लिए पहले से सही काम करता है।** बस पूछें: "अगर कोई मुझे
> छोटी समस्या का उत्तर दे दे, तो मैं अपना उत्तर कैसे बनाऊँ?"

> 🏠 **असल ज़िंदगी का उदाहरण:** 100 दुकानों की कुल बिक्री माँगी गई मैनेजर सभी 100 पर नहीं जाती। वह
> दुकान 1 ख़ुद गिनती है और एक सहायक से "बाकी 99 का कुल" माँगती है। वह सहायक पर भरोसा करती है
> (जो अपने सहायक के साथ यही करता है)। उसे बस दो संख्याएँ जोड़नी हैं।

**3-प्रश्न वाली विधि:**

```mermaid
flowchart TD
    Q1["1. सबसे छोटा इनपुट क्या है<br/>जिसका सीधा उत्तर दे सकूँ?"] --> Q2["2. इनपुट को छोटा कैसे करूँ?<br/>(n−1, n/2, array+1, lo+1..hi−1)"]
    Q2 --> Q3["3. छोटे उत्तर को वर्तमान तत्व के साथ<br/>कैसे मिलाऊँ?"]
    Q3 --> W["लिखें: अगर base तो उत्तर लौटाएँ<br/>वरना return combine(हिस्सा, f(छोटा))"]
```

**उदाहरण: ऐरे का योग**
1. सबसे छोटा: ख़ाली ऐरे का योग 0 है।
2. छोटा: पहले तत्व के बिना ऐरे, `n − 1` तत्वों के साथ `a + 1`।
3. मिलाएँ: `a[0] + sum(बाकी)`।

```c
long long sum(const int *a, int n) {
    if (n == 0) return 0;
    return a[0] + sum(a + 1, n - 1);
}
```

---

<a id="4-work-before-vs-after-the-call"></a>
## 4. Call से पहले बनाम बाद का काम

📄 उदाहरण: `examples/02_head_vs_tail.c`

Recursive call के सापेक्ष काम कहाँ रखते हैं, इससे आउटपुट का **क्रम** बदलता है:

```c
void print_down(int n) { if (n == 0) return; printf("%d ", n); print_down(n - 1); }  // 5 4 3 2 1
void print_up(int n)   { if (n == 0) return; print_up(n - 1); printf("%d ", n); }    // 1 2 3 4 5
```

```mermaid
flowchart LR
    subgraph BEFORE["call से पहले काम"]
        direction TB
        a1["print 3"] --> a2["call(2)"] --> a3["print 2"] --> a4["call(1)"] --> a5["print 1"]
    end
    subgraph AFTER["call के बाद काम"]
        direction TB
        b1["call(2)"] --> b2["call(1)"] --> b3["print 1<br/>(लौटते हुए)"] --> b4["print 2"] --> b5["print 3"]
    end
```

> 🏠 **असल ज़िंदगी का उदाहरण:** सीढ़ियाँ उतरते हुए हर सीढ़ी का नंबर बोलने से
> "5, 4, 3, 2, 1" मिलता है। अगर उतरते समय चुप रहें और **वापस चढ़ते** समय हर नंबर बोलें, तो मिलता है
> "1, 2, 3, 4, 5"। "वापस आते हुए" किया काम ही वह तरीका है जिससे recursion चीज़ों को **उलटता** है: स्ट्रिंग
> उल्टा प्रिंट करना, या linked list को अंत से (Phase 6)।

---

<a id="5-recursion-on-arrays-and-strings"></a>
## 5. ऐरे और स्ट्रिंग पर recursion

📄 उदाहरण: `examples/03_arrays_strings_recursive.c`

ऐरे को छोटा करने के दो तरीके:

| दृष्टिकोण | कैसे छोटा | उदाहरण |
|------|-----------|----------|
| **पहला + बाकी** | `a + 1, n − 1` | sum, max, count, is_sorted, linear search |
| **रेंज lo..hi** | `lo + 1, hi − 1` या आधा करना | reverse, palindrome, binary search |

```c
int is_palindrome(const char *s, int lo, int hi) {
    if (lo >= hi) return 1;                   // 0 या 1 अक्षर
    if (s[lo] != s[hi]) return 0;             // mismatch: जल्दी रुकें
    return is_palindrome(s, lo + 1, hi - 1);  // अंदर जाँचें
}
```

---

<a id="6-mathematical-recursion"></a>
## 6. गणितीय recursion

📄 उदाहरण: `examples/04_math_recursive.c`, `examples/05_binary_search_recursive.c`

| फ़ंक्शन | Recurrence | समय |
|----------|------------|------|
| factorial | n · f(n−1) | O(n) |
| power (तेज़) | half = p(x, n/2); half² (n विषम हो तो · x) | O(log n) |
| gcd | gcd(b, a mod b) | O(log n) |
| अंकों का योग | n % 10 + f(n / 10) | O(अंक) |
| बाइनरी रूप | f(n / 2), फिर n % 2 प्रिंट करें | O(log n) |
| binary search | एक आधे में खोज | O(log n) |

> ⚠️ Fast power में, `power(x, n/2)` **एक बार** निकालें और सहेजें। इसे दो बार बुलाने से
> T(n) = 2T(n/2) + 1 = O(n) मिलता है (Phase 1, प्रश्न 36)।

---

<a id="7-types-of-recursion"></a>
## 7. Recursion के प्रकार

📄 उदाहरण: `examples/08_mutual_recursion.c`

| प्रकार | आकार | उदाहरण |
|------|-------|---------|
| **Linear** | एक recursive call | factorial, sum |
| **Tail** | recursive call **आख़िरी** काम है | gcd, print_down |
| **Head** | recursive call पहले आता है, काम बाद में | print_up |
| **Tree / multiple** | दो या ज़्यादा calls | Fibonacci, Hanoi, subsets |
| **Indirect / mutual** | A, B को बुलाता है, B, A को | is_even/is_odd, expression parser |
| **Nested** | argument ख़ुद एक recursive call है | Ackermann: A(m−1, A(m, n−1)) |

**Mutual recursion** parsing में स्वाभाविक रूप से आता है। उदाहरण के कैलकुलेटर में, `expr` `term` को बुलाता है,
`term` `factor` को, और `factor` कोष्ठक वाले sub-expression के लिए फिर से `expr` को:

```mermaid
flowchart LR
    E["expr<br/>+ और − सँभालता है"] --> T["term<br/>* और / सँभालता है"]
    T --> F["factor<br/>एक संख्या या ( expr )"]
    F -- "'(' दिखता है" --> E
```

C में, पहले फ़ंक्शन से पहले prototype (`int is_odd(int n);`) घोषित करें, ताकि compiler जाने कि दूसरा मौजूद है।

---

<a id="8-tree-recursion-and-memoization"></a>
## 8. Tree recursion और memoization

📄 उदाहरण: `examples/06_climbing_stairs_memo.c`

**सीढ़ियाँ चढ़ना:** आप एक बार में 1 या 2 सीढ़ी ले सकते हैं। n सीढ़ियाँ चढ़ने के कितने तरीके हैं?
आख़िरी कदम या तो 1 था या 2, इसलिए ways(n) = ways(n−1) + ways(n−2)।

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

वही subproblems (हाइलाइट किए) बार-बार हल होते हैं, इसलिए calls की संख्या घातांकी रूप से बढ़ती है (≈ 1.618ⁿ)।

**Memoization:** हर उत्तर पहली बार निकालने पर सहेजें, और उसके बाद सहेजा उत्तर लौटाएँ।

```c
long long memo[100];               // शुरू में -1 से भरा
long long ways(int n) {
    if (n <= 1) return 1;
    if (memo[n] != -1) return memo[n];            // पहले से हल
    return memo[n] = ways(n - 1) + ways(n - 2);   // एक बार हल करें, सहेजें
}
```

> 🏠 **असल ज़िंदगी का उदाहरण:** गणित का गृहकार्य करता छात्र हर उत्तर एक नोटबुक में लिखता है। जब बाद का
> प्रश्न पहले का परिणाम माँगे, तो वह दोबारा हल करने की बजाय देख लेता है। वही नोटबुक memo table है।

उदाहरण का मापा हुआ: n = 35 के लिए, साधारण recursion **29,860,703** calls करता है और memoized संस्करण **69**।
यह विचार Phase 12 में **Dynamic Programming** बन जाता है।

---

## 9. Tower of Hanoi

📄 उदाहरण: `examples/07_tower_of_hanoi.c`

n डिस्क को छड़ A से छड़ C पर ले जाएँ। एक बार में सिर्फ़ एक डिस्क हिला सकते हैं, और बड़ी डिस्क कभी छोटी पर नहीं रख सकते।

```mermaid
flowchart TD
    S["hanoi(n, A से C, B इस्तेमाल करके)"] --> B{"n == 0 ?"}
    B -- हाँ --> R["कुछ करना नहीं"]
    B -- नहीं --> S1["1. hanoi(n−1, A से B, C इस्तेमाल करके)<br/>छोटे टावर को रास्ते से हटाएँ"]
    S1 --> S2["2. डिस्क n को A से C पर ले जाएँ<br/>सबसे बड़ी डिस्क अपनी अंतिम जगह पहुँचती है"]
    S2 --> S3["3. hanoi(n−1, B से C, A इस्तेमाल करके)<br/>छोटे टावर को उसके ऊपर रखें"]
```

आपको कभी अलग-अलग चालें योजना नहीं बनानी पड़तीं। भरोसा रखें कि `hanoi(n−1, …)` छोटे टावर को हिला सकता है, और
पूरा हल अपने आप निकल आता है। चालें: T(n) = 2T(n−1) + 1 = **2ⁿ − 1**।

उदाहरण छड़ों को ऐरे की तरह simulate करता है और 1 से 16 तक हर n के लिए **हर चाल के बाद assert** करता है कि कोई नियम नहीं टूटा।

---

<a id="10-recursion-vs-iteration"></a>
## 10. Recursion बनाम iteration

📄 उदाहरण: `examples/09_recursion_to_iteration.c`

| | Recursion | Iteration |
|---|---|---|
| Trees, graphs, backtracking के लिए कोड की स्पष्टता | ✅ स्वाभाविक | ❌ स्पष्ट stack चाहिए |
| अतिरिक्त मेमोरी | O(depth) stack | आमतौर पर O(1) |
| जोखिम | depth ≈ 10⁵ या ज़्यादा हो तो stack overflow | कोई नहीं |
| गति | थोड़ा function-call overhead | थोड़ा तेज़ |

- **Tail recursion** सीधे लूप में बदलता है (gcd → `while (b) {...}`)। Compilers अक्सर `-O2` पर यह अपने आप करते हैं।
- **कोई भी** recursion "अभी बाकी काम" को अपने **ख़ुद के stack** (एक ऐरे) पर push करके बदला जा सकता है।
  उदाहरण इसे divide-and-conquer sum के लिए करता है। Phase 10 इसे DFS के लिए करता है।

**व्यावहारिक नियम:** recursion तब इस्तेमाल करें जब समस्या स्वाभाविक रूप से recursive हो (trees, backtracking, divide and conquer)
और depth कम हो (कुछ हज़ार तक)। बड़े n पर सरल linear प्रक्रियाओं के लिए लूप इस्तेमाल करें।

---

# भाग B — Backtracking

<a id="11-pick--not-pick-subsets"></a>
## 11. Pick / not-pick (उपसमुच्चय)

📄 उदाहरण: `examples/10_subsets_pick_not_pick.c`

n वस्तुओं के **सभी उपसमुच्चय** बनाने के लिए, हर वस्तु पर एक हाँ/नहीं निर्णय लें:

```mermaid
flowchart TD
    R["शुरू: {}<br/>वस्तु 1 तय करें"] -- 1 लें --> A["{1}<br/>वस्तु 2 तय करें"]
    R -- 1 छोड़ें --> B["{}<br/>वस्तु 2 तय करें"]
    A -- 2 लें --> C["{1,2}"]
    A -- 2 छोड़ें --> D["{1}"]
    B -- 2 लें --> E["{2}"]
    B -- 2 छोड़ें --> F["{}"]
    C -- 3 लें --> G["{1,2,3}"]
    C -- 3 छोड़ें --> H["{1,2}"]
    D -- 3 लें --> I["{1,3}"]
    D -- 3 छोड़ें --> J["{1}"]
    E -- 3 लें --> K["{2,3}"]
    E -- 3 छोड़ें --> L["{2}"]
    F -- 3 लें --> M["{3}"]
    F -- 3 छोड़ें --> N["{}"]
```

```c
void subsets(int i) {
    if (i == n) { print(chosen); return; }   // सभी n निर्णय हो गए
    chosen[k++] = a[i];  subsets(i + 1);     // a[i] लें
    k--;                 subsets(i + 1);     // मत लें (पहले लेना पूर्ववत करें)
}
```

**2ⁿ पत्तियाँ**, इसलिए समय O(2ⁿ · n) है। यह Phase 2 के bitmask लूप का recursive संस्करण है।
वही tree "कितने उपसमुच्चयों का योग k है?", "क्या किसी उपसमुच्चय का योग k है?", और कई प्रश्नों का उत्तर देता है।

---

<a id="12-what-is-backtracking"></a>
## 12. Backtracking क्या है?

> **Backtracking** = समाधान **कदम दर कदम** बनाएँ। जब एक अधूरा समाधान अब किसी
> मान्य उत्तर तक नहीं ले जा सकता, **आख़िरी कदम पूर्ववत करें** और अगला विकल्प आज़माएँ।

> 🏠 **असल ज़िंदगी का उदाहरण:** भूलभुलैया में घूमना। हर मोड़ पर आप एक रास्ता चुनते हैं। अगर बंद रास्ता आए, तो आप
> आख़िरी मोड़ तक **वापस** चलते हैं और वहाँ दूसरा रास्ता आज़माते हैं। आप कभी पहले से बंद रास्ता
> नहीं खोजते। यही backtracking है, और देखे गए गलियारों पर चॉक के निशान ही `visited` ऐरे है।

सभी अधूरे समाधान मिलकर एक **state-space tree** बनाते हैं। Backtracking इस tree पर depth-first चाल है
जो सफल न हो सकने वाली शाखाओं को **काट (prune)** देती है:

```mermaid
flowchart TD
    R["ख़ाली समाधान"] --> A["विकल्प 1"]
    R --> B["विकल्प 2"]
    R --> C["विकल्प 3"]
    A --> A1["अब तक मान्य"]
    A --> A2["नियम तोड़ता है<br/>PRUNED"]
    A1 --> S1["पूरा समाधान ✔"]
    B --> B1["नियम तोड़ता है<br/>PRUNED"]
    C --> C1["अब तक मान्य"]
    C1 --> C2["बंद रास्ता<br/>वापस जाएँ"]
    style A2 fill:#ffd6d6
    style B1 fill:#ffd6d6
    style C2 fill:#ffd6d6
    style S1 fill:#d6f5d6
```

---

<a id="13-the-backtracking-template"></a>
## 13. Backtracking template

लगभग हर backtracking समाधान का आकार यही होता है:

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
    A["backtrack(state)"] --> B{"पूरा समाधान?"}
    B -- हाँ --> C["दर्ज करें, return"]
    B -- नहीं --> D["हर संभव विकल्प के लिए"]
    D --> E{"क्या यह नियम तोड़ता है?"}
    E -- हाँ --> D
    E -- नहीं --> F["CHOOSE: state पर लागू करें"]
    F --> G["EXPLORE: backtrack(नया state)"]
    G --> H["UN-CHOOSE: state ठीक वैसा ही वापस करें"]
    H --> D
    D -- "कोई विकल्प नहीं बचा" --> I["कॉलर को लौटें"]
```

**किसी भी backtracking समाधान को डिज़ाइन करने के तीन प्रश्न:**
1. हर चरण पर **विकल्प** क्या है? (कौन-सी वस्तु, कौन-सा स्तंभ, कौन-सा अंक, कौन-सी दिशा)
2. क्या चीज़ विकल्प को **अमान्य** बनाती है? (वही आपकी pruning है)
3. समाधान कब **पूरा** होता है?

---

<a id="14-permutations"></a>
## 14. क्रमचय (Permutations)

📄 उदाहरण: `examples/11_permutations.c`

सभी n! क्रम। दो मानक तरीके हैं:

| तरीका | विचार | पूर्ववत चरण |
|--------|------|-----------|
| `used[]` ऐरे | स्थान `pos` को किसी भी अब तक न इस्तेमाल हुई वस्तु से भरें | `used[i] = 0` |
| swapping | `a[pos]` को हर `a[i]` (i ≥ pos) से स्वैप करें, फिर `pos + 1` पर recurse | वापस स्वैप |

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

> 🏠 **असल ज़िंदगी का उदाहरण:** 3 मेहमानों को 3 कुर्सियों पर बिठाना। कुर्सी 1 के 3 विकल्प, फिर कुर्सी 2 के बचे हुए
> मेहमानों में से 2, और कुर्सी 3 को जो बचा: 3 × 2 × 1 = 6 व्यवस्थाएँ।

समय: O(n · n!)। इसे सिर्फ़ लगभग n ≤ 10 के लिए इस्तेमाल करें।

---

<a id="15-combinations"></a>
## 15. संयोजन (Combinations)

📄 उदाहरण: `examples/12_combinations.c`, `examples/13_combination_sum.c`

n में से k चुनने के लिए जहाँ **क्रम मायने नहीं रखता**, {1,2} और {2,1} दोनों बनाने से बचने के लिए
**हमेशा बढ़ते क्रम में चुनें**: x चुनने के बाद, अगला चुनाव x + 1 से शुरू होता है।

| प्रश्न | अगला शुरुआती index | क्यों |
|---------|------------------|-----|
| संयोजन (हर वस्तु एक बार) | `i + 1` | वस्तुएँ दोहरा नहीं सकतीं |
| combination sum (असीमित पुनः उपयोग) | `i` | वही वस्तु फिर चुनी जा सकती है |
| डुप्लिकेट वाले उपसमुच्चय / comb. sum II | `i + 1`, और बराबर पड़ोसी छोड़ें | देखें खंड 16 |

**Combination sum में pruning:** पहले उम्मीदवार sort करें। जब `c[i] > remaining`, हर बाद का
उम्मीदवार भी बहुत बड़ा है, इसलिए `continue` की बजाय `break` करें।

---

<a id="16-handling-duplicates"></a>
## 16. डुप्लिकेट सँभालना

अगर इनपुट में डुप्लिकेट हैं (जैसे `[1, 2, 2]`), तो साधारण एल्गोरिदम दोहराए उत्तर देते हैं ({1,2} दो बार)।
सुधार:

1. इनपुट को **sort** करें ताकि बराबर मान पास-पास हों।
2. एक स्तर के विकल्पों के लूप में, **उसी स्तर पर पिछले मान के बराबर मान छोड़ें**:

```c
for (int i = start; i < n; i++) {
    if (i > start && a[i] == a[i - 1]) continue;   // इस स्तर पर समान मान पहले ही आज़माया जा चुका
    ...
}
```

```mermaid
flowchart TD
    R["स्तर: अगला तत्व चुनें<br/>1, 2, 2' में से"] --> A["1"]
    R --> B["2"]
    R --> C["2' (उसी स्तर पर 2 जैसा मान)<br/>छोड़ा"]
    B --> B1["2, 2'<br/>(अनुमत: गहरा स्तर)"]
    style C fill:#ffd6d6
```

नियम डुप्लिकेट को **भाई-बहनों के बीच** (समान स्तर) छोड़ता है, रास्ते के साथ नहीं। इसलिए [2, 2] अब भी एक बार बनता है।
डुप्लिकेट वाले क्रमचयों के लिए: `a[i]` छोड़ें अगर वह `a[i−1]` के बराबर है और `a[i−1]` अभी इस्तेमाल **नहीं** हो रहा।

---

<a id="17-n-queens-and-sudoku"></a>
## 17. N-Queens और Sudoku

📄 उदाहरण: `examples/14_n_queens.c`, `examples/15_sudoku_solver.c`

### N-Queens

N × N बोर्ड पर N रानियाँ ऐसे रखें कि कोई दो एक-दूसरे पर हमला न करें।
**हर पंक्ति में एक रानी** रखें, हर स्तंभ आज़माते हुए। स्थान सुरक्षित है अगर उसका स्तंभ और दोनों विकर्ण ख़ाली हों:

| रेखा | उसके साथ स्थिर | ऐरे |
|------|------------------|-------|
| स्तंभ | c | `col[c]` |
| "/" विकर्ण | r + c | `diag1[r + c]` |
| "\\" विकर्ण | r − c (N−1 से खिसकाएँ ताकि ≥ 0 हो) | `diag2[r − c + N − 1]` |

ये तीन ऐरे हर सुरक्षा जाँच को **O(1)** बनाते हैं। समाधानों की संख्या: N=4 → 2, N=8 → 92, N=10 → 724 (उदाहरण से जाँचा)।

```
 . Q . .        4-Queens, 2 समाधानों में से एक
 . . . Q
 Q . . .
 . . Q .
```

### Sudoku

एक ख़ाली cell खोजें, उसकी पंक्ति, स्तंभ और box से अनुमत हर अंक आज़माएँ, recurse करें, और विफल होने पर मिटाएँ।

```mermaid
flowchart TD
    A["solve()"] --> B{"कोई ख़ाली cell?"}
    B -- नहीं --> C["हल हो गया: true लौटाएँ"]
    B -- हाँ --> D["सबसे कम अनुमत अंकों वाला<br/>ख़ाली cell चुनें"]
    D --> E["हर अनुमत अंक d के लिए"]
    E --> F["d रखें"]
    F --> G{"solve() सफल?"}
    G -- हाँ --> C
    G -- नहीं --> H["d मिटाएँ"] --> E
    E -- "कोई अंक नहीं बचा" --> I["false लौटाएँ<br/>(कॉलर अपना अगला अंक आज़माता है)"]
```

उदाहरण में इस्तेमाल हुए दो speed-ups:
- **bitmasks** `row_used[r]`, `col_used[c]`, `box_used[b]` "क्या d अनुमत है?" को एक बिट जाँच बना देते हैं (Phase 2)।
- **सबसे बाधित cell पहले** (MRV heuristic): सिर्फ़ 1 विकल्प वाला cell मजबूर है। मजबूर cells पहले भरने से
  tree लाखों nodes से कुछ सौ तक सिकुड़ जाता है।

---

## 18. Grid backtracking

📄 उदाहरण: `examples/16_rat_in_maze.c`, `examples/18_flood_fill.c`

ग्रिड पर, विकल्प **4 दिशाएँ** हैं। दिशा ऐरे (Phase 3) और एक `visited` ऐरे इस्तेमाल करें:

```c
visited[r][c] = 1;                          // चुनें
for (d = 0; d < 4; d++) { ... explore(nr, nc); }
visited[r][c] = 0;                          // un-choose: दूसरे रास्ते इस cell को इस्तेमाल कर सकते हैं
```

| कार्य | Explore के बाद unmark करें? |
|------|-------------------------|
| **सभी रास्ते** सूचीबद्ध करें (rat in a maze, word search) | **हाँ**, क्योंकि cell किसी और रास्ते का हिस्सा हो सकता है |
| **flood fill** / द्वीप गिनना / reachability | **नहीं**, क्योंकि हर cell को कुल मिलाकर सिर्फ़ एक बार देखना है |

दूसरी तरह साधारण DFS है (Phase 10), और O(R·C) में चलती है। पहली तरह घातांकी हो सकती है।

> 🏠 **Flood fill का असल ज़िंदगी का उदाहरण:** MS Paint का paint-bucket tool। किसी क्षेत्र पर क्लिक करने से
> समान रंग का हर जुड़ा pixel नए रंग का हो जाता है। हर pixel अपने पड़ोसियों को रंगता है, जो अपने पड़ोसियों को, जब तक
> कोई सीमा फैलाव न रोक दे।

---

## 19. String backtracking

📄 उदाहरण: `examples/17_generate_parentheses.c`

| प्रश्न | हर चरण पर विकल्प | मान्यता जाँच |
|---------|--------------------|----------------|
| कोष्ठक बनाएँ | `(` या `)` जोड़ें | open < n; close < open |
| फ़ोन अक्षर संयोजन | वर्तमान अंक के लिए एक अक्षर | कोई नहीं |
| पैलिंड्रोम partitioning | अगला टुकड़ा कहाँ ख़त्म हो | टुकड़ा पैलिंड्रोम होना चाहिए |
| IP addresses वापस बनाएँ | अगले हिस्से के लिए 1, 2 या 3 अंक | मान ≤ 255, आगे शून्य नहीं |
| word break (सभी वाक्य) | अगला कौन-सा शब्दकोश शब्द आता है | शब्द यहाँ मेल खाना चाहिए |

**कोष्ठक बनाएँ (n = 2):**

```mermaid
flowchart TD
    R["(ख़ाली)<br/>open=0 close=0"] --> A["(<br/>1,0"]
    A --> B["((<br/>2,0"]
    A --> C["()<br/>1,1"]
    B --> D["(()<br/>2,1"] --> E["(())  ✔"]
    C --> F["()(<br/>2,1"] --> G["()()  ✔"]
```

शुरू में `)` जैसी शाखाएँ कभी बनती ही नहीं, क्योंकि बाधाएँ उन्हें बनने से पहले ही काट देती हैं।
परिणामों की संख्या **Catalan संख्या** है: 1, 1, 2, 5, 14, 42, 132, …

---

## 20. Pruning

Backtracking घातांकी हो सकता है, और **pruning** ही उसे व्यावहारिक बनाती है। Prune करने के तरीके:

| तकनीक | उदाहरण |
|-----------|---------|
| बाधाएँ recurse करने से **पहले** जाँचें, leaf पर नहीं | N-Queens: रखने से पहले स्तंभ/विकर्ण जाँचें |
| **Sort** करें और विकल्प सीमा पार करे तो `break` | combination sum |
| बचा हुआ गिनें: अगर बची वस्तुएँ बची जगहें नहीं भर सकतीं तो रुकें | combinations: `x ≤ n − (k − size) + 1` |
| सीमाएँ: अगर सबसे अच्छा मामला भी वर्तमान सबसे अच्छे को न हरा सके तो रुकें | बराबर उपसमुच्चयों में partition: bucket overflow हो तो रुकें |
| सबसे बाधित विकल्प पहले | Sudoku MRV, graph colouring |
| सममिति | N-Queens: सिर्फ़ पहली पंक्ति का बायाँ आधा हल करें, फिर गिनती दोगुनी करें |

> 🏠 **असल ज़िंदगी का उदाहरण:** 4-अंकों का लॉक कोड खोजना जहाँ आप जानते हैं कि अंकों का योग 10 है। जैसे ही
> पहले दो अंकों का योग 12 हो जाए, आख़िरी दो आज़माने का कोई मतलब नहीं। आपने एक कदम में 100 संयोजन prune कर दिए।

---

## 21. Complexity

| एल्गोरिदम | समय | अतिरिक्त स्थान (stack) |
|-----------|------|---------------------|
| linear recursion (factorial, sum) | O(n) | O(n) |
| halving recursion (binary search, power) | O(log n) | O(log n) |
| Tower of Hanoi | O(2ⁿ) | O(n) |
| naive Fibonacci / stairs | O(φⁿ) ≈ O(1.618ⁿ) | O(n) |
| memoized Fibonacci / stairs | O(n) | O(n) |
| सभी उपसमुच्चय | O(2ⁿ · n) | O(n) |
| सभी क्रमचय | O(n! · n) | O(n) |
| combinations C(n, k) | O(C(n,k) · k) | O(k) |
| N-Queens | ≤ O(n!) (pruning के साथ बहुत कम) | O(n) |
| Sudoku | सबसे बुरा मामला घातांकी, pruning के साथ व्यवहार में बहुत छोटा | O(81) |
| flood fill | O(R · C) | O(R · C) सबसे बुरी गहराई |

**Backtracking एल्गोरिदम का अनुमान कैसे लगाएँ:** (पत्तियों या समाधानों की संख्या) × (हर पत्ती पर काम), जहाँ
पत्तियों की संख्या लगभग (हर चरण के विकल्प)^(गहराई) है।

---

<a id="22-common-mistakes"></a>
## 22. आम ग़लतियाँ

| ग़लती | लक्षण | सुधार |
|---------|---------|-----|
| base case ग़ायब या ग़लत | stack overflow / segfault | सबसे छोटा इनपुट पहले सँभालें |
| इनपुट छोटा नहीं होता | अनंत recursion | हर call base case की ओर बढ़नी चाहिए |
| विकल्प **पूर्ववत** करना भूलना | ग़लत या ग़ायब उत्तर | हर "choose" का एक मेल खाता "un-choose" हो |
| ग़लत क्रम में पूर्ववत | बिगड़ा state | जो किया उसका ठीक उल्टा पूर्ववत करें |
| साझा buffer का **पॉइंटर** उत्तर की तरह सहेजना | सभी सहेजे उत्तर एक जैसे दिखते हैं | दर्ज करते समय वर्तमान समाधान की **प्रति** बनाएँ |
| समान subproblem पर दो बार recurse | घातांकी समय | memoize करें, या एक बार निकालकर सहेजें |
| बड़े इनपुट पर गहरा recursion (n = 10⁶) | क्रैश | iterative संस्करण या स्पष्ट stack इस्तेमाल करें |
| परीक्षणों के बीच global काउंटर reset नहीं | ग़लत कुल | हर call से पहले state reset करें |
| आउटपुट में डुप्लिकेट | दोहराए उत्तर | sort + बराबर siblings छोड़ें (खंड 16) |

**Debugging सुझाव:** एक `depth` पैरामीटर जोड़ें और `"%*s"` indentation प्रिंट करें (जैसे उदाहरण 01 में) ताकि calls का tree दिखे।

---

<a id="23-phase-4-checklist"></a>
## 23. Phase 4 जाँच-सूची

- [ ] किसी भी recursive फ़ंक्शन का base case और recursive case पहचानें
- [ ] `fact(4)` का call stack बनाएँ और बताएँ हर frame में क्या है
- [ ] Leap of faith इस्तेमाल करें: sum/max/reverse/palindrome बिना trace किए recursively लिखें
- [ ] काम call से पहले बनाम बाद आने पर आउटपुट का क्रम अनुमान लगाएँ
- [ ] Fast power, gcd और binary search recursively लिखें
- [ ] Mutual recursion समझाएँ और expression evaluator लिखें
- [ ] fib(5) का recursion tree बनाएँ और memoization जोड़ें
- [ ] Tower of Hanoi हल करें और 2ⁿ − 1 चालें सिद्ध करें
- [ ] स्पष्ट stack के साथ recursion को लूप में बदलें
- [ ] उपसमुच्चय (pick/not-pick), क्रमचय (दो तरीके) और संयोजन बनाएँ
- [ ] Backtracking template याद से लिखें: choose → explore → un-choose
- [ ] Sort + skip-equal-siblings से डुप्लिकेट उत्तर हटाएँ
- [ ] O(1) सुरक्षा जाँच के साथ N-Queens, और bitmasks के साथ Sudoku हल करें
- [ ] Grid backtracking करें और जानें visited cells को कब unmark करना है
- [ ] कम से कम तीन pruning तकनीकें लगाएँ
- [ ] `problems/PROBLEMS.md` के 38 में से कम से कम 30 प्रश्न हल करें

**आगे:** Phase 5 — Searching और Sorting।
