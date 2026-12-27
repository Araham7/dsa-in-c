# ফেজ 1 — অনুশীলনী সমস্যা (37)

**এই ফেজ কীভাবে অনুশীলন করবে:**
1. প্রতিটি সমস্যা আগে **কাগজে** সমাধান করো: গণনা, যোগফল বা রিকারেন্স লেখো, তারপর সরল করো।
2. 15+ মিনিট আটকে থাকলে ইঙ্গিত দেখো।
3. নিজের উত্তর `../solutions/SOLUTIONS.md`-এ মেলাও (প্রতিটি সমস্যার পূর্ণ সমাধান)।
4. বেশিরভাগ সমস্যার `../solutions/`-এ একটি C প্রোগ্রামও আছে যা iteration **গোনে** আর
   সূত্রটা assert করে। চালাও, আর n বদলে নিজে বৃদ্ধি দেখো।

কাঠিন্য: 🟢 সহজ · 🟡 মাঝারি · 🔴 কঠিন

| অংশ | সমস্যা |
|---------|----------|
| A. সংজ্ঞা ও প্রমাণ (O, Ω, Θ) | 1 – 6 |
| B. লুপ বিশ্লেষণ | 7 – 18 |
| C. রিকারেন্স ও মাস্টার থিওরেম | 19 – 28 |
| D. ক্ষেত্র, amortised বিশ্লেষণ | 29 – 31 |
| E. জটিলতা উন্নত করো (কোডিং) | 32 – 37 |

---

<a id="a-definitions--proofs"></a>
## A. সংজ্ঞা ও প্রমাণ

<a id="p01--find-the-constants"></a>
### P01 🟢 ধ্রুবক খোঁজো
স্পষ্ট c ও n₀ দিয়ে প্রমাণ করো f(n) = 3n² + 5n + 2 হলো O(n²)। তারপর c = 4 দিয়ে একটা বৈধ জোড়া খোঁজো, আর দেখাও c = 3 কখনো কাজ করবে না।

<details><summary>ইঙ্গিত</summary>

n ≥ 1-এ প্রতিটি নিম্নক্রমের পদ সর্বোচ্চ সেই সহগ × n²। c = 4-এর জন্য n² − 5n − 2 ≥ 0 সমাধান করো।
</details>

📄 `solutions/p01_bigO_constants.c` · উত্তর SOLUTIONS.md-এ

---

<a id="p02--prove-a-negative"></a>
### P02 🟢 নেতিবাচক প্রমাণ করো
প্রমাণ করো n³ O(n²) **নয়**।

<details><summary>ইঙ্গিত</summary>

ধরো ধ্রুবক c আর n₀ আছে, তারপর এমন n ≥ n₀ খোঁজো যা অসমতা ভাঙে।
</details>

---

<a id="p03--exponentials"></a>
### P03 🟡 সূচকীয়
2ⁿ⁺¹ = O(2ⁿ)? 2²ⁿ = O(2ⁿ)? দুটো উত্তরই প্রমাণ করো।

<details><summary>ইঙ্গিত</summary>

আবার লেখো: 2ⁿ⁺¹ = 2 · 2ⁿ, আর 2²ⁿ = (2ⁿ)² = 4ⁿ। 2ⁿ-এর সাথে অনুপাত দেখো।
</details>

---

<a id="p04--order-by-growth"></a>
### P04 🟡 বৃদ্ধির ক্রমে সাজাও
সবচেয়ে ধীর থেকে সবচেয়ে দ্রুত বৃদ্ধি অনুযায়ী সাজাও:
`n log n, n^1.5, 2ⁿ, log² n, √n, n!, n, log n, n², 1, nⁿ, 3ⁿ, log log n`

<details><summary>ইঙ্গিত</summary>

