# Phase 0 — Practice Problems (36)

**Rules for practice:**
1. Try every problem yourself first. Write it in a new file such as `my_p01.c`.
2. Stuck for 20 minutes? Open the **Hint**. Still stuck after another 20? Open the **Approach**.
3. Only then read the full solution in `../solutions/`.
4. Every solution has `assert` tests in `main`. Copy those tests into your own file and make them pass.
5. Run your code under `valgrind --leak-check=full`. It must report 0 errors and no leaks.

Difficulty: 🟢 easy · 🟡 medium · 🔴 hard (for this phase)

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

### P01 🟢 Swap two integers
Write `void swap(int *a, int *b)`. Bonus: swap without a temporary variable using XOR, and explain what goes wrong if both pointers point to the same variable.

**Example:** `x=3, y=8` → `x=8, y=3`

<details><summary>Hint</summary>

Save `*a` in a temporary, copy `*b` into `*a`, then copy the temporary into `*b`. For XOR: `a ^= b; b ^= a; a ^= b;`
</details>
<details><summary>Approach</summary>

Pass addresses so the function can write into the caller's variables. XOR swap on the same address gives `x ^ x = 0`, which destroys the value, so you have to guard with `if (a == b) return;`.
</details>

📄 Solution: `solutions/p01_swap.c`

---

### P02 🟢 Several results from one function
Write `int calc(int a, int b, int *sum, int *diff, int *prod, double *quot)`. It fills all four results and returns `0` if `b == 0` (the quotient is then undefined), otherwise `1`.

**Example:** `7, 2` → sum 9, diff 5, prod 14, quot 3.50

<details><summary>Hint</summary>

Write through each pointer: `*sum = a + b;`. For real division, cast: `(double)a / b`.
</details>
<details><summary>Approach</summary>

This is the *output parameter* pattern. The return value carries success or failure, and the pointers carry the results. All later data structures use this style (`int stack_pop(Stack *s, int *out)`).
</details>

📄 Solution: `solutions/p02_output_params.c`

---

### P03 🟢 Traverse with a pointer only
Print the address and value of every element of `int arr[5]` using a pointer and **no `[]`**. Then verify that consecutive addresses differ by exactly `sizeof(int)` bytes.

<details><summary>Hint</summary>

`int *p = arr;` then `p++` in the loop. To measure bytes, cast both pointers to `char *` before subtracting.
</details>
<details><summary>Approach</summary>

`p++` moves `sizeof(int)` bytes. `(char *)q - (char *)(q - 1)` gives the gap in bytes, because `char` is 1 byte.
</details>

📄 Solution: `solutions/p03_pointer_traverse.c`

---

### P04 🟢 Return a pointer
(a) `void add_n(int *x, int n)` adds `n` to the caller's variable.
(b) `int *max_ptr(int *a, int *b)` returns a **pointer** to the larger one. Use the returned pointer to set the larger variable to 0.

**Example:** `p=4, q=9` → `max_ptr` returns `&q`; after `*big = 0`, `q == 0`.

<details><summary>Hint</summary>

`return (*a >= *b) ? a : b;` returns the address, not the value.
</details>
<details><summary>Approach</summary>

Returning a pointer to the caller's own variable is safe, because that variable still exists after the return. Returning a pointer to a local variable is **not** safe (see the README, section 14).
</details>

📄 Solution: `solutions/p04_max_ptr.c`

---

### P05 🟡 Predict the output
Trace on paper **before** running:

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
What are `a, b, *p, *q` and `x, y, z` and the final array?

<details><summary>Hint</summary>

Draw boxes for `a`, `b`, `p` and `q`. After every line, update the boxes and the arrows. `*r++` reads first, then moves `r`. `++*r` increments the value.
</details>
<details><summary>Answer</summary>

`14 20 20 14`, then `x=2, y=4, z=4`, and the array becomes `{1, 2, 4, 4}`.
</details>

📄 Solution: `solutions/p05_trace.c` (includes the line-by-line trace in comments)

---

### P06 🟢 Rotate three variables
`void rotate3(int *a, int *b, int *c)`: a takes b's value, b takes c's, c takes a's.
`(1,2,3)` → `(2,3,1)`. Rotating three times should give the original values back.

