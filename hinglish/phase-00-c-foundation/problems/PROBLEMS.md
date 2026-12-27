# Phase 0 — Practice Problems (36)

**Practice ke niyam:**
1. Har problem pehle khud try karo. Use `my_p01.c` jaisi nayi file mein likho.
2. 20 minute se atke ho? **Hint** kholo. Aur 20 minute baad bhi atke? **Approach** kholo.
3. Tabhi `../solutions/` mein poora solution padho.
4. Har solution ke `main` mein `assert` tests hain. Un tests ko apni file mein copy karo aur unhe pass karwao.
5. Apna code `valgrind --leak-check=full` ke under chalao. Use 0 errors aur koi leak nahi dikhana chahiye.

Difficulty: 🟢 aasaan · 🟡 madhyam · 🔴 mushkil (is phase ke hisaab se)

| Section | Problems |
|---------|----------|
| A. Pointer basics | 1 – 6 |
| B. Arrays & pointer arithmetic | 7 – 14 |
| C. Strings | 15 – 22 |
| D. Double pointers & 2D arrays | 23 – 26 |
| E. Structures & linked nodes | 27 – 30 |
| F. Dynamic memory | 31 – 33 |
| G. Function pointers & `void *` | 34 – 36 |

---

## A. Pointer basics

<a id="p01--swap-two-integers"></a>
### P01 🟢 Do integers swap karo
`void swap(int *a, int *b)` likho. Bonus: XOR se bina temporary variable ke swap karo, aur samjhao ki dono pointers ek hi variable ko point karein to kya gadbad hoti hai.

**Example:** `x=3, y=8` → `x=8, y=3`

<details><summary>Hint</summary>

`*a` ko temporary mein save karo, `*b` ko `*a` mein copy karo, phir temporary ko `*b` mein. XOR ke liye: `a ^= b; b ^= a; a ^= b;`
</details>
<details><summary>Approach</summary>

Addresses bhejo taaki function caller ke variables mein likh sake. Same address par XOR swap `x ^ x = 0` deta hai, jo value mita deta hai, isliye `if (a == b) return;` se bachao karna padta hai.
</details>

📄 Solution: `solutions/p01_swap.c`

---

<a id="p02--several-results-from-one-function"></a>
### P02 🟢 Ek function se kai results
`int calc(int a, int b, int *sum, int *diff, int *prod, double *quot)` likho. Ye chaaron results bharta hai aur `b == 0` ho to `0` return karta hai (tab quotient undefined hai), warna `1`.

**Example:** `7, 2` → sum 9, diff 5, prod 14, quot 3.50

<details><summary>Hint</summary>

Har pointer ke through likho: `*sum = a + b;`. Asli division ke liye cast karo: `(double)a / b`.
</details>
<details><summary>Approach</summary>

Ye *output parameter* pattern hai. Return value success ya failure batati hai, aur pointers results le jaate hain. Aage ke saare data structures ye style use karte hain (`int stack_pop(Stack *s, int *out)`).
</details>

📄 Solution: `solutions/p02_output_params.c`

---

<a id="p03--traverse-with-a-pointer-only"></a>
### P03 🟢 Sirf pointer se traverse karo
`int arr[5]` ke har element ka address aur value pointer se print karo, **bina `[]` ke**. Phir check karo ki lagatar addresses mein theek `sizeof(int)` bytes ka antar hai.

<details><summary>Hint</summary>

`int *p = arr;` phir loop mein `p++`. Bytes naapne ke liye ghatane se pehle dono pointers ko `char *` mein cast karo.
</details>
<details><summary>Approach</summary>

`p++` `sizeof(int)` bytes khiskata hai. `(char *)q - (char *)(q - 1)` bytes mein antar deta hai, kyunki `char` 1 byte ka hai.
</details>

📄 Solution: `solutions/p03_pointer_traverse.c`

---

<a id="p04--return-a-pointer"></a>
### P04 🟢 Pointer return karo
(a) `void add_n(int *x, int n)` caller ke variable mein `n` jodta hai.
(b) `int *max_ptr(int *a, int *b)` bade wale ka **pointer** return karta hai. Return hue pointer se bade variable ko 0 set karo.

**Example:** `p=4, q=9` → `max_ptr` `&q` return karta hai; `*big = 0` ke baad `q == 0`.

<details><summary>Hint</summary>

`return (*a >= *b) ? a : b;` address return karta hai, value nahi.
</details>
<details><summary>Approach</summary>

