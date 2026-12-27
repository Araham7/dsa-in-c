# फ़ेज़ 1 — अभ्यास प्रश्न (37)

**इस फ़ेज़ का अभ्यास कैसे करें:**
1. हर प्रश्न पहले **काग़ज़ पर** हल करें: गिनती, योग या रिकरेंस लिखें, फिर सरल करें।
2. 15+ मिनट अटके हों तो संकेत देखें।
3. अपना उत्तर `../solutions/SOLUTIONS.md` में जाँचें (हर प्रश्न का पूरा हल)।
4. ज़्यादातर प्रश्नों का `../solutions/` में एक C प्रोग्राम भी है जो iterations **गिनता** है और
   सूत्र को assert करता है। इसे चलाएँ, और n बदलकर ख़ुद वृद्धि देखें।

कठिनाई: 🟢 आसान · 🟡 मध्यम · 🔴 कठिन

| सेक्शन | प्रश्न |
|---------|----------|
| A. परिभाषाएँ और प्रमाण (O, Ω, Θ) | 1 – 6 |
| B. लूप विश्लेषण | 7 – 18 |
| C. रिकरेंस और मास्टर थ्योरम | 19 – 28 |
| D. स्थितियाँ, amortised विश्लेषण | 29 – 31 |
| E. जटिलता सुधारें (कोडिंग) | 32 – 37 |

---

<a id="a-definitions--proofs"></a>
## A. परिभाषाएँ और प्रमाण

<a id="p01--find-the-constants"></a>
### P01 🟢 स्थिरांक खोजें
स्पष्ट c और n₀ देकर सिद्ध करें कि f(n) = 3n² + 5n + 2 O(n²) है। फिर c = 4 के साथ एक वैध जोड़ी खोजें, और दिखाएँ कि c = 3 कभी काम नहीं करेगा।

<details><summary>संकेत</summary>

n ≥ 1 के लिए, हर छोटा पद अधिकतम उसी गुणांक × n² है। c = 4 के लिए n² − 5n − 2 ≥ 0 हल करें।
</details>

📄 `solutions/p01_bigO_constants.c` · उत्तर SOLUTIONS.md में

---

<a id="p02--prove-a-negative"></a>
### P02 🟢 नकारात्मक सिद्ध करें
सिद्ध करें कि n³ O(n²) **नहीं** है।

<details><summary>संकेत</summary>

मान लें स्थिरांक c और n₀ हैं, फिर ऐसा n ≥ n₀ खोजें जो असमिका तोड़ दे।
</details>

---

<a id="p03--exponentials"></a>
### P03 🟡 घातांकीय
क्या 2ⁿ⁺¹ = O(2ⁿ)? क्या 2²ⁿ = O(2ⁿ)? दोनों उत्तर सिद्ध करें।

<details><summary>संकेत</summary>

दोबारा लिखें: 2ⁿ⁺¹ = 2 · 2ⁿ, और 2²ⁿ = (2ⁿ)² = 4ⁿ। 2ⁿ से अनुपात देखें।
</details>

---

<a id="p04--order-by-growth"></a>
### P04 🟡 वृद्धि के क्रम में लगाएँ
सबसे धीमे से सबसे तेज़ बढ़ने वाले तक क्रम में लगाएँ:
`n log n, n^1.5, 2ⁿ, log² n, √n, n!, n, log n, n², 1, nⁿ, 3ⁿ, log log n`

<details><summary>संकेत</summary>

समूह बनाएँ: स्थिरांक, फिर लॉग, फिर बहुपद (घातांक तुलना करें), फिर घातांकीय (आधार तुलना करें), फिर n! और nⁿ। लॉग के अंदर लॉग की घातों की तुलना करें। log n की कोई भी घात n की किसी भी धनात्मक घात से छोटी है।
</details>

📄 `solutions/p04_order_functions.c`

---

<a id="p05--log-bases"></a>
### P05 🟢 लॉग के आधार
सिद्ध करें कि log₂ n = Θ(log₁₀ n)। हम O(log n) बिना आधार के क्यों लिखते हैं, पर कभी "O(2ⁿ) या O(3ⁿ), जो भी" नहीं लिखते?

<details><summary>संकेत</summary>

आधार बदलना: logₐ n = log_b n / log_b a।
</details>

---

<a id="p06--true-or-false"></a>
### P06 🟡 सही या ग़लत?
(a) n² = O(n³) (b) n² = Ω(n³) (c) 2n + 5 = Θ(n) (d) n log n = O(n²)
(e) log(n!) = Θ(n log n) (f) 2ⁿ = O(n¹⁰⁰) (g) f, g ≥ 0 के लिए f + g = Θ(max(f, g))
(h) n^0.001 = Ω(log¹⁰⁰ n) (i) (n+1)! = O(n!) (j) log(n²) = Θ(log n)