<details><summary>Hint</summary>

You need to save only one value.
</details>

📄 Solution: `solutions/p06_rotate_three.c`

---

## B. Arrays & pointer arithmetic

### P07 🟢 Reverse an array in place (two pointers)
Reverse `int arr[n]` using two pointers, without `[]` and without a second array.

**Example:** `[1 2 3 4 5]` → `[5 4 3 2 1]`

<details><summary>Hint</summary>

`left = arr`, `right = arr + n - 1`. Swap, then `left++` and `right--`, while `left < right`.
</details>
<details><summary>Approach</summary>

The **two-pointer technique** moves inward from both ends. It takes O(n) time and O(1) extra space, and it shows up all over Phase 3. Test the edge cases: even length, length 1 and length 0.
</details>

📄 Solution: `solutions/p07_reverse_array.c`

---

### P08 🟡 Largest and second largest in one pass
Return the largest and second-largest **distinct** values through output parameters in one loop. Return 0 if there is no distinct second value.

**Examples:** `[12 35 1 10 34 1]` → 35, 34  ·  `[10 10 10]` → none  ·  `[5 5 3]` → 5, 3

<details><summary>Hint</summary>

Keep `first` and `second`. When `x > first`, the old `first` becomes `second`.
</details>
<details><summary>Approach</summary>

For each x:
- if `x > first`, then `second = first; first = x;`
- else if `x < first && x > second`, then `second = x;`

Use a flag (or `INT_MIN` carefully) to know whether `second` has been set. That way negative inputs also work.
</details>

📄 Solution: `solutions/p08_two_largest.c`

---

### P09 🟢 Count even and odd (pointer range)
`void count_even_odd(const int *begin, const int *end, int *evens, int *odds)` where `end` points **one past** the last element. Make it work for negative numbers too.

<details><summary>Hint</summary>

In C, `-3 % 2 == -1`. So test `x % 2 == 0` for even and treat everything else as odd. Don't test `== 1`.
</details>

📄 Solution: `solutions/p09_even_odd.c`

---

### P10 🟢 Search returning a pointer
`int *find(int *arr, int n, int key)` returns a pointer to the **first** match or `NULL`. Use the result to compute the index (`hit - arr`) and to modify the element.

<details><summary>Hint</summary>

Subtracting two pointers into the same array gives the number of elements between them (`ptrdiff_t`, printed with `%td`).
</details>

📄 Solution: `solutions/p10_search_ptr.c`

---

### P11 🟢 Copy arrays three ways
(a) `copy(dst, src, n)` in pointer style, (b) `copy_reverse(dst, src, n)`, (c) `int *duplicate(const int *src, int n)` that returns a new heap copy (the caller frees it).

<details><summary>Hint</summary>

`*dst++ = *src++;` copies one element and moves both pointers forward.
</details>

📄 Solution: `solutions/p11_copy_array.c`

---

### P12 🟡 Left rotate by k
Rotate the array left by `k` positions **in place**, with O(1) extra space. `k` may be larger than `n`.

**Example:** `[1 2 3 4 5], k=2` → `[3 4 5 1 2]`

<details><summary>Hint</summary>

Three reversals.
</details>
<details><summary>Approach</summary>

`k %= n`. Reverse the first `k` elements, reverse the remaining `n-k`, then reverse the whole array:
`[1 2|3 4 5]` → `[2 1|3 4 5]` → `[2 1|5 4 3]` → `[3 4 5 1 2]`. That is O(n) time and O(1) space.
</details>

📄 Solution: `solutions/p12_rotate_left.c`

---

### P13 🟡 Remove duplicates from a sorted array
Do it in place and return the new length.

**Example:** `[1 1 2 2 2 3]` → length 3, array starts `[1 2 3 ...]`

<details><summary>Hint</summary>

Use two indices: one reads every element, the other writes only the new values.
</details>
<details><summary>Approach</summary>

`write = 1`. For `read` from 1 to n-1: if `a[read] != a[write-1]`, then `a[write++] = a[read]`. Because the array is sorted, duplicates are always next to each other. O(n).
</details>

📄 Solution: `solutions/p13_remove_duplicates.c`

---

### P14 🟡 Merge two sorted arrays
Return a new `malloc`'ed sorted array containing all elements of both.