Caller ke apne variable ka pointer return karna safe hai, kyunki wo variable return ke baad bhi hai. Local variable ka pointer return karna safe **nahi** hai (README, section 14 dekho).
</details>

📄 Solution: `solutions/p04_max_ptr.c`

---

<a id="p05--predict-the-output"></a>
### P05 🟡 Output predict karo
Chalane se **pehle** kaagaz par trace karo:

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
`a, b, *p, *q` aur `x, y, z` aur aakhri array kya hain?

<details><summary>Hint</summary>

`a`, `b`, `p` aur `q` ke liye boxes banao. Har line ke baad boxes aur arrows update karo. `*r++` pehle padhta hai, phir `r` khiskata hai. `++*r` value badhata hai.
</details>
<details><summary>Answer</summary>

`14 20 20 14`, phir `x=2, y=4, z=4`, aur array `{1, 2, 4, 4}` ban jaata hai.
</details>

📄 Solution: `solutions/p05_trace.c` (comments mein line-by-line trace bhi hai)

---

<a id="p06--rotate-three-variables"></a>
### P06 🟢 Teen variables rotate karo
`void rotate3(int *a, int *b, int *c)`: a ko b ki value milti hai, b ko c ki, c ko a ki.
`(1,2,3)` → `(2,3,1)`. Teen baar rotate karne par original values wapas aani chahiye.

<details><summary>Hint</summary>

Sirf ek value save karni hai.
</details>

📄 Solution: `solutions/p06_rotate_three.c`

---

## B. Arrays & pointer arithmetic

<a id="p07--reverse-an-array-in-place-two-pointers"></a>
### P07 🟢 Array ko in place reverse karo (two pointers)
`int arr[n]` ko do pointers se reverse karo, bina `[]` aur bina doosre array ke.

**Example:** `[1 2 3 4 5]` → `[5 4 3 2 1]`

<details><summary>Hint</summary>

`left = arr`, `right = arr + n - 1`. Swap karo, phir `left++` aur `right--`, jab tak `left < right`.
</details>
<details><summary>Approach</summary>

**Two-pointer technique** dono siron se andar ki taraf chalti hai. Ye O(n) time aur O(1) extra space leti hai, aur Phase 3 mein har jagah aati hai. Edge cases test karo: even length, length 1 aur length 0.
</details>

📄 Solution: `solutions/p07_reverse_array.c`

---

<a id="p08--largest-and-second-largest-in-one-pass"></a>
### P08 🟡 Ek pass mein sabse bada aur doosra sabse bada
Ek hi loop mein sabse badi aur doosri sabse badi **alag** values output parameters se return karo. Agar alag doosri value na ho to 0 return karo.

**Examples:** `[12 35 1 10 34 1]` → 35, 34  ·  `[10 10 10]` → koi nahi  ·  `[5 5 3]` → 5, 3

<details><summary>Hint</summary>

`first` aur `second` rakho. Jab `x > first`, purana `first` `second` ban jaata hai.
</details>
<details><summary>Approach</summary>

Har x ke liye:
- agar `x > first`, to `second = first; first = x;`
- warna agar `x < first && x > second`, to `second = x;`

Ek flag (ya dhyaan se `INT_MIN`) use karo ye jaanne ke liye ki `second` set hua ya nahi. Is tarah negative inputs bhi chalte hain.
</details>

📄 Solution: `solutions/p08_two_largest.c`

---

<a id="p09--count-even-and-odd-pointer-range"></a>
### P09 🟢 Even aur odd gino (pointer range)
`void count_even_odd(const int *begin, const int *end, int *evens, int *odds)` jahan `end` aakhri element ke **ek aage** point karta hai. Negative numbers ke liye bhi chalna chahiye.

<details><summary>Hint</summary>

C mein `-3 % 2 == -1`. Isliye even ke liye `x % 2 == 0` test karo aur baaki sab ko odd maano. `== 1` test mat karo.
</details>

📄 Solution: `solutions/p09_even_odd.c`

---

<a id="p10--search-returning-a-pointer"></a>
### P10 🟢 Pointer return karne wala search
`int *find(int *arr, int n, int key)` **pehle** match ka pointer ya `NULL` return karta hai. Result se index (`hit - arr`) nikaalo aur element badlo.

<details><summary>Hint</summary>

