# फ़ेज़ 0 — अभ्यास प्रश्न (36)

**अभ्यास के नियम:**
1. हर प्रश्न पहले ख़ुद आज़माएँ। उसे `my_p01.c` जैसी नई फ़ाइल में लिखें।
2. 20 मिनट से अटके हैं? **संकेत** खोलें। और 20 मिनट बाद भी अटके? **तरीका** खोलें।
3. तभी `../solutions/` में पूरा समाधान पढ़ें।
4. हर समाधान के `main` में `assert` टेस्ट हैं। उन टेस्ट को अपनी फ़ाइल में कॉपी करें और उन्हें पास कराएँ।
5. अपना कोड `valgrind --leak-check=full` में चलाएँ। उसे 0 त्रुटि और कोई लीक नहीं दिखाना चाहिए।

कठिनाई: 🟢 आसान · 🟡 मध्यम · 🔴 कठिन (इस फ़ेज़ के हिसाब से)

| सेक्शन | प्रश्न |
|---------|----------|
| A. पॉइंटर की मूल बातें | 1 – 6 |
| B. ऐरे और पॉइंटर अंकगणित | 7 – 14 |
| C. स्ट्रिंग | 15 – 22 |
| D. डबल पॉइंटर और 2D ऐरे | 23 – 26 |
| E. स्ट्रक्चर और लिंक्ड नोड | 27 – 30 |
| F. डायनेमिक मेमोरी | 31 – 33 |
| G. फ़ंक्शन पॉइंटर और `void *` | 34 – 36 |

---

<a id="a-pointer-basics"></a>
## A. पॉइंटर की मूल बातें

<a id="p01--swap-two-integers"></a>
### P01 🟢 दो पूर्णांक स्वैप करें
`void swap(int *a, int *b)` लिखें। बोनस: XOR से बिना अस्थायी वेरिएबल के स्वैप करें, और समझाएँ कि दोनों पॉइंटर एक ही वेरिएबल की ओर इशारा करें तो क्या गड़बड़ होती है।

**उदाहरण:** `x=3, y=8` → `x=8, y=3`

<details><summary>संकेत</summary>

`*a` को अस्थायी में रखें, `*b` को `*a` में कॉपी करें, फिर अस्थायी को `*b` में। XOR के लिए: `a ^= b; b ^= a; a ^= b;`
</details>
<details><summary>तरीका</summary>

एड्रेस भेजें ताकि फ़ंक्शन कॉलर के वेरिएबल में लिख सके। एक ही एड्रेस पर XOR स्वैप `x ^ x = 0` देता है, जो मान मिटा देता है, इसलिए `if (a == b) return;` से बचाव करना पड़ता है।
</details>

📄 समाधान: `solutions/p01_swap.c`

---

<a id="p02--several-results-from-one-function"></a>
### P02 🟢 एक फ़ंक्शन से कई परिणाम
`int calc(int a, int b, int *sum, int *diff, int *prod, double *quot)` लिखें। यह चारों परिणाम भरता है और `b == 0` हो तो `0` लौटाता है (तब भागफल अपरिभाषित है), वरना `1`।

**उदाहरण:** `7, 2` → योग 9, अंतर 5, गुणनफल 14, भागफल 3.50

<details><summary>संकेत</summary>

हर पॉइंटर के ज़रिए लिखें: `*sum = a + b;`। असली भाग के लिए कास्ट करें: `(double)a / b`।
</details>
<details><summary>तरीका</summary>

यह *आउटपुट पैरामीटर* पैटर्न है। लौटाया मान सफलता या विफलता बताता है, और पॉइंटर परिणाम ले जाते हैं। आगे के सभी डेटा स्ट्रक्चर यह शैली अपनाते हैं (`int stack_pop(Stack *s, int *out)`)।
</details>

📄 समाधान: `solutions/p02_output_params.c`

---

<a id="p03--traverse-with-a-pointer-only"></a>
### P03 🟢 सिर्फ़ पॉइंटर से ट्रैवर्स करें
`int arr[5]` के हर एलिमेंट का एड्रेस और मान पॉइंटर से प्रिंट करें, **बिना `[]` के**। फिर जाँचें कि लगातार एड्रेस में ठीक `sizeof(int)` बाइट का अंतर है।