**Example:** `[1 4 7]` + `[2 3 8 9]` → `[1 2 3 4 7 8 9]`

<details><summary>Hint</summary>

Keep three indices. Each step, take the smaller of `a[i]` and `b[j]`.
</details>
<details><summary>Approach</summary>

While both arrays have elements left, copy the smaller one. Then copy whatever is left of the other array. This runs in O(n+m) time and is exactly the *merge* step of Merge Sort (Phase 5).
</details>

📄 Solution: `solutions/p14_merge_sorted.c`

---

## C. Strings

### P15 🟢 strlen and strcpy, pointer style + a safe copy
Write `p_strlen` and `p_strcpy` without index variables. Then write `size_t safe_copy(char *dst, size_t cap, const char *src)` that copies at most `cap-1` characters and **always** adds `'\0'`.

**Example:** `safe_copy(small[4], "overflow")` → `"ove"`

<details><summary>Hint</summary>

Length = `end pointer - start pointer`. `while ((*dst++ = *src++) != '\0');` copies the string including the terminator.
</details>

📄 Solution: `solutions/p15_my_strlen_strcpy.c`

---

### P16 🟢 Classify characters
Count vowels, consonants, digits, spaces and other characters **without `ctype.h`**. Return a struct holding the five counts.

**Example:** `"Hello World 2026!"` → v=3 c=7 d=4 s=2 o=1

<details><summary>Hint</summary>

Letters are `'a'..'z'` or `'A'..'Z'`. Convert to lowercase first: `c + 32` for uppercase letters.
</details>

📄 Solution: `solutions/p16_char_classes.c`

---

### P17 🟡 Valid palindrome
Ignore case and non-alphanumeric characters.

**Examples:** `"A man, a plan, a canal: Panama"` → true · `"race a car"` → false

<details><summary>Hint</summary>

Use two pointers from the ends, and skip characters that aren't letters or digits.
</details>
<details><summary>Approach</summary>

When `l < r`: if `*l` is junk, do `l++`; else if `*r` is junk, do `r--`; else compare the lowercase forms and move both. O(n) time, O(1) space. Empty and all-junk strings count as palindromes.
</details>

📄 Solution: `solutions/p17_palindrome.c`

---

### P18 🟢 Case conversion
Write in-place `to_upper`, `to_lower` and `toggle_case`.

**Example:** `toggle_case("DsA In c")` → `"dSa iN C"`

<details><summary>Hint</summary>

`'a' - 'A' == 32`. For letters, `c ^ 32` flips the case (bit 5).
</details>

📄 Solution: `solutions/p18_case_convert.c`

---

### P19 🟡 Reverse the words of a sentence
Do it in place. Words are separated by single spaces.

**Example:** `"I love DSA in C"` → `"C in DSA love I"`

<details><summary>Hint</summary>

Reverse twice.
</details>
<details><summary>Approach</summary>

1. Reverse the whole string: `"C ni ASD evol I"`.
2. Reverse each word: `"C in DSA love I"`.

O(n) time, O(1) space.
</details>

📄 Solution: `solutions/p19_reverse_words.c`

---

### P20 🟢 Anagram check
Two lowercase strings are anagrams if they contain the same letters the same number of times.

**Examples:** `listen/silent` → yes · `rat/car` → no

<details><summary>Hint</summary>

Use `int freq[26]`, where the index of letter `c` is `c - 'a'`.
</details>
<details><summary>Approach</summary>

Add +1 for each character of the first string and −1 for each character of the second. They are anagrams exactly when all 26 counters end at 0. O(n). This *frequency array* trick is used constantly in hashing problems.
</details>

📄 Solution: `solutions/p20_anagram.c`

---

### P21 🟡 Your own strstr
`int find_sub(const char *text, const char *pat)` returns the first index of `pat` in `text`, or −1.

**Examples:** `("hello world","wor")` → 6 · `("aaaab","aab")` → 2

<details><summary>Hint</summary>

Try every start `i` from 0 to `n - m`, and compare `pat` character by character.
</details>
<details><summary>Approach</summary>

This is naive pattern matching, O(n·m) in the worst case. Phase 3 teaches KMP, which does it in O(n+m). An empty pattern matches at index 0.
</details>