Same array ke do pointers ghatane se unke beech elements ki ginti milti hai (`ptrdiff_t`, `%td` se print).
</details>

📄 Solution: `solutions/p10_search_ptr.c`

---

<a id="p11--copy-arrays-three-ways"></a>
### P11 🟢 Arrays teen tareeke se copy karo
(a) pointer style mein `copy(dst, src, n)`, (b) `copy_reverse(dst, src, n)`, (c) `int *duplicate(const int *src, int n)` jo nayi heap copy return kare (caller use free karta hai).

<details><summary>Hint</summary>

`*dst++ = *src++;` ek element copy karta hai aur dono pointers aage badhata hai.
</details>

📄 Solution: `solutions/p11_copy_array.c`

---

<a id="p12--left-rotate-by-k"></a>
### P12 🟡 k se left rotate
Array ko `k` positions left **in place** rotate karo, O(1) extra space ke saath. `k` `n` se bada ho sakta hai.

**Example:** `[1 2 3 4 5], k=2` → `[3 4 5 1 2]`

<details><summary>Hint</summary>

Teen reversals.
</details>
<details><summary>Approach</summary>

`k %= n`. Pehle `k` elements reverse karo, baaki `n-k` reverse karo, phir poora array reverse karo:
`[1 2|3 4 5]` → `[2 1|3 4 5]` → `[2 1|5 4 3]` → `[3 4 5 1 2]`. Ye O(n) time aur O(1) space hai.
</details>

📄 Solution: `solutions/p12_rotate_left.c`

---

<a id="p13--remove-duplicates-from-a-sorted-array"></a>
### P13 🟡 Sorted array se duplicates hatao
In place karo aur nayi length return karo.

**Example:** `[1 1 2 2 2 3]` → length 3, array `[1 2 3 ...]` se shuru

<details><summary>Hint</summary>

Do indices use karo: ek har element padhta hai, doosra sirf nayi values likhta hai.
</details>
<details><summary>Approach</summary>

`write = 1`. `read` 1 se n-1 tak: agar `a[read] != a[write-1]`, to `a[write++] = a[read]`. Array sorted hai isliye duplicates hamesha agal-bagal hote hain. O(n).
</details>

📄 Solution: `solutions/p13_remove_duplicates.c`

---

<a id="p14--merge-two-sorted-arrays"></a>
### P14 🟡 Do sorted arrays merge karo
Dono ke saare elements wala naya `malloc` kiya sorted array return karo.

**Example:** `[1 4 7]` + `[2 3 8 9]` → `[1 2 3 4 7 8 9]`

<details><summary>Hint</summary>

Teen indices rakho. Har kadam par `a[i]` aur `b[j]` mein se chhota lo.
</details>
<details><summary>Approach</summary>

Jab tak dono arrays mein elements bache hain, chhota copy karo. Phir doosre array ka bacha hua copy karo. Ye O(n+m) time leta hai aur bilkul Merge Sort (Phase 5) ka *merge* step hai.
</details>

📄 Solution: `solutions/p14_merge_sorted.c`

---

## C. Strings

<a id="p15--strlen-and-strcpy-pointer-style--a-safe-copy"></a>
### P15 🟢 strlen aur strcpy, pointer style + ek safe copy
Index variables ke bina `p_strlen` aur `p_strcpy` likho. Phir `size_t safe_copy(char *dst, size_t cap, const char *src)` likho jo zyada se zyada `cap-1` characters copy kare aur **hamesha** `'\0'` jode.

**Example:** `safe_copy(small[4], "overflow")` → `"ove"`

<details><summary>Hint</summary>

Length = `end pointer - start pointer`. `while ((*dst++ = *src++) != '\0');` terminator samet string copy karta hai.
</details>

📄 Solution: `solutions/p15_my_strlen_strcpy.c`

---

<a id="p16--classify-characters"></a>
### P16 🟢 Characters ko classify karo
**`ctype.h` ke bina** vowels, consonants, digits, spaces aur baaki characters gino. Paanchon ginti wala struct return karo.

**Example:** `"Hello World 2026!"` → v=3 c=7 d=4 s=2 o=1

<details><summary>Hint</summary>

Letters `'a'..'z'` ya `'A'..'Z'` hain. Pehle lowercase mein badlo: uppercase letters ke liye `c + 32`.
</details>

📄 Solution: `solutions/p16_char_classes.c`

---

### P17 🟡 Valid palindrome
Case aur non-alphanumeric characters ko ignore karo.