<details><summary>संकेत</summary>

(e) के लिए: n! ≤ nⁿ, और n! ≥ (n/2)^(n/2)। (i) के लिए: (n+1)! = (n+1) · n!।
</details>

---

<a id="b-loop-analysis"></a>
## B. लूप विश्लेषण

हर एक के लिए `work()` के चलने की **सटीक गिनती** (या कसी सीमा) दें, फिर Big-O।

### P07 🟢
```c
for (i = 0; i < n; i++) work();
for (j = 0; j < m; j++) work();
```
📄 `solutions/p07_sequential_loops.c`

### P08 🟢
```c
for (i = 0; i < n; i++)
    for (j = 0; j < n; j++) work();
```
📄 `solutions/p08_nested_square.c`

### P09 🟢
```c
for (i = 0; i < n; i++)
    for (j = 0; j < i; j++) work();
```
<details><summary>संकेत</summary>0 + 1 + 2 + … + (n−1)</details>

📄 `solutions/p09_triangular.c`

### P10 🟢
```c
for (i = 1; i < n; i *= 2) work();
// और अगर i *= 3 हो तो?
```
📄 `solutions/p10_doubling_loop.c`

<a id="p11--classic-trap"></a>
### P11 🔴 (पुराना जाल)
```c
for (i = n; i > 0; i /= 2)
    for (j = 0; j < i; j++) work();
```
<details><summary>संकेत</summary>

गुणा न करें। अंदर की गिनतियाँ जोड़ें: n + n/2 + n/4 + …
</details>

📄 `solutions/p11_geometric_inner.c`

### P12 🟡
```c
for (i = 0; i < n; i++)
    for (j = 1; j < n; j *= 2) work();
```
📄 `solutions/p12_n_log_n.c`

### P13 🟡
```c
for (i = 1; i * i <= n; i++) work();

// और:
i = 0; s = 0;
while (s <= n) { i++; s += i; work(); }
```
<details><summary>संकेत</summary>

दूसरे लूप में, i चरणों के बाद s = i(i+1)/2। यह n को कब पार करता है?
</details>

📄 `solutions/p13_sqrt_loop.c`

### P14 🔴
```c
for (i = 1; i <= n; i++)
    for (j = i; j <= n; j += i) work();
```
<details><summary>संकेत</summary>

एक निश्चित i के लिए अंदर का लूप n/i बार चलता है। कुल में हार्मोनिक श्रेणी आती है।
</details>

📄 `solutions/p14_harmonic.c`

### P15 🟡
```c
for (i = 0; i < n; i++)
  for (j = i + 1; j < n; j++)
    for (k = j + 1; k < n; k++) work();
```
<details><summary>संकेत</summary>हर iteration n में से 3 आइटम चुनने का एक तरीका है।</details>

📄 `solutions/p15_triple_increasing.c`

### P16 🟡
```c
int l = 0, r = n - 1;
while (l < r) {
    if (a[l] + a[r] < target) l++;
    else r--;
}
```
<details><summary>संकेत</summary>अंतर r − l पर नज़र रखें।</details>

📄 `solutions/p16_two_pointer_while.c`

### P17 🟢
```c
// ग्रिड में n पंक्तियाँ और m कॉलम हैं
for (i = 0; i < n; i++)
    for (j = 0; j < m; j++) total += grid[i][j];
```
📄 `solutions/p17_two_variables.c`

### P18 🔴
```c
for (i = 2; i < n; i = i * i) work();
```
<details><summary>संकेत</summary>

i के मान लिखें: 2, 4, 16, 256 … k चरणों के बाद i क्या है?
</details>

📄 `solutions/p18_log_log.c`

---

<a id="c-recurrences--master-theorem"></a>
## C. रिकरेंस और मास्टर थ्योरम

<a id="p19p23--solve-exactly-by-iteration"></a>
### P19–P23 🟢🟡 सटीक हल करें (iteration से)
- **P19** T(n) = T(n−1) + 1, T(0) = 0
- **P20** T(n) = T(n−1) + n, T(0) = 0
- **P21** T(n) = 2T(n−1) + 1, T(0) = 0
- **P22** T(n) = T(n/2) + 1, T(1) = 1
- **P23** T(n) = 2T(n/2) + n, T(1) = 1

हर एक के लिए उस रिकरेंस वाला एक एल्गोरिदम भी बताएँ।

<details><summary>संकेत</summary>

3–4 चरण खोलें, सामान्य k-वाँ चरण लिखें, फिर k ऐसा चुनें कि आधार स्थिति तक पहुँचें।
</details>

