# ফেজ 0 — অনুশীলনী সমস্যা (36)

**অনুশীলনের নিয়ম:**
1. প্রতিটি সমস্যা আগে নিজে চেষ্টা করো। `my_p01.c`-এর মতো নতুন ফাইলে লেখো।
2. 20 মিনিট আটকে? **ইঙ্গিত** খোলো। আরও 20 মিনিট পরেও আটকে? **পদ্ধতি** খোলো।
3. তবেই `../solutions/`-এ পুরো সমাধান পড়ো।
4. প্রতিটি সমাধানের `main`-এ `assert` টেস্ট আছে। সেগুলো নিজের ফাইলে কপি করো আর পাস করাও।
5. নিজের কোড `valgrind --leak-check=full`-এ চালাও। সেটা যেন 0 ত্রুটি আর কোনো লিক না দেখায়।

কাঠিন্য: 🟢 সহজ · 🟡 মাঝারি · 🔴 কঠিন (এই ফেজের হিসেবে)

| অংশ | সমস্যা |
|---------|----------|
| A. পয়েন্টারের মূল বিষয় | 1 – 6 |
| B. অ্যারে ও পয়েন্টার পাটিগণিত | 7 – 14 |
| C. স্ট্রিং | 15 – 22 |
| D. ডাবল পয়েন্টার ও 2D অ্যারে | 23 – 26 |
| E. স্ট্রাকচার ও লিংকড নোড | 27 – 30 |
| F. ডায়নামিক মেমরি | 31 – 33 |
| G. ফাংশন পয়েন্টার ও `void *` | 34 – 36 |

---

<a id="a-pointer-basics"></a>
## A. পয়েন্টারের মূল বিষয়

<a id="p01--swap-two-integers"></a>
### P01 🟢 দুটি পূর্ণসংখ্যা অদলবদল
`void swap(int *a, int *b)` লেখো। বোনাস: XOR দিয়ে অস্থায়ী ভেরিয়েবল ছাড়া অদলবদল করো, আর ব্যাখ্যা করো দুটো পয়েন্টার একই ভেরিয়েবল নির্দেশ করলে কী গোলমাল হয়।

**উদাহরণ:** `x=3, y=8` → `x=8, y=3`

<details><summary>ইঙ্গিত</summary>

`*a` অস্থায়ীতে রাখো, `*b`-কে `*a`-তে কপি করো, তারপর অস্থায়ীকে `*b`-তে। XOR-এর জন্য: `a ^= b; b ^= a; a ^= b;`
</details>
<details><summary>পদ্ধতি</summary>

ঠিকানা পাঠাও যাতে ফাংশন কলারের ভেরিয়েবলে লিখতে পারে। একই ঠিকানায় XOR অদলবদল `x ^ x = 0` দেয়, যা মান মুছে ফেলে, তাই `if (a == b) return;` দিয়ে আটকাতে হয়।
</details>

📄 সমাধান: `solutions/p01_swap.c`

---

<a id="p02--several-results-from-one-function"></a>
### P02 🟢 একটি ফাংশন থেকে একাধিক ফল
`int calc(int a, int b, int *sum, int *diff, int *prod, double *quot)` লেখো। এটা চারটি ফলই ভরে আর `b == 0` হলে `0` ফেরত দেয় (তখন ভাগফল অসংজ্ঞায়িত), নইলে `1`।

**উদাহরণ:** `7, 2` → যোগফল 9, বিয়োগফল 5, গুণফল 14, ভাগফল 3.50

<details><summary>ইঙ্গিত</summary>

প্রতিটি পয়েন্টারের মাধ্যমে লেখো: `*sum = a + b;`। আসল ভাগের জন্য কাস্ট করো: `(double)a / b`।
</details>
<details><summary>পদ্ধতি</summary>

এটা *আউটপুট প্যারামিটার* প্যাটার্ন। ফেরত মান সফলতা বা ব্যর্থতা জানায়, আর পয়েন্টারগুলো ফল বহন করে। পরের সব ডেটা স্ট্রাকচার এই ধারা মানে (`int stack_pop(Stack *s, int *out)`)।
</details>

📄 সমাধান: `solutions/p02_output_params.c`

---

<a id="p03--traverse-with-a-pointer-only"></a>
### P03 🟢 শুধু পয়েন্টার দিয়ে ট্রাভার্স
`int arr[5]`-এর প্রতিটি এলিমেন্টের ঠিকানা ও মান পয়েন্টার দিয়ে প্রিন্ট করো, **`[]` ছাড়া**। তারপর যাচাই করো পরপর ঠিকানার পার্থক্য ঠিক `sizeof(int)` বাইট।