**Examples:** `"A man, a plan, a canal: Panama"` → true · `"race a car"` → false

<details><summary>Hint</summary>

Dono siron se do pointers use karo, aur jo characters letter ya digit nahi hain unhe chhod do.
</details>
<details><summary>Approach</summary>

Jab `l < r`: agar `*l` bekaar hai, to `l++`; warna agar `*r` bekaar hai, to `r--`; warna lowercase roop compare karo aur dono khiskao. O(n) time, O(1) space. Khaali aur poori bekaar strings palindrome maani jaati hain.
</details>

📄 Solution: `solutions/p17_palindrome.c`

---

### P18 🟢 Case conversion
In-place `to_upper`, `to_lower` aur `toggle_case` likho.

**Example:** `toggle_case("DsA In c")` → `"dSa iN C"`

<details><summary>Hint</summary>

`'a' - 'A' == 32`. Letters ke liye `c ^ 32` case palat deta hai (bit 5).
</details>

📄 Solution: `solutions/p18_case_convert.c`

---

<a id="p19--reverse-the-words-of-a-sentence"></a>
### P19 🟡 Sentence ke words ulto
In place karo. Words ek-ek space se alag hain.

**Example:** `"I love DSA in C"` → `"C in DSA love I"`

<details><summary>Hint</summary>

Do baar reverse karo.
</details>
<details><summary>Approach</summary>

1. Poori string reverse karo: `"C ni ASD evol I"`.
2. Har word reverse karo: `"C in DSA love I"`.

O(n) time, O(1) space.
</details>

📄 Solution: `solutions/p19_reverse_words.c`

---

### P20 🟢 Anagram check
Do lowercase strings anagram hain agar unmein same letters same baar aate hain.

**Examples:** `listen/silent` → haan · `rat/car` → nahi

<details><summary>Hint</summary>

`int freq[26]` use karo, jahan letter `c` ka index `c - 'a'` hai.
</details>
<details><summary>Approach</summary>

Pehli string ke har character ke liye +1 aur doosri ke har character ke liye −1 jodo. Ye tabhi anagram hain jab saare 26 counters 0 par khatam hon. O(n). Ye *frequency array* trick hashing problems mein lagatar use hoti hai.
</details>

📄 Solution: `solutions/p20_anagram.c`

---

<a id="p21--your-own-strstr"></a>
### P21 🟡 Apna khud ka strstr
`int find_sub(const char *text, const char *pat)` `text` mein `pat` ka pehla index ya −1 return karta hai.

**Examples:** `("hello world","wor")` → 6 · `("aaaab","aab")` → 2

<details><summary>Hint</summary>

0 se `n - m` tak har start `i` try karo, aur `pat` ko character by character compare karo.
</details>
<details><summary>Approach</summary>

Ye naive pattern matching hai, worst case mein O(n·m). Phase 3 KMP sikhata hai, jo ise O(n+m) mein karta hai. Khaali pattern index 0 par match karta hai.
</details>

📄 Solution: `solutions/p21_my_strstr.c`

---

<a id="p22--atoi-and-itoa"></a>
### P22 🔴 atoi aur itoa
(a) `my_atoi`: shuru ke spaces chhodo, optional sign padho, phir pehle non-digit tak digits padho. `"   -42abc"` → −42.
(b) `my_itoa(int, char *buf)`: `-450` → `"-450"`. Ye `0` aur `INT_MIN` ke liye bhi chalna chahiye.

<details><summary>Hint</summary>

atoi: `result = result * 10 + (c - '0')`. itoa: baar baar `v % 10` lo; digits ulte kram mein aate hain.
</details>
<details><summary>Approach</summary>

itoa ke liye pehle value ko `long long` mein copy karo. `-INT_MIN` `int` mein nahi aata, par `long long` mein aa jaata hai. Digits aakhir se pehle tak likho, number negative tha to `'-'` jodo, phir buffer reverse karo.
</details>

📄 Solution: `solutions/p22_atoi_itoa.c`

---

## D. Double pointers & 2D arrays

<a id="p23--allocate-through-an-output-pointer"></a>
### P23 🟡 Output pointer ke through allocate karo
`int make_range(int n, int **out)` 1..n se bhare `n` ints allocate karke caller ko deta hai. Failure par (ya `n <= 0` par) `*out = NULL` set karo aur 0 return karo.

<details><summary>Hint</summary>