<details><summary>संकेत</summary>

`int *p = arr;` फिर लूप में `p++`। बाइट मापने के लिए घटाने से पहले दोनों पॉइंटर को `char *` में कास्ट करें।
</details>
<details><summary>तरीका</summary>

`p++` `sizeof(int)` बाइट खिसकाता है। `(char *)q - (char *)(q - 1)` बाइट में अंतर देता है, क्योंकि `char` 1 बाइट का है।
</details>

📄 समाधान: `solutions/p03_pointer_traverse.c`

---

<a id="p04--return-a-pointer"></a>
### P04 🟢 पॉइंटर लौटाएँ
(a) `void add_n(int *x, int n)` कॉलर के वेरिएबल में `n` जोड़ता है।
(b) `int *max_ptr(int *a, int *b)` बड़े वाले का **पॉइंटर** लौटाता है। लौटे पॉइंटर से बड़े वेरिएबल को 0 करें।

**उदाहरण:** `p=4, q=9` → `max_ptr` `&q` लौटाता है; `*big = 0` के बाद `q == 0`।

<details><summary>संकेत</summary>

`return (*a >= *b) ? a : b;` एड्रेस लौटाता है, मान नहीं।
</details>
<details><summary>तरीका</summary>

कॉलर के अपने वेरिएबल का पॉइंटर लौटाना सुरक्षित है, क्योंकि वह वेरिएबल लौटने के बाद भी मौजूद है। लोकल वेरिएबल का पॉइंटर लौटाना सुरक्षित **नहीं** है (README, सेक्शन 14 देखें)।
</details>

📄 समाधान: `solutions/p04_max_ptr.c`

---

<a id="p05--predict-the-output"></a>
### P05 🟡 आउटपुट का अनुमान लगाएँ
चलाने से **पहले** काग़ज़ पर ट्रेस करें:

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
`a, b, *p, *q` और `x, y, z` और अंतिम ऐरे क्या हैं?

<details><summary>संकेत</summary>

`a`, `b`, `p` और `q` के लिए बॉक्स बनाएँ। हर लाइन के बाद बॉक्स और तीर अपडेट करें। `*r++` पहले पढ़ता है, फिर `r` खिसकाता है। `++*r` मान बढ़ाता है।
</details>
<details><summary>उत्तर</summary>

`14 20 20 14`, फिर `x=2, y=4, z=4`, और ऐरे `{1, 2, 4, 4}` बन जाता है।
</details>

📄 समाधान: `solutions/p05_trace.c` (टिप्पणियों में लाइन-दर-लाइन ट्रेस भी है)

---

<a id="p06--rotate-three-variables"></a>
### P06 🟢 तीन वेरिएबल घुमाएँ
`void rotate3(int *a, int *b, int *c)`: a को b का मान मिलता है, b को c का, c को a का।
`(1,2,3)` → `(2,3,1)`। तीन बार घुमाने पर मूल मान वापस आने चाहिए।

<details><summary>संकेत</summary>

सिर्फ़ एक मान सहेजना है।
</details>

📄 समाधान: `solutions/p06_rotate_three.c`

---

<a id="b-arrays--pointer-arithmetic"></a>
## B. ऐरे और पॉइंटर अंकगणित

<a id="p07--reverse-an-array-in-place-two-pointers"></a>
### P07 🟢 ऐरे को उसी जगह उलटें (टू पॉइंटर)
`int arr[n]` को दो पॉइंटर से उलटें, बिना `[]` और बिना दूसरे ऐरे के।

**उदाहरण:** `[1 2 3 4 5]` → `[5 4 3 2 1]`

<details><summary>संकेत</summary>

`left = arr`, `right = arr + n - 1`। स्वैप करें, फिर `left++` और `right--`, जब तक `left < right`।
</details>
<details><summary>तरीका</summary>

**टू-पॉइंटर तकनीक** दोनों सिरों से अंदर की ओर चलती है। यह O(n) समय और O(1) अतिरिक्त जगह लेती है, और फ़ेज़ 3 में हर जगह आती है। किनारे के मामले जाँचें: सम लंबाई, लंबाई 1 और लंबाई 0।
</details>