<details><summary>ইঙ্গিত</summary>

`int *p = arr;` তারপর লুপে `p++`। বাইট মাপতে বিয়োগের আগে দুটো পয়েন্টারকেই `char *`-এ কাস্ট করো।
</details>
<details><summary>পদ্ধতি</summary>

`p++` `sizeof(int)` বাইট সরায়। `(char *)q - (char *)(q - 1)` বাইটে ফাঁক দেয়, কারণ `char` 1 বাইট।
</details>

📄 সমাধান: `solutions/p03_pointer_traverse.c`

---

<a id="p04--return-a-pointer"></a>
### P04 🟢 পয়েন্টার ফেরত দাও
(a) `void add_n(int *x, int n)` কলারের ভেরিয়েবলে `n` যোগ করে।
(b) `int *max_ptr(int *a, int *b)` বড়টির **পয়েন্টার** ফেরত দেয়। ফেরত পয়েন্টার দিয়ে বড় ভেরিয়েবলটিকে 0 করো।

**উদাহরণ:** `p=4, q=9` → `max_ptr` `&q` ফেরত দেয়; `*big = 0`-এর পর `q == 0`।

<details><summary>ইঙ্গিত</summary>

`return (*a >= *b) ? a : b;` ঠিকানা ফেরত দেয়, মান নয়।
</details>
<details><summary>পদ্ধতি</summary>

কলারের নিজের ভেরিয়েবলের পয়েন্টার ফেরত দেওয়া নিরাপদ, কারণ ফেরার পরও সেটা থাকে। লোকাল ভেরিয়েবলের পয়েন্টার ফেরত দেওয়া নিরাপদ **নয়** (README, অংশ 14 দেখো)।
</details>

📄 সমাধান: `solutions/p04_max_ptr.c`

---

<a id="p05--predict-the-output"></a>
### P05 🟡 আউটপুট আন্দাজ করো
চালানোর **আগে** কাগজে ট্রেস করো:

```c
int a = 5, b = 10;
int *p = &a, *q = &b;
*p = *p + *q;
p = q;
*p = *p * 2;
q = &a;
*q -= 1;
printf("%d %d %d %d\n", a, b, *p, *q);

int arr[] = {1, 2, 3, 4};
int *r = arr + 1;
int x = *r++;
int y = ++*r;
int z = *(r + 1);
```
`a, b, *p, *q` আর `x, y, z` আর শেষ অ্যারে কী?

<details><summary>ইঙ্গিত</summary>

`a`, `b`, `p` আর `q`-এর জন্য বক্স আঁকো। প্রতিটি লাইনের পর বক্স আর তীর হালনাগাদ করো। `*r++` আগে পড়ে, তারপর `r` সরায়। `++*r` মান বাড়ায়।
</details>
<details><summary>উত্তর</summary>

`14 20 20 14`, তারপর `x=2, y=4, z=4`, আর অ্যারে হয় `{1, 2, 4, 4}`।
</details>

📄 সমাধান: `solutions/p05_trace.c` (মন্তব্যে লাইন-বাই-লাইন ট্রেসও আছে)

---

<a id="p06--rotate-three-variables"></a>
### P06 🟢 তিনটি ভেরিয়েবল ঘোরাও
`void rotate3(int *a, int *b, int *c)`: a পায় b-এর মান, b পায় c-এর, c পায় a-এর।
`(1,2,3)` → `(2,3,1)`। তিনবার ঘোরালে আসল মান ফিরে আসা উচিত।

<details><summary>ইঙ্গিত</summary>

শুধু একটি মান রেখে দিতে হবে।
</details>

📄 সমাধান: `solutions/p06_rotate_three.c`

---

<a id="b-arrays--pointer-arithmetic"></a>
## B. অ্যারে ও পয়েন্টার পাটিগণিত

<a id="p07--reverse-an-array-in-place-two-pointers"></a>
### P07 🟢 অ্যারে নিজের জায়গায় উল্টাও (টু পয়েন্টার)
`int arr[n]` দুটি পয়েন্টার দিয়ে উল্টাও, `[]` ছাড়া এবং দ্বিতীয় অ্যারে ছাড়া।

**উদাহরণ:** `[1 2 3 4 5]` → `[5 4 3 2 1]`

<details><summary>ইঙ্গিত</summary>

`left = arr`, `right = arr + n - 1`। অদলবদল করো, তারপর `left++` আর `right--`, যতক্ষণ `left < right`।
</details>
<details><summary>পদ্ধতি</summary>