দল বানাও: ধ্রুবক, তারপর লগ, তারপর বহুপদী (সূচক তুলনা), তারপর সূচকীয় (ভিত্তি তুলনা), তারপর n! ও nⁿ। লগের মধ্যে লগের ঘাত তুলনা করো। log n-এর যেকোনো ঘাত n-এর যেকোনো ধনাত্মক ঘাতের চেয়ে ছোট।
</details>

📄 `solutions/p04_order_functions.c`

---

<a id="p05--log-bases"></a>
### P05 🟢 লগের ভিত্তি
প্রমাণ করো log₂ n = Θ(log₁₀ n)। আমরা O(log n) ভিত্তি ছাড়া কেন লিখি, কিন্তু কখনো "O(2ⁿ) বা O(3ⁿ), যেটাই হোক" লিখি না?

<details><summary>ইঙ্গিত</summary>

ভিত্তি পরিবর্তন: logₐ n = log_b n / log_b a।
</details>

---

<a id="p06--true-or-false"></a>
### P06 🟡 সত্য না মিথ্যা?
(a) n² = O(n³) (b) n² = Ω(n³) (c) 2n + 5 = Θ(n) (d) n log n = O(n²)
(e) log(n!) = Θ(n log n) (f) 2ⁿ = O(n¹⁰⁰) (g) f, g ≥ 0-এ f + g = Θ(max(f, g))
(h) n^0.001 = Ω(log¹⁰⁰ n) (i) (n+1)! = O(n!) (j) log(n²) = Θ(log n)

<details><summary>ইঙ্গিত</summary>

(e)-এর জন্য: n! ≤ nⁿ, আর n! ≥ (n/2)^(n/2)। (i)-এর জন্য: (n+1)! = (n+1) · n!।
</details>

---

<a id="b-loop-analysis"></a>
## B. লুপ বিশ্লেষণ

প্রতিটির জন্য `work()` চলার **সঠিক গণনা** (বা আঁটসাঁট সীমা) দাও, তারপর Big-O।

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
<details><summary>ইঙ্গিত</summary>0 + 1 + 2 + … + (n−1)</details>

📄 `solutions/p09_triangular.c`

### P10 🟢
```c
for (i = 1; i < n; i *= 2) work();
// আর যদি i *= 3 হয়?
```
📄 `solutions/p10_doubling_loop.c`

<a id="p11--classic-trap"></a>
### P11 🔴 (চিরাচরিত ফাঁদ)
```c
for (i = n; i > 0; i /= 2)
    for (j = 0; j < i; j++) work();
```
<details><summary>ইঙ্গিত</summary>

গুণ কোরো না। ভেতরের গণনাগুলো যোগ করো: n + n/2 + n/4 + …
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

// এবং:
i = 0; s = 0;
while (s <= n) { i++; s += i; work(); }
```
<details><summary>ইঙ্গিত</summary>

দ্বিতীয় লুপে i ধাপের পর s = i(i+1)/2। এটা কখন n ছাড়ায়?
</details>

📄 `solutions/p13_sqrt_loop.c`

### P14 🔴
```c
for (i = 1; i <= n; i++)
    for (j = i; j <= n; j += i) work();
```
<details><summary>ইঙ্গিত</summary>

নির্দিষ্ট i-এ ভেতরের লুপ চলে n/i বার। মোটে হারমোনিক ধারা আসে।
</details>

📄 `solutions/p14_harmonic.c`

### P15 🟡
```c
for (i = 0; i < n; i++)
  for (j = i + 1; j < n; j++)
    for (k = j + 1; k < n; k++) work();
```
<details><summary>ইঙ্গিত</summary>প্রতিটি iteration n-এর মধ্যে 3টি আইটেম বাছার একটি উপায়।</details>

📄 `solutions/p15_triple_increasing.c`

### P16 🟡
```c
int l = 0, r = n - 1;
while (l < r) {
    if (a[l] + a[r] < target) l++;
    else r--;
}
```
<details><summary>ইঙ্গিত</summary>ফাঁক r − l-এর দিকে নজর রাখো।</details>

📄 `solutions/p16_two_pointer_while.c`

### P17 🟢
```c
// গ্রিডে n সারি আর m কলাম
for (i = 0; i < n; i++)
    for (j = 0; j < m; j++) total += grid[i][j];