📄 समाधान: `solutions/p07_reverse_array.c`

---

<a id="p08--largest-and-second-largest-in-one-pass"></a>
### P08 🟡 एक पास में सबसे बड़ा और दूसरा सबसे बड़ा
एक ही लूप में सबसे बड़ा और दूसरा सबसे बड़ा **अलग** मान आउटपुट पैरामीटर से लौटाएँ। अगर अलग दूसरा मान न हो तो 0 लौटाएँ।

**उदाहरण:** `[12 35 1 10 34 1]` → 35, 34  ·  `[10 10 10]` → कोई नहीं  ·  `[5 5 3]` → 5, 3

<details><summary>संकेत</summary>

`first` और `second` रखें। जब `x > first`, पुराना `first` `second` बन जाता है।
</details>
<details><summary>तरीका</summary>

हर x के लिए:
- अगर `x > first`, तो `second = first; first = x;`
- वरना अगर `x < first && x > second`, तो `second = x;`

एक फ़्लैग (या सावधानी से `INT_MIN`) इस्तेमाल करें यह जानने के लिए कि `second` सेट हुआ या नहीं। इस तरह ऋणात्मक इनपुट भी चलते हैं।
</details>

📄 समाधान: `solutions/p08_two_largest.c`

---

<a id="p09--count-even-and-odd-pointer-range"></a>
### P09 🟢 सम और विषम गिनें (पॉइंटर रेंज)
`void count_even_odd(const int *begin, const int *end, int *evens, int *odds)` जहाँ `end` आख़िरी एलिमेंट से **एक आगे** इशारा करता है। ऋणात्मक संख्याओं के लिए भी चलना चाहिए।

<details><summary>संकेत</summary>

C में `-3 % 2 == -1`। इसलिए सम के लिए `x % 2 == 0` जाँचें और बाक़ी सबको विषम मानें। `== 1` न जाँचें।
</details>

📄 समाधान: `solutions/p09_even_odd.c`

---

<a id="p10--search-returning-a-pointer"></a>
### P10 🟢 पॉइंटर लौटाने वाली खोज
`int *find(int *arr, int n, int key)` **पहले** मेल का पॉइंटर या `NULL` लौटाता है। परिणाम से इंडेक्स (`hit - arr`) निकालें और एलिमेंट बदलें।

<details><summary>संकेत</summary>

एक ही ऐरे के दो पॉइंटर घटाने से उनके बीच एलिमेंटों की संख्या मिलती है (`ptrdiff_t`, `%td` से प्रिंट)।
</details>

📄 समाधान: `solutions/p10_search_ptr.c`

---

<a id="p11--copy-arrays-three-ways"></a>
### P11 🟢 ऐरे तीन तरीके से कॉपी करें
(a) पॉइंटर शैली में `copy(dst, src, n)`, (b) `copy_reverse(dst, src, n)`, (c) `int *duplicate(const int *src, int n)` जो नई हीप कॉपी लौटाए (कॉलर उसे मुक्त करता है)।

<details><summary>संकेत</summary>

`*dst++ = *src++;` एक एलिमेंट कॉपी करता है और दोनों पॉइंटर आगे बढ़ाता है।
</details>

📄 समाधान: `solutions/p11_copy_array.c`

---

<a id="p12--left-rotate-by-k"></a>
### P12 🟡 k से बाईं ओर घुमाएँ
ऐरे को `k` स्थान बाईं ओर **उसी जगह** घुमाएँ, O(1) अतिरिक्त जगह के साथ। `k` `n` से बड़ा हो सकता है।

**उदाहरण:** `[1 2 3 4 5], k=2` → `[3 4 5 1 2]`

<details><summary>संकेत</summary>

तीन बार उलटना।
</details>
<details><summary>तरीका</summary>

`k %= n`। पहले `k` एलिमेंट उलटें, बाक़ी `n-k` उलटें, फिर पूरा ऐरे उलटें:
`[1 2|3 4 5]` → `[2 1|3 4 5]` → `[2 1|5 4 3]` → `[3 4 5 1 2]`। यह O(n) समय और O(1) जगह है।
</details>