📄 Solution: `solutions/p21_my_strstr.c`

---

### P22 🔴 atoi and itoa
(a) `my_atoi`: skip leading spaces, read an optional sign, then read digits until the first non-digit. `"   -42abc"` → −42.
(b) `my_itoa(int, char *buf)`: `-450` → `"-450"`. It must also work for `0` and `INT_MIN`.

<details><summary>Hint</summary>

atoi: `result = result * 10 + (c - '0')`. itoa: take `v % 10` repeatedly; the digits come out reversed.
</details>
<details><summary>Approach</summary>

For itoa, copy the value into a `long long` first. `-INT_MIN` doesn't fit in an `int`, but it fits in a `long long`. Write the digits from last to first, add `'-'` if the number was negative, then reverse the buffer.
</details>

📄 Solution: `solutions/p22_atoi_itoa.c`

---

## D. Double pointers & 2D arrays

### P23 🟡 Allocate through an output pointer
`int make_range(int n, int **out)` allocates `n` ints filled with 1..n and hands them to the caller. On failure (or `n <= 0`) set `*out = NULL` and return 0.

<details><summary>Hint</summary>

To change the caller's `int *`, the function needs an `int **`. The key line is `*out = arr;`.
</details>

📄 Solution: `solutions/p23_alloc_out_param.c`

---

### P24 🟡 Matrix transpose (dynamic)
Given a `rows × cols` matrix stored as row pointers, return a **new** `cols × rows` matrix where `T[j][i] = M[i][j]`. Free everything.

<details><summary>Hint</summary>

Write `alloc2d(r, c)` and `free2d(m, r)` helpers first. If allocation fails partway, free the rows already allocated.
</details>

📄 Solution: `solutions/p24_transpose.c`

---

### P25 🟡 Matrix multiplication (flat arrays)
`A` is `n×m` and `B` is `m×p`. Return `C = A·B` as a flat `n×p` array.

**Example:** `[1 2 3; 4 5 6] · [7 8; 9 10; 11 12]` = `[58 64; 139 154]`

<details><summary>Hint</summary>

Element (i, j) of a flat matrix with `cols` columns is at index `i*cols + j`. Use `calloc` so the sums start at 0.
</details>
<details><summary>Approach</summary>

Use three nested loops: `C[i][j] += A[i][k] * B[k][j]`. That is O(n·m·p). Phase 11 mentions Strassen's faster algorithm.
</details>

📄 Solution: `solutions/p25_matrix_multiply.c`

---

### P26 🔴 Sort an array of strings with qsort
Sort `const char *names[]` (a) alphabetically, and (b) by length, with alphabetical order for ties.

<details><summary>Hint</summary>

qsort gives the comparator **pointers to the elements**. Each element is a `const char *`, so the comparator receives `const char **`.
</details>
<details><summary>Approach</summary>

`const char *s1 = *(const char *const *)a;` then `return strcmp(s1, s2);`. A very common bug is passing `a` straight to `strcmp`. That compares the bytes of the pointers, not the strings.
</details>

📄 Solution: `solutions/p26_sort_strings.c`

---

## E. Structures & linked nodes

### P27 🟢 Student records
Using `Student {roll, name, cgpa}`, write `topper()` (returns a pointer to the struct), `average()` and `count_above(limit)`.

<details><summary>Hint</summary>

Keep `const Student *best` and update it when you see a higher CGPA. Use `->` with struct pointers.
</details>

📄 Solution: `solutions/p27_student_records.c`

---

### P28 🟢 Complex numbers
`Complex {re, im}` with `add`, `sub`, `mul` and `abs`. Return structs by value.

**Example:** `(3+2i)(1−4i) = 11−10i`

<details><summary>Hint</summary>

`(a+bi)(c+di) = (ac−bd) + (ad+bc)i`. Compound literal: `return (Complex){x, y};`. Link with `-lm` for `sqrt`.
</details>

📄 Solution: `solutions/p28_complex.c`

---

### P29 🟡 Multi-key struct sorting
Sort `Player {name, score}` by score **descending**, and for equal scores by name **ascending**.

<details><summary>Hint</summary>

Compare the first key. Only if the first keys are equal, compare the second key.
</details>