```
📄 `solutions/p17_two_variables.c`

### P18 🔴
```c
for (i = 2; i < n; i = i * i) work();
```
<details><summary>ইঙ্গিত</summary>

i-এর মান লেখো: 2, 4, 16, 256 … k ধাপের পর i কত?
</details>

📄 `solutions/p18_log_log.c`

---

<a id="c-recurrences--master-theorem"></a>
## C. রিকারেন্স ও মাস্টার থিওরেম

<a id="p19p23--solve-exactly-by-iteration"></a>
### P19–P23 🟢🟡 সঠিকভাবে সমাধান (iteration দিয়ে)
- **P19** T(n) = T(n−1) + 1, T(0) = 0
- **P20** T(n) = T(n−1) + n, T(0) = 0
- **P21** T(n) = 2T(n−1) + 1, T(0) = 0
- **P22** T(n) = T(n/2) + 1, T(1) = 1
- **P23** T(n) = 2T(n/2) + n, T(1) = 1

প্রতিটির জন্য সেই রিকারেন্সের একটি অ্যালগরিদমও বলো।

<details><summary>ইঙ্গিত</summary>

3–4 ধাপ খোলো, সাধারণ k-তম ধাপ লেখো, তারপর k এমন বাছো যাতে বেস কেসে পৌঁছাও।
</details>

📄 `solutions/p19_to_p23_recurrences.c`

---

<a id="p24--master-theorem-drill"></a>
### P24 🟡 মাস্টার থিওরেম অনুশীলন
প্রতিটি সমাধান করো, আর বলো কোন ক্ষেত্র খাটে:
1. T(n) = 2T(n/2) + n  2. T(n) = T(n/2) + 1  3. T(n) = 4T(n/2) + n
4. T(n) = 4T(n/2) + n²  5. T(n) = 4T(n/2) + n³  6. T(n) = 8T(n/2) + n²
7. T(n) = 7T(n/2) + n²  8. T(n) = 3T(n/2) + n  9. T(n) = 2T(n/2) + n log n
10. T(n) = 3T(n/4) + n log n  11. T(n) = 2T(n/4) + √n  12. T(n) = 9T(n/3) + n
13. T(n) = T(2n/3) + 1

<details><summary>ইঙ্গিত</summary>

আগে log_b a বের করো, তারপর f(n)-এ n-এর সূচকের সাথে তুলনা করো।
</details>

📄 `solutions/p24_master_theorem.c` (একটি ছোট মাস্টার-থিওরেম ক্যালকুলেটর)

---

<a id="p25--unequal-split"></a>
### P25 🔴 অসমান ভাগ
T(n) = T(n/3) + T(2n/3) + n। মাস্টার থিওরেম কেন খাটে না? রিকার্শন ট্রি দিয়ে সমাধান করো।

<details><summary>ইঙ্গিত</summary>

ট্রির প্রতিটি স্তর যোগ করো। সবচেয়ে গভীর পাতা কত গভীর?
</details>

📄 `solutions/p25_unequal_split.c`

---

<a id="p26--change-of-variable"></a>
### P26 🔴 চলক পরিবর্তন
T(n) = 2T(√n) + log n.

<details><summary>ইঙ্গিত</summary>

ধরো m = log₂ n আর S(m) = T(2ᵐ)।
</details>

📄 `solutions/p26_change_of_variable.c`

---

<a id="p27--how-many-calls-does-naive-fibonacci-make"></a>
### P27 🟡 সাধারণ Fibonacci কতগুলো কল করে?
`fib(n)`-এর কলের সংখ্যা C(n)-এর সঠিক সূত্র খোঁজো, যা `fib(n-1) + fib(n-2)` ডাকে। একটি সরল ঊর্ধ্বসীমা আর আঁটসাঁট বৃদ্ধির হার দাও।

<details><summary>ইঙ্গিত</summary>

C(n) = 1 + C(n−1) + C(n−2)। একে Fibonacci সংখ্যার সাথে তুলনা করো।
</details>

📄 `solutions/p27_fib_calls.c`

---

<a id="p28--time-vs-space-of-recursion"></a>
### P28 🟡 রিকার্শনের সময় বনাম জায়গা
সময় **এবং** স্পেস জটিলতা দাও:
(a) `down(n) { if (n > 0) down(n - 1); }`
(b) `halve(n) { if (n > 1) halve(n / 2); }`
(c) সাধারণ `fib(n)`

<details><summary>ইঙ্গিত</summary>

জায়গা = **একই সময়ে** স্ট্যাকে ফ্রেমের সর্বোচ্চ সংখ্যা। fib-এর ক্ষেত্রে ভাবো একসাথে কতগুলো কল সক্রিয়।
</details>

📄 `solutions/p28_space_depth.c`

---

<a id="d-cases--amortised-analysis"></a>
## D. ক্ষেত্র ও amortised বিশ্লেষণ

<a id="p29--insertion-sort-best-worst-average"></a>
### P29 🟡 Insertion sort: সেরা, সবচেয়ে খারাপ, গড়
Insertion sort (a) সাজানো অ্যারে, (b) উল্টো সাজানো অ্যারে, (c) এলোমেলো অ্যারেতে কতগুলো তুলনা করে, গোনো।

```c
for (i = 1; i < n; i++) {
    key = a[i]; j = i - 1;
    while (j >= 0 && a[j] > key) { a[j+1] = a[j]; j--; }
    a[j+1] = key;
}
```
<details><summary>ইঙ্গিত</summary>

গড়ে key তার আগের অর্ধেক এলিমেন্ট পেরোয়।
</details>

📄 `solutions/p29_insertion_sort_cases.c`

---

<a id="p30--growth-policy-of-a-dynamic-array"></a>
### P30 🟡 ডায়নামিক অ্যারের বৃদ্ধি নীতি
একটি ডায়নামিক অ্যারে ভরে গেলে ক্ষমতা ধ্রুবক **+k** বাড়ায়। দেখাও n push-এ Θ(n²/k) কপি লাগে। ×2 বৃদ্ধির সাথে তুলনা করো।

<details><summary>ইঙ্গিত</summary>

কপি হয় আকার k, 2k, 3k, …-এ। যোগ করো।
</details>

📄 `solutions/p30_growth_policies.c`

---

<a id="p31--binary-counter"></a>
### P31 🔴 বাইনারি কাউন্টার
বাইনারি কাউন্টার বাড়ালে পেছনের সব 1 → 0 হয়, তারপর একটি 0 → 1। একটি বৃদ্ধিতে প্রায় log n বিট উল্টাতে পারে। প্রমাণ করো n বৃদ্ধিতে মোট 2n-এর কম বিট উল্টায় (মানে প্রতিটি বৃদ্ধি O(1) amortised)।

<details><summary>ইঙ্গিত</summary>

বিট 0 কতবার উল্টায়? বিট 1? বিট k?
</details>

📄 `solutions/p31_binary_counter.c`

---

<a id="e-improve-the-complexity-coding"></a>
## E. জটিলতা উন্নত করো (কোডিং)

<a id="p32--pair-with-a-given-sum-sorted-array"></a>
### P32 🟡 নির্দিষ্ট যোগফলের জোড়া (সাজানো অ্যারে)
দুটি এলিমেন্টের যোগফল `target` কিনা ঠিক করো। আগে O(n²) সংস্করণ লেখো, তারপর O(n)। দুটোর ধাপ গোনো।

<details><summary>ইঙ্গিত</summary>

টু পয়েন্টার ব্যবহার করো। যোগফল খুব ছোট হলে বাঁ পয়েন্টার ডানে সরাও।
</details>

📄 `solutions/p32_pair_sum.c`

---

<a id="p33--find-a-duplicate"></a>
### P33 🟡 পুনরাবৃত্তি খোঁজো
n+1টি পূর্ণসংখ্যার অ্যারেতে, প্রতিটি 1..n-এ, অন্তত একটি পুনরাবৃত্তি আছে। O(1) জায়গায় O(n²) সমাধান, একটি O(n log n) সমাধান, আর O(n) জায়গায় O(n) সমাধান দাও।

<details><summary>ইঙ্গিত</summary>

Brute force; sorting সমান মানগুলো পাশাপাশি আনে; একটি `seen[]` অ্যারে।
</details>

📄 `solutions/p33_find_duplicate.c`

---

<a id="p34--count-primes-up-to-n"></a>
### P34 🟡 N পর্যন্ত মৌলিক সংখ্যা গোনো
N পর্যন্ত মৌলিক সংখ্যা তিনভাবে গোনো: k−1 পর্যন্ত trial division, √k পর্যন্ত trial division, আর Sieve of Eratosthenes। N = 20,000-এ ধাপ সংখ্যা তুলনা করো।

<details><summary>ইঙ্গিত</summary>

Sieve-এ প্রতিটি মৌলিক p-এর জন্য p², p² + p, p² + 2p, … কেটে দাও
</details>

📄 `solutions/p34_count_primes.c`

---

<a id="p35--range-sum-queries"></a>
### P35 🟡 রেঞ্জ যোগফল প্রশ্ন
n-টি সংখ্যা আর q-টি প্রশ্ন "a[l..r]-এর যোগফল" দেওয়া, একটি O(n·q) আর একটি O(n + q) সমাধান দাও।

<details><summary>ইঙ্গিত</summary>

P[i] = a[0] + … + a[i−1] আগে থেকে বের করো। তারপর sum(l..r) = P[r+1] − P[l]।
</details>

📄 `solutions/p35_range_sums.c`

---

<a id="p36--the-fast-power-that-isnt"></a>
### P36 🔴 "দ্রুত" power যা দ্রুত নয়
```c
long long power(long long x, int n) {
    if (n == 0) return 1;
    if (n % 2 == 0) return power(x, n/2) * power(x, n/2);
    return x * power(x, n/2) * power(x, n/2);
}
```
এর রিকারেন্স আর জটিলতা লেখো। ঠিক করো যাতে Θ(log n) হয়।

<details><summary>ইঙ্গিত</summary>

প্রতিটি কল কতগুলো রিকার্সিভ কল করে?
</details>

📄 `solutions/p36_fast_power_bug.c`

---

<a id="p37--constraints--complexity"></a>
### P37 🟢 সীমাবদ্ধতা → জটিলতা
ধরো প্রতি সেকেন্ডে প্রায় 10⁸টি সরল অপারেশন আর 1 সেকেন্ডের সীমা। n = 10, 20, 80, 400, 5000, 10⁶, 10⁸, 10¹⁵, 10¹⁸-এ সবচেয়ে ব্যয়বহুল কোন জটিলতা চলবে?

<details><summary>ইঙ্গিত</summary>

n প্রতিটি প্রার্থীতে বসাও (n!, n·2ⁿ, n⁴, n³, n², n log n, n, √n, log n) আর সবচেয়ে ব্যয়বহুলটা রাখো যা ≤ 10⁸ থাকে।
</details>

📄 `solutions/p37_constraints.c`

---

<a id="-done"></a>
### ✅ শেষ?
এগুলোর 30+ ইঙ্গিত ছাড়া পারলে তুমি **ফেজ 2 — গণিত ও বিট ম্যানিপুলেশন**-এর জন্য প্রস্তুত।