📄 समाधान: `solutions/p12_rotate_left.c`

---

<a id="p13--remove-duplicates-from-a-sorted-array"></a>
### P13 🟡 क्रमबद्ध ऐरे से डुप्लिकेट हटाएँ
उसी जगह करें और नई लंबाई लौटाएँ।

**उदाहरण:** `[1 1 2 2 2 3]` → लंबाई 3, ऐरे `[1 2 3 ...]` से शुरू

<details><summary>संकेत</summary>

दो इंडेक्स इस्तेमाल करें: एक हर एलिमेंट पढ़ता है, दूसरा सिर्फ़ नए मान लिखता है।
</details>
<details><summary>तरीका</summary>

`write = 1`। `read` 1 से n-1 तक: अगर `a[read] != a[write-1]`, तो `a[write++] = a[read]`। ऐरे क्रमबद्ध है इसलिए डुप्लिकेट हमेशा पास-पास होते हैं। O(n)।
</details>

📄 समाधान: `solutions/p13_remove_duplicates.c`

---

<a id="p14--merge-two-sorted-arrays"></a>
### P14 🟡 दो क्रमबद्ध ऐरे मिलाएँ
दोनों के सभी एलिमेंट वाला नया `malloc` किया क्रमबद्ध ऐरे लौटाएँ।

**उदाहरण:** `[1 4 7]` + `[2 3 8 9]` → `[1 2 3 4 7 8 9]`

<details><summary>संकेत</summary>

तीन इंडेक्स रखें। हर क़दम पर `a[i]` और `b[j]` में से छोटा लें।
</details>
<details><summary>तरीका</summary>

जब तक दोनों ऐरे में एलिमेंट बचे हैं, छोटा कॉपी करें। फिर दूसरे ऐरे का बचा हुआ कॉपी करें। यह O(n+m) समय लेता है और ठीक Merge Sort (फ़ेज़ 5) का *merge* चरण है।
</details>

📄 समाधान: `solutions/p14_merge_sorted.c`

---

<a id="c-strings"></a>
## C. स्ट्रिंग

<a id="p15--strlen-and-strcpy-pointer-style--a-safe-copy"></a>
### P15 🟢 strlen और strcpy, पॉइंटर शैली + एक सुरक्षित कॉपी
इंडेक्स वेरिएबल के बिना `p_strlen` और `p_strcpy` लिखें। फिर `size_t safe_copy(char *dst, size_t cap, const char *src)` लिखें जो अधिकतम `cap-1` कैरेक्टर कॉपी करे और **हमेशा** `'\0'` जोड़े।

**उदाहरण:** `safe_copy(small[4], "overflow")` → `"ove"`

<details><summary>संकेत</summary>

लंबाई = `end pointer - start pointer`। `while ((*dst++ = *src++) != '\0');` टर्मिनेटर समेत स्ट्रिंग कॉपी करता है।
</details>

📄 समाधान: `solutions/p15_my_strlen_strcpy.c`

---

<a id="p16--classify-characters"></a>
### P16 🟢 कैरेक्टरों का वर्गीकरण
**`ctype.h` के बिना** स्वर, व्यंजन, अंक, स्पेस और बाक़ी कैरेक्टर गिनें। पाँचों गिनती वाला struct लौटाएँ।

**उदाहरण:** `"Hello World 2026!"` → v=3 c=7 d=4 s=2 o=1

<details><summary>संकेत</summary>

अक्षर `'a'..'z'` या `'A'..'Z'` हैं। पहले छोटे अक्षर में बदलें: बड़े अक्षरों के लिए `c + 32`।
</details>

📄 समाधान: `solutions/p16_char_classes.c`

---

<a id="p17--valid-palindrome"></a>
### P17 🟡 मान्य पैलिंड्रोम
केस और गैर-अक्षरांकीय कैरेक्टरों को अनदेखा करें।

**उदाहरण:** `"A man, a plan, a canal: Panama"` → true · `"race a car"` → false

<details><summary>संकेत</summary>