Caller ka `int *` badalne ke liye function ko `int **` chahiye. Mukhya line hai `*out = arr;`.
</details>

📄 Solution: `solutions/p23_alloc_out_param.c`

---

### P24 🟡 Matrix transpose (dynamic)
Row pointers ke roop mein rakhi `rows × cols` matrix di gayi hai, ek **nayi** `cols × rows` matrix return karo jahan `T[j][i] = M[i][j]`. Sab free karo.

<details><summary>Hint</summary>

Pehle `alloc2d(r, c)` aur `free2d(m, r)` helpers likho. Agar allocation beech mein fail ho, to pehle se allocate hui rows free karo.
</details>

📄 Solution: `solutions/p24_transpose.c`

---

### P25 🟡 Matrix multiplication (flat arrays)
`A` `n×m` hai aur `B` `m×p` hai. `C = A·B` ko flat `n×p` array ke roop mein return karo.

**Example:** `[1 2 3; 4 5 6] · [7 8; 9 10; 11 12]` = `[58 64; 139 154]`

<details><summary>Hint</summary>

`cols` columns wali flat matrix ka element (i, j) index `i*cols + j` par hai. `calloc` use karo taaki sums 0 se shuru hon.
</details>
<details><summary>Approach</summary>

Teen nested loops use karo: `C[i][j] += A[i][k] * B[k][j]`. Ye O(n·m·p) hai. Phase 11 Strassen ke tez algorithm ka zikr karta hai.
</details>

📄 Solution: `solutions/p25_matrix_multiply.c`

---

<a id="p26--sort-an-array-of-strings-with-qsort"></a>
### P26 🔴 qsort se strings ka array sort karo
`const char *names[]` ko (a) alphabetically, aur (b) length ke hisaab se sort karo, barabari par alphabetical kram.

<details><summary>Hint</summary>

qsort comparator ko **elements ke pointers** deta hai. Har element `const char *` hai, isliye comparator ko `const char **` milta hai.
</details>
<details><summary>Approach</summary>

`const char *s1 = *(const char *const *)a;` phir `return strcmp(s1, s2);`. Ek bahut aam bug hai `a` ko seedha `strcmp` mein bhejna. Wo pointers ke bytes compare karta hai, strings nahi.
</details>

📄 Solution: `solutions/p26_sort_strings.c`

---

## E. Structures & linked nodes

### P27 🟢 Student records
`Student {roll, name, cgpa}` use karke `topper()` (struct ka pointer return karta hai), `average()` aur `count_above(limit)` likho.

<details><summary>Hint</summary>

`const Student *best` rakho aur zyada CGPA dikhne par update karo. Struct pointers ke saath `->` use karo.
</details>

📄 Solution: `solutions/p27_student_records.c`

---

### P28 🟢 Complex numbers
`add`, `sub`, `mul` aur `abs` ke saath `Complex {re, im}`. Structs by value return karo.

**Example:** `(3+2i)(1−4i) = 11−10i`

<details><summary>Hint</summary>

`(a+bi)(c+di) = (ac−bd) + (ad+bc)i`. Compound literal: `return (Complex){x, y};`. `sqrt` ke liye `-lm` se link karo.
</details>

📄 Solution: `solutions/p28_complex.c`

---

<a id="p29--multi-key-struct-sorting"></a>
### P29 🟡 Kai keys se struct sorting
`Player {name, score}` ko score se **ghatte kram** mein sort karo, aur barabar score par naam se **badhte kram** mein.

<details><summary>Hint</summary>

Pehli key compare karo. Sirf pehli keys barabar hon tab doosri key compare karo.
</details>

📄 Solution: `solutions/p29_sort_structs.c`

---

<a id="p30--linked-list-from-an-array"></a>
### P30 🟡 Array se linked list
Array ke **same kram** mein singly linked list banao, phir use print karo, uski length aur sum nikaalo, aur `free_list(Node **head)` se free karo, jo head ko NULL bhi kar deta hai.

**Example:** `{3,1,4,1,5}` → `3 -> 1 -> 4 -> 1 -> 5 -> NULL`, sum 14

<details><summary>Hint</summary>

`tail` pointer rakho taaki har append poori list par chalne ke bajaye O(1) time le.
</details>
<details><summary>Approach</summary>

Pehle node ke liye `head = tail = node` set karo. Har baad wale node ke liye `tail->next = node; tail = node;` karo. Free karte waqt `free(cur)` bulane se pehle `next` save karo. Ye problem Phase 6 ki jhalak deta hai.
</details>