**টু-পয়েন্টার কৌশল** দুই প্রান্ত থেকে ভেতরে আসে। এতে O(n) সময় আর O(1) বাড়তি জায়গা লাগে, আর ফেজ 3-এ সর্বত্র আসে। প্রান্তিক ক্ষেত্র পরীক্ষা করো: জোড় দৈর্ঘ্য, দৈর্ঘ্য 1 ও দৈর্ঘ্য 0।
</details>

📄 সমাধান: `solutions/p07_reverse_array.c`

---

<a id="p08--largest-and-second-largest-in-one-pass"></a>
### P08 🟡 এক পাসে বৃহত্তম ও দ্বিতীয় বৃহত্তম
একটি লুপেই বৃহত্তম ও দ্বিতীয় বৃহত্তম **ভিন্ন** মান আউটপুট প্যারামিটারে ফেরত দাও। ভিন্ন দ্বিতীয় মান না থাকলে 0 ফেরত দাও।

**উদাহরণ:** `[12 35 1 10 34 1]` → 35, 34  ·  `[10 10 10]` → নেই  ·  `[5 5 3]` → 5, 3

<details><summary>ইঙ্গিত</summary>

`first` আর `second` রাখো। যখন `x > first`, পুরোনো `first` হয়ে যায় `second`।
</details>
<details><summary>পদ্ধতি</summary>

প্রতিটি x-এর জন্য:
- যদি `x > first`, তাহলে `second = first; first = x;`
- নইলে যদি `x < first && x > second`, তাহলে `second = x;`

একটা ফ্ল্যাগ (বা সাবধানে `INT_MIN`) ব্যবহার করো `second` সেট হয়েছে কিনা জানতে। এতে ঋণাত্মক ইনপুটও চলে।
</details>

📄 সমাধান: `solutions/p08_two_largest.c`

---

<a id="p09--count-even-and-odd-pointer-range"></a>
### P09 🟢 জোড় ও বিজোড় গোনো (পয়েন্টার রেঞ্জ)
`void count_even_odd(const int *begin, const int *end, int *evens, int *odds)` যেখানে `end` শেষ এলিমেন্টের **এক ঘর পরে** নির্দেশ করে। ঋণাত্মক সংখ্যাতেও কাজ করতে হবে।

<details><summary>ইঙ্গিত</summary>

C-তে `-3 % 2 == -1`। তাই জোড়ের জন্য `x % 2 == 0` পরীক্ষা করো আর বাকি সবকে বিজোড় ধরো। `== 1` পরীক্ষা কোরো না।
</details>

📄 সমাধান: `solutions/p09_even_odd.c`

---

<a id="p10--search-returning-a-pointer"></a>
### P10 🟢 পয়েন্টার ফেরত দেওয়া সার্চ
`int *find(int *arr, int n, int key)` **প্রথম** মিলের পয়েন্টার বা `NULL` ফেরত দেয়। ফল থেকে ইনডেক্স (`hit - arr`) বের করো আর এলিমেন্ট বদলাও।

<details><summary>ইঙ্গিত</summary>

একই অ্যারের দুটি পয়েন্টার বিয়োগ করলে মাঝের এলিমেন্টের সংখ্যা পাওয়া যায় (`ptrdiff_t`, `%td` দিয়ে প্রিন্ট)।
</details>

📄 সমাধান: `solutions/p10_search_ptr.c`

---

<a id="p11--copy-arrays-three-ways"></a>
### P11 🟢 অ্যারে তিনভাবে কপি করো
(a) পয়েন্টার ধাঁচে `copy(dst, src, n)`, (b) `copy_reverse(dst, src, n)`, (c) `int *duplicate(const int *src, int n)` যা নতুন হিপ কপি ফেরত দেয় (কলার সেটা মুক্ত করে)।

<details><summary>ইঙ্গিত</summary>

`*dst++ = *src++;` একটি এলিমেন্ট কপি করে আর দুটো পয়েন্টারই এগোয়।
</details>

📄 সমাধান: `solutions/p11_copy_array.c`

---

<a id="p12--left-rotate-by-k"></a>
### P12 🟡 k ঘর বাঁয়ে ঘোরাও
অ্যারেকে `k` ঘর বাঁয়ে **নিজের জায়গায়** ঘোরাও, O(1) বাড়তি জায়গায়। `k` `n`-এর চেয়ে বড় হতে পারে।

**উদাহরণ:** `[1 2 3 4 5], k=2` → `[3 4 5 1 2]`

<details><summary>ইঙ্গিত</summary>