📄 `solutions/p19_to_p23_recurrences.c`

---

<a id="p24--master-theorem-drill"></a>
### P24 🟡 मास्टर थ्योरम अभ्यास
हर एक हल करें, और बताएँ कौन-सा मामला लागू होता है:
1. T(n) = 2T(n/2) + n  2. T(n) = T(n/2) + 1  3. T(n) = 4T(n/2) + n
4. T(n) = 4T(n/2) + n²  5. T(n) = 4T(n/2) + n³  6. T(n) = 8T(n/2) + n²
7. T(n) = 7T(n/2) + n²  8. T(n) = 3T(n/2) + n  9. T(n) = 2T(n/2) + n log n
10. T(n) = 3T(n/4) + n log n  11. T(n) = 2T(n/4) + √n  12. T(n) = 9T(n/3) + n
13. T(n) = T(2n/3) + 1

<details><summary>संकेत</summary>

पहले log_b a निकालें, फिर उसकी f(n) में n के घातांक से तुलना करें।
</details>

📄 `solutions/p24_master_theorem.c` (एक छोटा मास्टर-थ्योरम कैलकुलेटर)

---

<a id="p25--unequal-split"></a>
### P25 🔴 असमान बँटवारा
T(n) = T(n/3) + T(2n/3) + n। मास्टर थ्योरम क्यों लागू नहीं होता? इसे रिकर्शन ट्री से हल करें।

<details><summary>संकेत</summary>

ट्री के हर स्तर को जोड़ें। सबसे गहरी पत्ती कितनी गहरी है?
</details>

📄 `solutions/p25_unequal_split.c`

---

<a id="p26--change-of-variable"></a>
### P26 🔴 चर बदलना
T(n) = 2T(√n) + log n.

<details><summary>संकेत</summary>

मान लें m = log₂ n और S(m) = T(2ᵐ)।
</details>

📄 `solutions/p26_change_of_variable.c`

---

<a id="p27--how-many-calls-does-naive-fibonacci-make"></a>
### P27 🟡 सीधा Fibonacci कितनी कॉल करता है?
`fib(n)` द्वारा की गई कॉल C(n) का सटीक सूत्र खोजें, जो `fib(n-1) + fib(n-2)` बुलाता है। एक सरल ऊपरी सीमा और कसी वृद्धि दर दें।

<details><summary>संकेत</summary>

C(n) = 1 + C(n−1) + C(n−2)। इसकी तुलना स्वयं Fibonacci संख्याओं से करें।
</details>

📄 `solutions/p27_fib_calls.c`

---

<a id="p28--time-vs-space-of-recursion"></a>
### P28 🟡 रिकर्शन का समय बनाम जगह
समय **और** स्पेस जटिलता दें:
(a) `down(n) { if (n > 0) down(n - 1); }`
(b) `halve(n) { if (n > 1) halve(n / 2); }`
(c) सीधा `fib(n)`

<details><summary>संकेत</summary>

जगह = **एक साथ** स्टैक पर फ़्रेमों की अधिकतम संख्या। fib के लिए सोचें एक साथ कितनी कॉल सक्रिय हैं।
</details>

📄 `solutions/p28_space_depth.c`

---

<a id="d-cases--amortised-analysis"></a>
## D. स्थितियाँ और amortised विश्लेषण

<a id="p29--insertion-sort-best-worst-average"></a>
### P29 🟡 Insertion sort: सबसे अच्छी, सबसे बुरी, औसत
Insertion sort (a) क्रमबद्ध ऐरे, (b) उलटे क्रमबद्ध ऐरे, (c) रैंडम ऐरे पर कितनी तुलनाएँ करता है, गिनें।

```c
for (i = 1; i < n; i++) {
    key = a[i]; j = i - 1;
    while (j >= 0 && a[j] > key) { a[j+1] = a[j]; j--; }
    a[j+1] = key;
}
```
<details><summary>संकेत</summary>

औसतन, key अपने से पहले के आधे एलिमेंट पार करती है।
</details>

📄 `solutions/p29_insertion_sort_cases.c`

---

<a id="p30--growth-policy-of-a-dynamic-array"></a>
### P30 🟡 डायनेमिक ऐरे की वृद्धि नीति
एक डायनेमिक ऐरे भर जाने पर क्षमता एक स्थिरांक **+k** से बढ़ाता है। दिखाएँ कि n push Θ(n²/k) कॉपी लेते हैं। ×2 वृद्धि से तुलना करें।

<details><summary>संकेत</summary>

कॉपी आकार k, 2k, 3k, … पर होती हैं। इन्हें जोड़ें।
</details>