दोनों सिरों से दो पॉइंटर इस्तेमाल करें, और जो कैरेक्टर अक्षर या अंक नहीं हैं उन्हें छोड़ दें।
</details>
<details><summary>तरीका</summary>

जब `l < r`: अगर `*l` बेकार है, तो `l++`; वरना अगर `*r` बेकार है, तो `r--`; वरना छोटे अक्षर रूप की तुलना करें और दोनों खिसकाएँ। O(n) समय, O(1) जगह। ख़ाली और पूरी बेकार स्ट्रिंग पैलिंड्रोम मानी जाती हैं।
</details>

📄 समाधान: `solutions/p17_palindrome.c`

---

<a id="p18--case-conversion"></a>
### P18 🟢 केस बदलना
उसी जगह काम करने वाले `to_upper`, `to_lower` और `toggle_case` लिखें।

**उदाहरण:** `toggle_case("DsA In c")` → `"dSa iN C"`

<details><summary>संकेत</summary>

`'a' - 'A' == 32`। अक्षरों के लिए `c ^ 32` केस पलट देता है (बिट 5)।
</details>

📄 समाधान: `solutions/p18_case_convert.c`

---

<a id="p19--reverse-the-words-of-a-sentence"></a>
### P19 🟡 वाक्य के शब्द उलटें
उसी जगह करें। शब्द एक-एक स्पेस से अलग हैं।

**उदाहरण:** `"I love DSA in C"` → `"C in DSA love I"`

<details><summary>संकेत</summary>

दो बार उलटें।
</details>
<details><summary>तरीका</summary>

1. पूरी स्ट्रिंग उलटें: `"C ni ASD evol I"`।
2. हर शब्द उलटें: `"C in DSA love I"`।

O(n) समय, O(1) जगह।
</details>

📄 समाधान: `solutions/p19_reverse_words.c`

---

<a id="p20--anagram-check"></a>
### P20 🟢 एनाग्राम जाँच
दो छोटे अक्षरों की स्ट्रिंग एनाग्राम हैं अगर उनमें वही अक्षर उतनी ही बार आते हैं।

**उदाहरण:** `listen/silent` → हाँ · `rat/car` → नहीं

<details><summary>संकेत</summary>

`int freq[26]` इस्तेमाल करें, जहाँ अक्षर `c` का इंडेक्स `c - 'a'` है।
</details>
<details><summary>तरीका</summary>

पहली स्ट्रिंग के हर कैरेक्टर के लिए +1 और दूसरी के हर कैरेक्टर के लिए −1 जोड़ें। ये तभी एनाग्राम हैं जब सभी 26 काउंटर 0 पर ख़त्म हों। O(n)। यह *फ़्रीक्वेंसी ऐरे* तरकीब हैशिंग प्रश्नों में लगातार काम आती है।
</details>

📄 समाधान: `solutions/p20_anagram.c`

---

<a id="p21--your-own-strstr"></a>
### P21 🟡 अपना ख़ुद का strstr
`int find_sub(const char *text, const char *pat)` `text` में `pat` का पहला इंडेक्स या −1 लौटाता है।

**उदाहरण:** `("hello world","wor")` → 6 · `("aaaab","aab")` → 2

<details><summary>संकेत</summary>

0 से `n - m` तक हर शुरुआत `i` आज़माएँ, और `pat` की कैरेक्टर-दर-कैरेक्टर तुलना करें।
</details>
<details><summary>तरीका</summary>

यह सीधा-सादा पैटर्न मिलान है, सबसे बुरी स्थिति में O(n·m)। फ़ेज़ 3 KMP सिखाता है, जो इसे O(n+m) में करता है। ख़ाली पैटर्न इंडेक्स 0 पर मेल खाता है।
</details>

📄 समाधान: `solutions/p21_my_strstr.c`

---

<a id="p22--atoi-and-itoa"></a>
### P22 🔴 atoi और itoa
(a) `my_atoi`: शुरू के स्पेस छोड़ें, वैकल्पिक चिह्न पढ़ें, फिर पहले गैर-अंक तक अंक पढ़ें। `"   -42abc"` → −42।
(b) `my_itoa(int, char *buf)`: `-450` → `"-450"`। यह `0` और `INT_MIN` के लिए भी चलना चाहिए।