তিনবার উল্টানো।
</details>
<details><summary>পদ্ধতি</summary>

`k %= n`। প্রথম `k`টি এলিমেন্ট উল্টাও, বাকি `n-k` উল্টাও, তারপর পুরো অ্যারে উল্টাও:
`[1 2|3 4 5]` → `[2 1|3 4 5]` → `[2 1|5 4 3]` → `[3 4 5 1 2]`। এটা O(n) সময় আর O(1) জায়গা।
</details>

📄 সমাধান: `solutions/p12_rotate_left.c`

---

<a id="p13--remove-duplicates-from-a-sorted-array"></a>
### P13 🟡 সাজানো অ্যারে থেকে পুনরাবৃত্তি সরাও
নিজের জায়গায় করো আর নতুন দৈর্ঘ্য ফেরত দাও।

**উদাহরণ:** `[1 1 2 2 2 3]` → দৈর্ঘ্য 3, অ্যারে শুরু `[1 2 3 ...]`

<details><summary>ইঙ্গিত</summary>

দুটি ইনডেক্স ব্যবহার করো: একটা সব এলিমেন্ট পড়ে, অন্যটা শুধু নতুন মান লেখে।
</details>
<details><summary>পদ্ধতি</summary>

`write = 1`। `read` 1 থেকে n-1: যদি `a[read] != a[write-1]`, তাহলে `a[write++] = a[read]`। অ্যারে সাজানো তাই পুনরাবৃত্তিগুলো সবসময় পাশাপাশি। O(n)।
</details>

📄 সমাধান: `solutions/p13_remove_duplicates.c`

---

<a id="p14--merge-two-sorted-arrays"></a>
### P14 🟡 দুটি সাজানো অ্যারে মার্জ করো
দুটোর সব এলিমেন্টসহ নতুন `malloc` করা সাজানো অ্যারে ফেরত দাও।

**উদাহরণ:** `[1 4 7]` + `[2 3 8 9]` → `[1 2 3 4 7 8 9]`

<details><summary>ইঙ্গিত</summary>

তিনটি ইনডেক্স রাখো। প্রতি ধাপে `a[i]` আর `b[j]`-এর ছোটটা নাও।
</details>
<details><summary>পদ্ধতি</summary>

দুটো অ্যারেতেই এলিমেন্ট থাকা পর্যন্ত ছোটটা কপি করো। তারপর অন্যটির বাকিটা কপি করো। এতে O(n+m) সময় লাগে আর এটা ঠিক Merge Sort-এর (ফেজ 5) *merge* ধাপ।
</details>

📄 সমাধান: `solutions/p14_merge_sorted.c`

---

<a id="c-strings"></a>
## C. স্ট্রিং

<a id="p15--strlen-and-strcpy-pointer-style--a-safe-copy"></a>
### P15 🟢 strlen ও strcpy, পয়েন্টার ধাঁচে + একটি নিরাপদ কপি
ইনডেক্স ভেরিয়েবল ছাড়া `p_strlen` আর `p_strcpy` লেখো। তারপর `size_t safe_copy(char *dst, size_t cap, const char *src)` লেখো যা সর্বোচ্চ `cap-1` ক্যারেক্টার কপি করে আর **সবসময়** `'\0'` যোগ করে।

**উদাহরণ:** `safe_copy(small[4], "overflow")` → `"ove"`

<details><summary>ইঙ্গিত</summary>

দৈর্ঘ্য = `end pointer - start pointer`। `while ((*dst++ = *src++) != '\0');` টার্মিনেটরসহ স্ট্রিং কপি করে।
</details>

📄 সমাধান: `solutions/p15_my_strlen_strcpy.c`

---

<a id="p16--classify-characters"></a>
### P16 🟢 ক্যারেক্টার শ্রেণিবিভাগ
**`ctype.h` ছাড়া** স্বরবর্ণ, ব্যঞ্জনবর্ণ, অঙ্ক, স্পেস আর অন্য ক্যারেক্টার গোনো। পাঁচটি গণনাসহ একটি struct ফেরত দাও।

**উদাহরণ:** `"Hello World 2026!"` → v=3 c=7 d=4 s=2 o=1

<details><summary>ইঙ্গিত</summary>

অক্ষর হলো `'a'..'z'` বা `'A'..'Z'`। আগে ছোট হাতের করো: বড় হাতের অক্ষরে `c + 32`।
</details>

📄 সমাধান: `solutions/p16_char_classes.c`

---

<a id="p17--valid-palindrome"></a>
### P17 🟡 বৈধ প্যালিনড্রোম
কেস আর অক্ষর-অঙ্ক নয় এমন ক্যারেক্টার উপেক্ষা করো।