📄 Solution: `solutions/p29_sort_structs.c`

---

### P30 🟡 Linked list from an array
Build a singly linked list in the **same order** as the array, then print it, compute its length and sum, and free it with `free_list(Node **head)`, which also sets head to NULL.

**Example:** `{3,1,4,1,5}` → `3 -> 1 -> 4 -> 1 -> 5 -> NULL`, sum 14

<details><summary>Hint</summary>

Keep a `tail` pointer so each append takes O(1) time instead of walking the whole list.
</details>
<details><summary>Approach</summary>

For the first node, set `head = tail = node`. For every later node, do `tail->next = node; tail = node;`. When freeing, save `next` before calling `free(cur)`. This problem previews Phase 6.
</details>

📄 Solution: `solutions/p30_list_from_array.c`

---

## F. Dynamic memory

### P31 🟡 StringBuilder
Build a growable string with `sb_init`, `sb_append_char`, `sb_append_str` and `sb_free`. Double the capacity when it is full, and always keep the data `'\0'`-terminated.

<details><summary>Hint</summary>

Write one helper, `sb_reserve(sb, extra)`, that guarantees room for `len + extra + 1` bytes. Every append function calls it first.
</details>

📄 Solution: `solutions/p31_string_builder.c`

---

### P32 🟡 Pascal's triangle as a jagged array
Row `i` has `i+1` elements. Build `n` rows, print them centred, then free them.

```
      1
     1 1
    1 2 1
   1 3 3 1
```

<details><summary>Hint</summary>

`t[i] = malloc((i+1) * sizeof(int))`. The edges are 1, and `t[i][j] = t[i-1][j-1] + t[i-1][j]`.
</details>

📄 Solution: `solutions/p32_pascal_jagged.c`

---

### P33 🔴 Write your own realloc
`void *my_realloc(void *ptr, size_t old_size, size_t new_size)` using only `malloc`, `memcpy` and `free`. Copy the real behaviour: a NULL `ptr` acts like malloc, `new_size == 0` frees, copy `min(old, new)` bytes, and on failure return NULL and leave the old block valid.

<details><summary>Hint</summary>

Allocate the new block first. Only after the copy succeeds, free the old one.
</details>

📄 Solution: `solutions/p33_my_realloc.c`

---

## G. Function pointers & `void *`

### P34 🟡 Calculator with a dispatch table
Store `{symbol, function pointer}` pairs in a table for `+ - * / %`. `calculate(a, op, b, &result)` looks up the operator and calls the function. Return an error for an unknown operator or division by zero.

<details><summary>Hint</summary>

`typedef int (*Op)(int, int, int *);` then `TABLE[i].fn(a, b, result)`.
</details>

📄 Solution: `solutions/p34_calculator_dispatch.c`

---

### P35 🟡 Generic for_each
`void for_each(void *base, size_t n, size_t size, void (*fn)(void *))` calls `fn` on every element of an array of any type. Use it to print ints, print doubles, and double ints in place.

<details><summary>Hint</summary>

Cast `base` to `char *`. Element i is at `p + i * size`.
</details>

📄 Solution: `solutions/p35_generic_foreach.c`

---

### P36 🔴 Your own generic sort (same signature as qsort)
`void my_sort(void *base, size_t n, size_t size, int (*cmp)(const void *, const void *))`. Implement it with insertion sort, moving raw bytes with `memcpy`. Test it on ints, doubles, strings and structs.

<details><summary>Hint</summary>

Allocate a temporary buffer of `size` bytes for the *key*. Shift larger elements one slot to the right using `memcpy`.
</details>
<details><summary>Approach</summary>

For i = 1..n−1: copy element i into `key`. Set `j = i`. While `j > 0` and `cmp(elem[j-1], key) > 0`, copy `elem[j-1]` into `elem[j]` and do `j--`. Finally copy `key` into `elem[j]`. This problem combines everything from Phase 0: `void *`, byte arithmetic, `memcpy`, function pointers and dynamic memory.
</details>

📄 Solution: `solutions/p36_generic_sort.c`

---

### ✅ Done?
If you solved 30+ of these on your own with clean valgrind runs, you are ready for **Phase 1 — Complexity Analysis**.