📄 Solution: `solutions/p30_list_from_array.c`

---

## F. Dynamic memory

### P31 🟡 StringBuilder
`sb_init`, `sb_append_char`, `sb_append_str` aur `sb_free` ke saath badhne wali string banao. Bhar jaane par capacity double karo, aur data ko hamesha `'\0'` par khatam rakho.

<details><summary>Hint</summary>

Ek helper likho, `sb_reserve(sb, extra)`, jo `len + extra + 1` bytes ki jagah pakki kare. Har append function pehle ise bulata hai.
</details>

📄 Solution: `solutions/p31_string_builder.c`

---

<a id="p32--pascals-triangle-as-a-jagged-array"></a>
### P32 🟡 Jagged array ke roop mein Pascal's triangle
Row `i` mein `i+1` elements hain. `n` rows banao, unhe beech mein print karo, phir free karo.

```
      1
     1 1
    1 2 1
   1 3 3 1
```

<details><summary>Hint</summary>

`t[i] = malloc((i+1) * sizeof(int))`. Kinare 1 hain, aur `t[i][j] = t[i-1][j-1] + t[i-1][j]`.
</details>

📄 Solution: `solutions/p32_pascal_jagged.c`

---

<a id="p33--write-your-own-realloc"></a>
### P33 🔴 Apna khud ka realloc likho
Sirf `malloc`, `memcpy` aur `free` se `void *my_realloc(void *ptr, size_t old_size, size_t new_size)`. Asli bartav copy karo: NULL `ptr` malloc jaisa kaam kare, `new_size == 0` free kare, `min(old, new)` bytes copy karo, aur failure par NULL return karo aur purana block valid chhodo.

<details><summary>Hint</summary>

Naya block pehle allocate karo. Copy safal hone ke baad hi purana free karo.
</details>

📄 Solution: `solutions/p33_my_realloc.c`

---

## G. Function pointers & `void *`

<a id="p34--calculator-with-a-dispatch-table"></a>
### P34 🟡 Dispatch table wala calculator
`+ - * / %` ke liye `{symbol, function pointer}` jodiyan ek table mein rakho. `calculate(a, op, b, &result)` operator dhoondhta hai aur function bulata hai. Anjaan operator ya zero se division par error return karo.

<details><summary>Hint</summary>

`typedef int (*Op)(int, int, int *);` phir `TABLE[i].fn(a, b, result)`.
</details>

📄 Solution: `solutions/p34_calculator_dispatch.c`

---

### P35 🟡 Generic for_each
`void for_each(void *base, size_t n, size_t size, void (*fn)(void *))` kisi bhi type ke array ke har element par `fn` bulata hai. Ise ints print karne, doubles print karne, aur ints ko in place double karne ke liye use karo.

<details><summary>Hint</summary>

`base` ko `char *` mein cast karo. Element i `p + i * size` par hai.
</details>

📄 Solution: `solutions/p35_generic_foreach.c`

---

<a id="p36--your-own-generic-sort-same-signature-as-qsort"></a>
### P36 🔴 Apna generic sort (qsort jaisa hi signature)
`void my_sort(void *base, size_t n, size_t size, int (*cmp)(const void *, const void *))`. Ise insertion sort se banao, `memcpy` se raw bytes khiskakar. Ints, doubles, strings aur structs par test karo.

<details><summary>Hint</summary>

*Key* ke liye `size` bytes ka ek temporary buffer allocate karo. Bade elements ko `memcpy` se ek slot daayein khiskao.
</details>
<details><summary>Approach</summary>

i = 1..n−1 ke liye: element i ko `key` mein copy karo. `j = i` set karo. Jab tak `j > 0` aur `cmp(elem[j-1], key) > 0`, `elem[j-1]` ko `elem[j]` mein copy karo aur `j--` karo. Aakhir mein `key` ko `elem[j]` mein copy karo. Ye problem Phase 0 ki har cheez jodta hai: `void *`, byte arithmetic, `memcpy`, function pointers aur dynamic memory.
</details>

📄 Solution: `solutions/p36_generic_sort.c`

---

<a id="-done"></a>
### ✅ Ho gaya?
Agar inmein se 30+ khud solve kiye aur valgrind saaf aaya, to aap **Phase 1 — Complexity Analysis** ke liye taiyaar ho.