**উদাহরণ:** `"A man, a plan, a canal: Panama"` → true · `"race a car"` → false

<details><summary>ইঙ্গিত</summary>

দুই প্রান্ত থেকে দুটি পয়েন্টার ব্যবহার করো, আর অক্ষর বা অঙ্ক নয় এমন ক্যারেক্টার বাদ দাও।
</details>
<details><summary>পদ্ধতি</summary>

যখন `l < r`: `*l` অকাজের হলে `l++`; নইলে `*r` অকাজের হলে `r--`; নইলে ছোট হাতের রূপ তুলনা করে দুটোই সরাও। O(n) সময়, O(1) জায়গা। খালি আর পুরো অকাজের স্ট্রিং প্যালিনড্রোম ধরা হয়।
</details>

📄 সমাধান: `solutions/p17_palindrome.c`

---

<a id="p18--case-conversion"></a>
### P18 🟢 কেস রূপান্তর
নিজের জায়গায় কাজ করা `to_upper`, `to_lower` আর `toggle_case` লেখো।

**উদাহরণ:** `toggle_case("DsA In c")` → `"dSa iN C"`

<details><summary>ইঙ্গিত</summary>

`'a' - 'A' == 32`। অক্ষরে `c ^ 32` কেস উল্টে দেয় (বিট 5)।
</details>

📄 সমাধান: `solutions/p18_case_convert.c`

---

<a id="p19--reverse-the-words-of-a-sentence"></a>
### P19 🟡 বাক্যের শব্দ উল্টাও
নিজের জায়গায় করো। শব্দগুলো একটি করে স্পেসে আলাদা।

**উদাহরণ:** `"I love DSA in C"` → `"C in DSA love I"`

<details><summary>ইঙ্গিত</summary>

দুবার উল্টাও।
</details>
<details><summary>পদ্ধতি</summary>

1. পুরো স্ট্রিং উল্টাও: `"C ni ASD evol I"`।
2. প্রতিটি শব্দ উল্টাও: `"C in DSA love I"`।

O(n) সময়, O(1) জায়গা।
</details>

📄 সমাধান: `solutions/p19_reverse_words.c`

---

<a id="p20--anagram-check"></a>
### P20 🟢 অ্যানাগ্রাম যাচাই
দুটি ছোট হাতের স্ট্রিং অ্যানাগ্রাম যদি তাদের একই অক্ষর একই সংখ্যায় থাকে।

**উদাহরণ:** `listen/silent` → হ্যাঁ · `rat/car` → না

<details><summary>ইঙ্গিত</summary>

`int freq[26]` ব্যবহার করো, যেখানে অক্ষর `c`-এর ইনডেক্স `c - 'a'`।
</details>
<details><summary>পদ্ধতি</summary>

প্রথম স্ট্রিংয়ের প্রতিটি ক্যারেক্টারে +1 আর দ্বিতীয়টির প্রতিটিতে −1 যোগ করো। সব 26টি কাউন্টার 0-তে শেষ হলে তবেই অ্যানাগ্রাম। O(n)। এই *ফ্রিকোয়েন্সি অ্যারে* কৌশল হ্যাশিং সমস্যায় বারবার লাগে।
</details>

📄 সমাধান: `solutions/p20_anagram.c`

---

<a id="p21--your-own-strstr"></a>
### P21 🟡 নিজের strstr
`int find_sub(const char *text, const char *pat)` `text`-এ `pat`-এর প্রথম ইনডেক্স বা −1 ফেরত দেয়।

**উদাহরণ:** `("hello world","wor")` → 6 · `("aaaab","aab")` → 2

<details><summary>ইঙ্গিত</summary>

0 থেকে `n - m` পর্যন্ত প্রতিটি শুরু `i` চেষ্টা করো, আর `pat` প্রতিটি ক্যারেক্টার ধরে তুলনা করো।
</details>
<details><summary>পদ্ধতি</summary>

এটা সাদামাটা প্যাটার্ন মেলানো, সবচেয়ে খারাপ ক্ষেত্রে O(n·m)। ফেজ 3 KMP শেখায়, যা এটা O(n+m)-এ করে। খালি প্যাটার্ন ইনডেক্স 0-তে মেলে।
</details>

📄 সমাধান: `solutions/p21_my_strstr.c`

---