<details><summary>संकेत</summary>

atoi: `result = result * 10 + (c - '0')`। itoa: बार-बार `v % 10` लें; अंक उलटे क्रम में आते हैं।
</details>
<details><summary>तरीका</summary>

itoa के लिए पहले मान को `long long` में कॉपी करें। `-INT_MIN` `int` में नहीं समाता, पर `long long` में समा जाता है। अंक आख़िर से पहले तक लिखें, संख्या ऋणात्मक थी तो `'-'` जोड़ें, फिर बफ़र उलटें।
</details>

📄 समाधान: `solutions/p22_atoi_itoa.c`

---

<a id="d-double-pointers--2d-arrays"></a>
## D. डबल पॉइंटर और 2D ऐरे

<a id="p23--allocate-through-an-output-pointer"></a>
### P23 🟡 आउटपुट पॉइंटर के ज़रिए आवंटन
`int make_range(int n, int **out)` 1..n से भरे `n` int आवंटित करके कॉलर को देता है। विफलता पर (या `n <= 0` पर) `*out = NULL` करें और 0 लौटाएँ।

<details><summary>संकेत</summary>

कॉलर का `int *` बदलने के लिए फ़ंक्शन को `int **` चाहिए। मुख्य लाइन है `*out = arr;`।
</details>

📄 समाधान: `solutions/p23_alloc_out_param.c`

---

<a id="p24--matrix-transpose-dynamic"></a>
### P24 🟡 मैट्रिक्स ट्रांसपोज़ (डायनेमिक)
रो पॉइंटर के रूप में रखी `rows × cols` मैट्रिक्स दी गई है, एक **नई** `cols × rows` मैट्रिक्स लौटाएँ जहाँ `T[j][i] = M[i][j]`। सब मुक्त करें।

<details><summary>संकेत</summary>

पहले `alloc2d(r, c)` और `free2d(m, r)` सहायक लिखें। अगर आवंटन बीच में विफल हो, तो पहले से आवंटित पंक्तियाँ मुक्त करें।
</details>

📄 समाधान: `solutions/p24_transpose.c`

---

<a id="p25--matrix-multiplication-flat-arrays"></a>
### P25 🟡 मैट्रिक्स गुणा (सपाट ऐरे)
`A` `n×m` है और `B` `m×p` है। `C = A·B` को सपाट `n×p` ऐरे के रूप में लौटाएँ।

**उदाहरण:** `[1 2 3; 4 5 6] · [7 8; 9 10; 11 12]` = `[58 64; 139 154]`

<details><summary>संकेत</summary>

`cols` कॉलम वाली सपाट मैट्रिक्स का एलिमेंट (i, j) इंडेक्स `i*cols + j` पर है। `calloc` इस्तेमाल करें ताकि योग 0 से शुरू हों।
</details>
<details><summary>तरीका</summary>

तीन नेस्टेड लूप इस्तेमाल करें: `C[i][j] += A[i][k] * B[k][j]`। यह O(n·m·p) है। फ़ेज़ 11 Strassen के तेज़ एल्गोरिदम का ज़िक्र करता है।
</details>

📄 समाधान: `solutions/p25_matrix_multiply.c`

---

<a id="p26--sort-an-array-of-strings-with-qsort"></a>
### P26 🔴 qsort से स्ट्रिंगों का ऐरे सॉर्ट करें
`const char *names[]` को (a) वर्णानुक्रम में, और (b) लंबाई के हिसाब से सॉर्ट करें, बराबरी पर वर्णानुक्रम।

<details><summary>संकेत</summary>

qsort कम्पेरेटर को **एलिमेंटों के पॉइंटर** देता है। हर एलिमेंट `const char *` है, इसलिए कम्पेरेटर को `const char **` मिलता है।
</details>
<details><summary>तरीका</summary>

`const char *s1 = *(const char *const *)a;` फिर `return strcmp(s1, s2);`। एक बहुत आम बग है `a` को सीधे `strcmp` में भेजना। वह पॉइंटरों के बाइट की तुलना करता है, स्ट्रिंगों की नहीं।
</details>