📄 `solutions/p30_growth_policies.c`

---

<a id="p31--binary-counter"></a>
### P31 🔴 बाइनरी काउंटर
बाइनरी काउंटर बढ़ाने पर पीछे के सभी 1 → 0 पलटते हैं और फिर एक 0 → 1। एक वृद्धि लगभग log n बिट पलट सकती है। सिद्ध करें कि n वृद्धियाँ कुल 2n से कम बिट पलटती हैं (यानी हर वृद्धि O(1) amortised है)।

<details><summary>संकेत</summary>

बिट 0 कितनी बार पलटता है? बिट 1? बिट k?
</details>

📄 `solutions/p31_binary_counter.c`

---

<a id="e-improve-the-complexity-coding"></a>
## E. जटिलता सुधारें (कोडिंग)

<a id="p32--pair-with-a-given-sum-sorted-array"></a>
### P32 🟡 दिए गए योग वाली जोड़ी (क्रमबद्ध ऐरे)
तय करें कि दो एलिमेंटों का योग `target` है या नहीं। पहले O(n²) संस्करण लिखें, फिर O(n) संस्करण। दोनों के चरण गिनें।

<details><summary>संकेत</summary>

टू पॉइंटर इस्तेमाल करें। योग बहुत छोटा हो तो बाएँ पॉइंटर को दाएँ खिसकाएँ।
</details>

📄 `solutions/p32_pair_sum.c`

---

<a id="p33--find-a-duplicate"></a>
### P33 🟡 डुप्लिकेट खोजें
n+1 पूर्णांकों के ऐरे में, हर एक 1..n में, कम से कम एक डुप्लिकेट है। O(1) जगह के साथ O(n²) हल, एक O(n log n) हल, और O(n) जगह के साथ O(n) हल दें।

<details><summary>संकेत</summary>

Brute force; सॉर्टिंग बराबर मानों को पास लाती है; एक `seen[]` ऐरे।
</details>

📄 `solutions/p33_find_duplicate.c`

---

<a id="p34--count-primes-up-to-n"></a>
### P34 🟡 N तक अभाज्य संख्याएँ गिनें
N तक की अभाज्य संख्याएँ तीन तरीकों से गिनें: k−1 तक trial division, √k तक trial division, और Sieve of Eratosthenes। N = 20,000 के लिए चरण संख्या की तुलना करें।

<details><summary>संकेत</summary>

Sieve में, हर अभाज्य p के लिए p², p² + p, p² + 2p, … काटें
</details>

📄 `solutions/p34_count_primes.c`

---

<a id="p35--range-sum-queries"></a>
### P35 🟡 रेंज योग प्रश्न
n संख्याएँ और q प्रश्न "a[l..r] का योग" दिए हैं, एक O(n·q) हल और एक O(n + q) हल दें।

<details><summary>संकेत</summary>

P[i] = a[0] + … + a[i−1] पहले से निकालें। फिर sum(l..r) = P[r+1] − P[l]।
</details>

📄 `solutions/p35_range_sums.c`

---

<a id="p36--the-fast-power-that-isnt"></a>
### P36 🔴 "तेज़" power जो तेज़ नहीं है
```c
long long power(long long x, int n) {
    if (n == 0) return 1;
    if (n % 2 == 0) return power(x, n/2) * power(x, n/2);
    return x * power(x, n/2) * power(x, n/2);
}
```
इसका रिकरेंस और जटिलता लिखें। इसे ठीक करें ताकि यह Θ(log n) हो।

<details><summary>संकेत</summary>

हर कॉल कितनी रिकर्सिव कॉल करता है?
</details>

📄 `solutions/p36_fast_power_bug.c`

---

<a id="p37--constraints--complexity"></a>
### P37 🟢 सीमाएँ → जटिलता
मान लें लगभग 10⁸ सरल ऑपरेशन प्रति सेकंड और 1-सेकंड सीमा। n = 10, 20, 80, 400, 5000, 10⁶, 10⁸, 10¹⁵, 10¹⁸ के लिए सबसे महँगी कौन-सी जटिलता चल सकती है?

<details><summary>संकेत</summary>

n को हर उम्मीदवार में डालें (n!, n·2ⁿ, n⁴, n³, n², n log n, n, √n, log n) और सबसे महँगा वह रखें जो ≤ 10⁸ रहे।
</details>

📄 `solutions/p37_constraints.c`

---

<a id="-done"></a>
### ✅ पूरा हुआ?
अगर इनमें से 30+ बिना संकेत के कर सकें, तो आप **फ़ेज़ 2 — गणित और बिट मैनिपुलेशन** के लिए तैयार हैं।