<a id="p22--atoi-and-itoa"></a>
### P22 🔴 atoi ও itoa
(a) `my_atoi`: শুরুর স্পেস বাদ দাও, ঐচ্ছিক চিহ্ন পড়ো, তারপর প্রথম অঙ্ক-নয় পর্যন্ত অঙ্ক পড়ো। `"   -42abc"` → −42।
(b) `my_itoa(int, char *buf)`: `-450` → `"-450"`। এটা `0` আর `INT_MIN`-এর জন্যও চলতে হবে।

<details><summary>ইঙ্গিত</summary>

atoi: `result = result * 10 + (c - '0')`। itoa: বারবার `v % 10` নাও; অঙ্কগুলো উল্টো ক্রমে আসে।
</details>
<details><summary>পদ্ধতি</summary>

itoa-র জন্য আগে মানটা `long long`-এ কপি করো। `-INT_MIN` `int`-এ ধরে না, কিন্তু `long long`-এ ধরে। অঙ্কগুলো শেষ থেকে প্রথমে লেখো, সংখ্যা ঋণাত্মক হলে `'-'` যোগ করো, তারপর বাফার উল্টাও।
</details>

📄 সমাধান: `solutions/p22_atoi_itoa.c`

---

<a id="d-double-pointers--2d-arrays"></a>
## D. ডাবল পয়েন্টার ও 2D অ্যারে

<a id="p23--allocate-through-an-output-pointer"></a>
### P23 🟡 আউটপুট পয়েন্টারের মাধ্যমে বরাদ্দ
`int make_range(int n, int **out)` 1..n দিয়ে ভরা `n`টি int বরাদ্দ করে কলারকে দেয়। ব্যর্থ হলে (বা `n <= 0` হলে) `*out = NULL` করো আর 0 ফেরত দাও।

<details><summary>ইঙ্গিত</summary>

কলারের `int *` বদলাতে ফাংশনের `int **` লাগে। মূল লাইন `*out = arr;`।
</details>

📄 সমাধান: `solutions/p23_alloc_out_param.c`

---

<a id="p24--matrix-transpose-dynamic"></a>
### P24 🟡 ম্যাট্রিক্স ট্রান্সপোজ (ডায়নামিক)
সারি-পয়েন্টার হিসেবে রাখা `rows × cols` ম্যাট্রিক্স দেওয়া, একটি **নতুন** `cols × rows` ম্যাট্রিক্স ফেরত দাও যেখানে `T[j][i] = M[i][j]`। সব মুক্ত করো।

<details><summary>ইঙ্গিত</summary>

আগে `alloc2d(r, c)` আর `free2d(m, r)` সহায়ক লেখো। বরাদ্দ মাঝপথে ব্যর্থ হলে আগে বরাদ্দ সারিগুলো মুক্ত করো।
</details>

📄 সমাধান: `solutions/p24_transpose.c`

---

<a id="p25--matrix-multiplication-flat-arrays"></a>
### P25 🟡 ম্যাট্রিক্স গুণ (সমতল অ্যারে)
`A` হলো `n×m` আর `B` হলো `m×p`। `C = A·B` সমতল `n×p` অ্যারে হিসেবে ফেরত দাও।

**উদাহরণ:** `[1 2 3; 4 5 6] · [7 8; 9 10; 11 12]` = `[58 64; 139 154]`

<details><summary>ইঙ্গিত</summary>

`cols` কলামের সমতল ম্যাট্রিক্সের এলিমেন্ট (i, j) থাকে ইনডেক্স `i*cols + j`-এ। `calloc` ব্যবহার করো যাতে যোগফল 0 থেকে শুরু হয়।
</details>
<details><summary>পদ্ধতি</summary>

তিনটি নেস্টেড লুপ ব্যবহার করো: `C[i][j] += A[i][k] * B[k][j]`। এটা O(n·m·p)। ফেজ 11-এ Strassen-এর দ্রুত অ্যালগরিদমের উল্লেখ আছে।
</details>

📄 সমাধান: `solutions/p25_matrix_multiply.c`

---

<a id="p26--sort-an-array-of-strings-with-qsort"></a>
### P26 🔴 qsort দিয়ে স্ট্রিংয়ের অ্যারে সর্ট করো
`const char *names[]` সর্ট করো (a) বর্ণানুক্রমে, এবং (b) দৈর্ঘ্য অনুযায়ী, সমান হলে বর্ণানুক্রমে।

<details><summary>ইঙ্গিত</summary>

qsort কম্পারেটরকে **এলিমেন্টের পয়েন্টার** দেয়। প্রতিটি এলিমেন্ট `const char *`, তাই কম্পারেটর পায় `const char **`।
</details>
<details><summary>পদ্ধতি</summary>