📄 समाधान: `solutions/p26_sort_strings.c`

---

<a id="e-structures--linked-nodes"></a>
## E. स्ट्रक्चर और लिंक्ड नोड

<a id="p27--student-records"></a>
### P27 🟢 छात्र रिकॉर्ड
`Student {roll, name, cgpa}` का उपयोग करके `topper()` (struct का पॉइंटर लौटाता है), `average()` और `count_above(limit)` लिखें।

<details><summary>संकेत</summary>

`const Student *best` रखें और अधिक CGPA दिखने पर अपडेट करें। struct पॉइंटर के साथ `->` इस्तेमाल करें।
</details>

📄 समाधान: `solutions/p27_student_records.c`

---

<a id="p28--complex-numbers"></a>
### P28 🟢 सम्मिश्र संख्याएँ
`add`, `sub`, `mul` और `abs` के साथ `Complex {re, im}`। struct by value लौटाएँ।

**उदाहरण:** `(3+2i)(1−4i) = 11−10i`

<details><summary>संकेत</summary>

`(a+bi)(c+di) = (ac−bd) + (ad+bc)i`। कंपाउंड लिटरल: `return (Complex){x, y};`। `sqrt` के लिए `-lm` से लिंक करें।
</details>

📄 समाधान: `solutions/p28_complex.c`

---

<a id="p29--multi-key-struct-sorting"></a>
### P29 🟡 कई कुंजियों से struct सॉर्टिंग
`Player {name, score}` को स्कोर से **घटते क्रम** में सॉर्ट करें, और बराबर स्कोर पर नाम से **बढ़ते क्रम** में।

<details><summary>संकेत</summary>

पहली कुंजी की तुलना करें। सिर्फ़ पहली कुंजियाँ बराबर हों तब दूसरी की तुलना करें।
</details>

📄 समाधान: `solutions/p29_sort_structs.c`

---

<a id="p30--linked-list-from-an-array"></a>
### P30 🟡 ऐरे से लिंक्ड लिस्ट
ऐरे के **उसी क्रम** में सिंगली लिंक्ड लिस्ट बनाएँ, फिर उसे प्रिंट करें, उसकी लंबाई और योग निकालें, और `free_list(Node **head)` से मुक्त करें, जो head को NULL भी कर देता है।

**उदाहरण:** `{3,1,4,1,5}` → `3 -> 1 -> 4 -> 1 -> 5 -> NULL`, योग 14

<details><summary>संकेत</summary>

`tail` पॉइंटर रखें ताकि हर जोड़ पूरी लिस्ट पर चलने के बजाय O(1) समय ले।
</details>
<details><summary>तरीका</summary>

पहले नोड के लिए `head = tail = node` करें। हर बाद वाले नोड के लिए `tail->next = node; tail = node;` करें। मुक्त करते समय `free(cur)` बुलाने से पहले `next` सहेजें। यह प्रश्न फ़ेज़ 6 की झलक देता है।
</details>

📄 समाधान: `solutions/p30_list_from_array.c`

---

<a id="f-dynamic-memory"></a>
## F. डायनेमिक मेमोरी

### P31 🟡 StringBuilder
`sb_init`, `sb_append_char`, `sb_append_str` और `sb_free` के साथ बढ़ने वाली स्ट्रिंग बनाएँ। भर जाने पर क्षमता दोगुनी करें, और डेटा को हमेशा `'\0'` पर ख़त्म रखें।

<details><summary>संकेत</summary>

एक सहायक लिखें, `sb_reserve(sb, extra)`, जो `len + extra + 1` बाइट की जगह पक्की करे। हर append फ़ंक्शन पहले इसे बुलाता है।
</details>

📄 समाधान: `solutions/p31_string_builder.c`

---

<a id="p32--pascals-triangle-as-a-jagged-array"></a>
### P32 🟡 असमान ऐरे के रूप में पास्कल त्रिभुज
पंक्ति `i` में `i+1` एलिमेंट हैं। `n` पंक्तियाँ बनाएँ, उन्हें बीच में प्रिंट करें, फिर मुक्त करें।

```
      1
     1 1
    1 2 1
   1 3 3 1
```