`const char *s1 = *(const char *const *)a;` তারপর `return strcmp(s1, s2);`। খুব সাধারণ একটা বাগ হলো `a` সরাসরি `strcmp`-এ পাঠানো। তাতে পয়েন্টারের বাইট তুলনা হয়, স্ট্রিং নয়।
</details>

📄 সমাধান: `solutions/p26_sort_strings.c`

---

<a id="e-structures--linked-nodes"></a>
## E. স্ট্রাকচার ও লিংকড নোড

<a id="p27--student-records"></a>
### P27 🟢 ছাত্র রেকর্ড
`Student {roll, name, cgpa}` ব্যবহার করে `topper()` (struct-এর পয়েন্টার ফেরত দেয়), `average()` আর `count_above(limit)` লেখো।

<details><summary>ইঙ্গিত</summary>

`const Student *best` রাখো আর বেশি CGPA দেখলে হালনাগাদ করো। struct পয়েন্টারের সাথে `->` ব্যবহার করো।
</details>

📄 সমাধান: `solutions/p27_student_records.c`

---

<a id="p28--complex-numbers"></a>
### P28 🟢 জটিল সংখ্যা
`add`, `sub`, `mul` আর `abs` সহ `Complex {re, im}`। struct by value ফেরত দাও।

**উদাহরণ:** `(3+2i)(1−4i) = 11−10i`

<details><summary>ইঙ্গিত</summary>

`(a+bi)(c+di) = (ac−bd) + (ad+bc)i`। কম্পাউন্ড লিটারাল: `return (Complex){x, y};`। `sqrt`-এর জন্য `-lm` দিয়ে লিংক করো।
</details>

📄 সমাধান: `solutions/p28_complex.c`

---

<a id="p29--multi-key-struct-sorting"></a>
### P29 🟡 একাধিক কী দিয়ে struct সর্টিং
`Player {name, score}` স্কোর অনুযায়ী **অধঃক্রমে** সর্ট করো, আর সমান স্কোরে নাম অনুযায়ী **ঊর্ধ্বক্রমে**।

<details><summary>ইঙ্গিত</summary>

প্রথম কী তুলনা করো। প্রথম কী সমান হলে তবেই দ্বিতীয় কী তুলনা করো।
</details>

📄 সমাধান: `solutions/p29_sort_structs.c`

---

<a id="p30--linked-list-from-an-array"></a>
### P30 🟡 অ্যারে থেকে লিংকড লিস্ট
অ্যারের **একই ক্রমে** সিঙ্গলি লিংকড লিস্ট বানাও, তারপর প্রিন্ট করো, দৈর্ঘ্য আর যোগফল বের করো, আর `free_list(Node **head)` দিয়ে মুক্ত করো, যা head-কেও NULL করে।

**উদাহরণ:** `{3,1,4,1,5}` → `3 -> 1 -> 4 -> 1 -> 5 -> NULL`, যোগফল 14

<details><summary>ইঙ্গিত</summary>

`tail` পয়েন্টার রাখো যাতে প্রতিটি সংযোজন পুরো লিস্ট না হেঁটে O(1) সময় নেয়।
</details>
<details><summary>পদ্ধতি</summary>

প্রথম নোডের জন্য `head = tail = node` করো। পরের প্রতিটি নোডে `tail->next = node; tail = node;` করো। মুক্ত করার সময় `free(cur)` ডাকার আগে `next` রেখে দাও। এই সমস্যা ফেজ 6-এর আভাস দেয়।
</details>

📄 সমাধান: `solutions/p30_list_from_array.c`

---

<a id="f-dynamic-memory"></a>
## F. ডায়নামিক মেমরি

### P31 🟡 StringBuilder
`sb_init`, `sb_append_char`, `sb_append_str` আর `sb_free` দিয়ে বাড়তে পারা স্ট্রিং বানাও। ভরে গেলে ক্ষমতা দ্বিগুণ করো, আর ডেটা সবসময় `'\0'`-এ শেষ রাখো।

<details><summary>ইঙ্গিত</summary>

একটি সহায়ক লেখো, `sb_reserve(sb, extra)`, যা `len + extra + 1` বাইট জায়গা নিশ্চিত করে। প্রতিটি append ফাংশন আগে এটা ডাকে।
</details>

📄 সমাধান: `solutions/p31_string_builder.c`

---

<a id="p32--pascals-triangle-as-a-jagged-array"></a>
### P32 🟡 অসমান অ্যারে হিসেবে প্যাসকেলের ত্রিভুজ
সারি `i`-তে `i+1`টি এলিমেন্ট। `n`টি সারি বানাও, মাঝখানে প্রিন্ট করো, তারপর মুক্ত করো।

```
      1
     1 1
    1 2 1
   1 3 3 1
```

<details><summary>ইঙ্গিত</summary>

`t[i] = malloc((i+1) * sizeof(int))`। প্রান্তগুলো 1, আর `t[i][j] = t[i-1][j-1] + t[i-1][j]`।
</details>

📄 সমাধান: `solutions/p32_pascal_jagged.c`

---

<a id="p33--write-your-own-realloc"></a>
### P33 🔴 নিজের realloc লেখো
শুধু `malloc`, `memcpy` আর `free` দিয়ে `void *my_realloc(void *ptr, size_t old_size, size_t new_size)`। আসল আচরণ নকল করো: NULL `ptr` malloc-এর মতো কাজ করবে, `new_size == 0` মুক্ত করবে, `min(old, new)` বাইট কপি করো, আর ব্যর্থ হলে NULL ফেরত দিয়ে পুরোনো ব্লক বৈধ রাখো।

<details><summary>ইঙ্গিত</summary>

নতুন ব্লক আগে বরাদ্দ করো। কপি সফল হওয়ার পরেই পুরোনোটা মুক্ত করো।
</details>

📄 সমাধান: `solutions/p33_my_realloc.c`

---

<a id="g-function-pointers--void-"></a>
## G. ফাংশন পয়েন্টার ও `void *`

<a id="p34--calculator-with-a-dispatch-table"></a>
### P34 🟡 ডিসপ্যাচ টেবিলওয়ালা ক্যালকুলেটর
`+ - * / %`-এর জন্য `{symbol, function pointer}` জোড়া একটি টেবিলে রাখো। `calculate(a, op, b, &result)` অপারেটর খুঁজে ফাংশন ডাকে। অজানা অপারেটর বা শূন্য দিয়ে ভাগে ত্রুটি ফেরত দাও।

<details><summary>ইঙ্গিত</summary>

`typedef int (*Op)(int, int, int *);` তারপর `TABLE[i].fn(a, b, result)`।
</details>

📄 সমাধান: `solutions/p34_calculator_dispatch.c`

---

<a id="p35--generic-for_each"></a>
### P35 🟡 জেনেরিক for_each
`void for_each(void *base, size_t n, size_t size, void (*fn)(void *))` যেকোনো টাইপের অ্যারের প্রতিটি এলিমেন্টে `fn` ডাকে। এটা দিয়ে int প্রিন্ট, double প্রিন্ট, আর int নিজের জায়গায় দ্বিগুণ করো।

<details><summary>ইঙ্গিত</summary>

`base`-কে `char *`-এ কাস্ট করো। এলিমেন্ট i থাকে `p + i * size`-এ।
</details>

📄 সমাধান: `solutions/p35_generic_foreach.c`

---

<a id="p36--your-own-generic-sort-same-signature-as-qsort"></a>
### P36 🔴 নিজের জেনেরিক সর্ট (qsort-এর মতোই সিগনেচার)
`void my_sort(void *base, size_t n, size_t size, int (*cmp)(const void *, const void *))`। insertion sort দিয়ে বানাও, `memcpy` দিয়ে কাঁচা বাইট সরিয়ে। int, double, স্ট্রিং আর struct-এ পরীক্ষা করো।

<details><summary>ইঙ্গিত</summary>

*key*-এর জন্য `size` বাইটের একটি অস্থায়ী বাফার বরাদ্দ করো। বড় এলিমেন্টগুলো `memcpy` দিয়ে এক ঘর ডানে সরাও।
</details>
<details><summary>পদ্ধতি</summary>

i = 1..n−1-এর জন্য: এলিমেন্ট i-কে `key`-তে কপি করো। `j = i` করো। যতক্ষণ `j > 0` আর `cmp(elem[j-1], key) > 0`, `elem[j-1]`-কে `elem[j]`-তে কপি করো আর `j--` করো। শেষে `key`-কে `elem[j]`-তে কপি করো। এই সমস্যা ফেজ 0-এর সবকিছু জোড়ে: `void *`, বাইট পাটিগণিত, `memcpy`, ফাংশন পয়েন্টার আর ডায়নামিক মেমরি।
</details>

📄 সমাধান: `solutions/p36_generic_sort.c`

---

<a id="-done"></a>
### ✅ শেষ?
এগুলোর 30+ নিজে সমাধান করে valgrind পরিষ্কার এলে তুমি **ফেজ 1 — জটিলতা বিশ্লেষণ**-এর জন্য প্রস্তুত।