<details><summary>संकेत</summary>

`t[i] = malloc((i+1) * sizeof(int))`। किनारे 1 हैं, और `t[i][j] = t[i-1][j-1] + t[i-1][j]`।
</details>

📄 समाधान: `solutions/p32_pascal_jagged.c`

---

<a id="p33--write-your-own-realloc"></a>
### P33 🔴 अपना ख़ुद का realloc लिखें
सिर्फ़ `malloc`, `memcpy` और `free` से `void *my_realloc(void *ptr, size_t old_size, size_t new_size)`। असली व्यवहार की नक़ल करें: NULL `ptr` malloc जैसा काम करे, `new_size == 0` मुक्त करे, `min(old, new)` बाइट कॉपी करें, और विफलता पर NULL लौटाएँ व पुराना ब्लॉक वैध छोड़ें।

<details><summary>संकेत</summary>

नया ब्लॉक पहले आवंटित करें। कॉपी सफल होने के बाद ही पुराना मुक्त करें।
</details>

📄 समाधान: `solutions/p33_my_realloc.c`

---

<a id="g-function-pointers--void-"></a>
## G. फ़ंक्शन पॉइंटर और `void *`

<a id="p34--calculator-with-a-dispatch-table"></a>
### P34 🟡 डिस्पैच टेबल वाला कैलकुलेटर
`+ - * / %` के लिए `{symbol, function pointer}` जोड़े एक टेबल में रखें। `calculate(a, op, b, &result)` ऑपरेटर खोजता है और फ़ंक्शन बुलाता है। अज्ञात ऑपरेटर या शून्य से भाग पर त्रुटि लौटाएँ।

<details><summary>संकेत</summary>

`typedef int (*Op)(int, int, int *);` फिर `TABLE[i].fn(a, b, result)`।
</details>

📄 समाधान: `solutions/p34_calculator_dispatch.c`

---

<a id="p35--generic-for_each"></a>
### P35 🟡 जेनेरिक for_each
`void for_each(void *base, size_t n, size_t size, void (*fn)(void *))` किसी भी टाइप के ऐरे के हर एलिमेंट पर `fn` बुलाता है। इसे int प्रिंट करने, double प्रिंट करने, और int को उसी जगह दोगुना करने के लिए इस्तेमाल करें।

<details><summary>संकेत</summary>

`base` को `char *` में कास्ट करें। एलिमेंट i `p + i * size` पर है।
</details>

📄 समाधान: `solutions/p35_generic_foreach.c`

---

<a id="p36--your-own-generic-sort-same-signature-as-qsort"></a>
### P36 🔴 अपना जेनेरिक सॉर्ट (qsort जैसा ही सिग्नेचर)
`void my_sort(void *base, size_t n, size_t size, int (*cmp)(const void *, const void *))`। इसे insertion sort से बनाएँ, `memcpy` से कच्चे बाइट खिसकाकर। int, double, स्ट्रिंग और struct पर जाँचें।

<details><summary>संकेत</summary>

*कुंजी* के लिए `size` बाइट का एक अस्थायी बफ़र आवंटित करें। बड़े एलिमेंटों को `memcpy` से एक स्लॉट दाएँ खिसकाएँ।
</details>
<details><summary>तरीका</summary>

i = 1..n−1 के लिए: एलिमेंट i को `key` में कॉपी करें। `j = i` करें। जब तक `j > 0` और `cmp(elem[j-1], key) > 0`, `elem[j-1]` को `elem[j]` में कॉपी करें और `j--` करें। अंत में `key` को `elem[j]` में कॉपी करें। यह प्रश्न फ़ेज़ 0 की हर चीज़ जोड़ता है: `void *`, बाइट अंकगणित, `memcpy`, फ़ंक्शन पॉइंटर और डायनेमिक मेमोरी।
</details>

📄 समाधान: `solutions/p36_generic_sort.c`

---

<a id="-done"></a>
### ✅ पूरा हुआ?
अगर इनमें से 30+ ख़ुद हल किए और valgrind साफ़ आया, तो आप **फ़ेज़ 1 — जटिलता विश्लेषण** के लिए तैयार हैं।
