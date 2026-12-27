# Phase 0 — DSA ke liye C ki neenv
<!-- visual-update-v1 -->

> **Is phase ka goal:** C ki wo skills banana jin par har data structure tika hai:
> memory, pointers, arrays, strings, structs, dynamic memory, function pointers, `void *`,
> multi-file programs, aur debugging tools `gdb` aur `valgrind`.
>
> **Andaazit samay:** 1–2 hafte (roz lagbhag 2 ghante)
>
> **Ye phase kyun zaruri hai:** linked list = structs + pointers + `malloc`. Tree bhi wahi cheez hai
> bas do pointers ke saath. Graph linked lists ka array hai. Hash table pointers ka array hai.
> Agar pointers mein kamzor ho to har aage wala phase mushkil lagega. Agar
> pointers mein mazboot ho, to aage ke phases aasaan lagenge.

---

<a id="how-to-use-this-folder"></a>
## Is folder ko kaise use karein

```
phase-00-c-foundation/
├── README.md          <- aap yahan ho (theory + explanations)
├── examples/          <- 20 chalne wale example programs, inhe is README ke SAATH padho
├── problems/
│   └── PROBLEMS.md    <- hints ke saath 36 practice problems
├── solutions/         <- har problem ka poora commented solution
└── Makefile           <- `make` sab build karta hai, `make test` chalata hai + leaks check karta hai
```

**Har section ke liye padhne ka tareeka:**
1. Section yahan padho.
2. Matching example file kholo. Har comment padho.
3. Compile karke chalao. Kuch badlo aur dobara chalane se *pehle* output predict karo.
4. Matching problems solution dekhe **bina** solve karo. Hint tabhi dekho jab 20+ minute se atke ho.
5. Apna solution diye gaye solution se milao.

---

<a id="table-of-contents"></a>
## Vishay suchi

0. [Setup: compile karna aur chalana](#0-setting-up-compiling-and-running)
1. [Data types aur `sizeof`](#1-data-types-and-sizeof)
2. [Memory kaise organise hoti hai (stack, heap, static)](#2-how-memory-is-organised)
3. [Functions aur pass-by-value](#3-functions-and-pass-by-value)
4. [Pointers: asli idea](#4-pointers-the-core-idea)
5. [Pointer arithmetic](#5-pointer-arithmetic)
6. [Arrays aur pointers](#6-arrays-and-pointers)
7. [Strings](#7-strings)
8. [Pointer to pointer (`**`)](#8-pointer-to-pointer)
9. [2D arrays, teen tareeke](#9-2d-arrays-three-ways)
10. [Structures aur `typedef`](#10-structures-and-typedef)
11. [Self-referential structures](#11-self-referential-structures)
12. [Dynamic memory: `malloc`, `calloc`, `realloc`, `free`](#12-dynamic-memory)
13. [Dynamic array banana](#13-building-a-dynamic-array)
14. [Memory bugs aur unse kaise bachein](#14-memory-bugs)
15. [Pointers ke saath `const`](#15-const-with-pointers)
16. [Function pointers](#16-function-pointers)
17. [`void *` aur generic code](#17-void-pointers-and-generic-code)
18. [Multi-file programs, header files, Makefile](#18-multi-file-programs)
19. [Debugging: `assert`, `gdb`, `valgrind`](#19-debugging-tools)
20. [Phase 0 checklist](#20-phase-0-checklist)

---

<a id="0-setting-up-compiling-and-running"></a>
## 0. Setup: compile karna aur chalana

📄 Udaharan: `examples/01_hello_compile.c`

> 🏠 **Asli zindagi ka udaharan:** ghar ke liye architect ki drawing socho. Mazdoor architect ke sketch se seedha
> ghar nahi bana sakte. Pehle koi unhe check karta hai, construction drawings mein badalta hai, aur
> material mangwata hai. Tabhi ghar banta hai. Aapki `.c` file sketch hai. `gcc` use aisa program banata hai jise
> CPU sach mein chala sakta hai.

```mermaid
flowchart LR
    A["hello.c<br/>(aapka source code)"] --> B["Preprocessor<br/>#include files chipkata hai,<br/>#define badalta hai"]
    B --> C["Compiler<br/>C code se assembly"]
    C --> D["Assembler<br/>assembly se machine code<br/>(hello.o)"]
    D --> E["Linker<br/>aapki .o files ko<br/>libraries (printf) se jodta hai"]
    E --> F["./hello<br/>executable"]
```

Har baar code badalne par **dobara compile** karna padta hai. Executable apne aap update nahi hota.

C ek **compiled** language hai. Aapki `.c` text file chalne se pehle machine-code executable mein
badli jaati hai.

```
 hello.c ──► [preprocessor] ──► [compiler] ──► [assembler] ──► [linker] ──► ./hello
             #include sambhalta     C → assembly    → object file   .o files jodta
             aur #define                         (hello.o)       + libraries
```

**Poore course mein yahi command use karoge:**

```bash
gcc -Wall -Wextra -g file.c -o program
./program
```

| Flag | Matlab |
|------|---------|
| `-Wall -Wextra` | Warnings dikhao. **Har warning ko bug samjho** jab tak use samajh na lo. |
| `-g` | `gdb` aur `valgrind` ke liye debug info (line numbers) jodo. |
| `-o program` | Output file ka naam (default `a.out` hai). |
| `-std=c11` | C11 standard use karo (optional par achha hai). |
| `-O2` | Optimise karo (baad mein, speed naapte waqt use karna). |

<a id="printf-format-specifiers-memorise-these"></a>
### `printf` format specifiers (inhe yaad kar lo)

| Specifier | Type | Example |
|-----------|------|---------|
| `%d` | `int` | `printf("%d", 5)` |
| `%u` | `unsigned int` | |
| `%ld` / `%lld` | `long` / `long long` | |
| `%f` / `%.2f` | `double` (2 decimal) | |
| `%c` | `char` | |
| `%s` | string (`char *`) | |
| `%p` | pointer (`void *` mein cast karke) | `printf("%p", (void*)&x)` |
| `%zu` | `size_t` (`sizeof` ka result) | |
| `%%` | ek seedha `%` | |

<a id="reading-input"></a>
### Input padhna

```c
int n;
scanf("%d", &n);          // & zaruri hai: scanf ko n mein WRITE karna hai (section 3 dekho)

char line[100];
fgets(line, sizeof line, stdin);   // safe: kabhi 100 bytes se zyada nahi likhta
```

> ⚠️ Agar user lamba word type kare to `scanf("%s", buf)` `buf` ke end ke aage likh sakta hai.
> `fgets` use karo, ya width limit karo: `scanf("%99s", buf)`.

---

<a id="1-data-types-and-sizeof"></a>
## 1. Data types aur `sizeof`

📄 Udaharan: `examples/02_types_sizeof.c`

> 🏠 **Asli zindagi ka udaharan:** data types kitchen ke dabbon jaise hain. `char` chhota masale ka dabba hai
> (1 byte), `int` medium jar hai (4 bytes), aur `long long` bada storage drum hai (8 bytes). Agar 1 litre ke jar mein
> 10 litre daaloge to bahar gir jaayega. Yahi **integer overflow** hai, aur bacha hua hissa kisi
> samajhdaar jagah nahi jaata.

Har variable memory mein kuch **bytes** gherta hai. `sizeof` batata hai kitne.

| Type | Aam size (64-bit Linux) | Aam range |
|------|-----------------------------|---------------|
| `char` | 1 | −128 se 127 |
| `short` | 2 | −32,768 se 32,767 |
| `int` | 4 | lagbhag ±2.1 × 10⁹ |
| `long` | 8 | lagbhag ±9.2 × 10¹⁸ |
| `long long` | 8 | lagbhag ±9.2 × 10¹⁸ |
| `float` | 4 | ~7 significant digits |
| `double` | 8 | ~15 significant digits |
| koi bhi pointer | 8 | (ek address) |

<a id="why-this-matters-in-dsa"></a>
### DSA mein ye kyun zaruri hai

1. **Memory ka kharcha.** 1,000,000 `int` ka array = 4 MB. `long long` ka = 8 MB.
2. **Overflow.** `int` zyada se zyada lagbhag 2.1 billion rakh sakta hai. Badi values jodna ya
   100,000 × 100,000 = 10¹⁰ jaise do numbers ka guna `int` ko **overflow** kar deta hai. `long long` use karo:

```c
int a = 100000, b = 100000;
long long wrong = a * b;              // guna int mein hota hai -> PEHLE hi overflow
long long right = (long long)a * b;   // pehle convert karo, phir guna
```

3. **Integer division.** `7 / 2` ka jawab `3` hai, `3.5` nahi. Fraction phenk diya jaata hai.
   `7 % 2` ka jawab `1` hai (remainder). `%` baar baar aayega (hashing, circular queues).

---

<a id="2-how-memory-is-organised"></a>
## 2. Memory kaise organise hoti hai

📄 Udaharan: `examples/03_memory_layout.c`

> 🏠 **Asli zindagi ka udaharan:**
> - **Stack** canteen ki plates ke dher jaisa hai. Jo plate sabse upar sabse baad mein rakhi, wahi sabse pehle
>   uthti hai. Har function call ek "plate" (apna frame) upar rakhta hai, aur function return hote hi wo plate hat jaati hai.
> - **Heap** ek godown jaisa hai jahan aap jagah kiraye par lete ho. Jagah maango (`malloc`) aur wo tab tak
>   aapki rehti hai jab tak **aap** use wapas na karo (`free`). Wapas karna bhool gaye to us jagah ka kiraya bharte rahoge
>   jo ab use hi nahi hoti: yahi **memory leak** hai.
> - **Static/global** memory deewar par lage notice board jaisi hai. Jab tak building
>   (program) hai, tab tak wo bhi hai.

**Kaise tay karein ki variable kahan rahe:**

```mermaid
flowchart TD
    Q1{"Kya data function return<br/>hone ke baad bhi bachna chahiye?"}
    Q1 -- Nahi --> Q2{"Kya size code likhte waqt<br/>pata hai,<br/>aur theek-thaak chhota hai?"}
    Q2 -- Haan --> S["STACK<br/>normal local variable<br/>int arr[100];"]
    Q2 -- Nahi --> H["HEAP<br/>malloc / free"]
    Q1 -- Haan --> Q3{"Poore program mein,<br/>kai functions ko chahiye?"}
    Q3 -- Haan --> G["STATIC / GLOBAL<br/>(kam se kam use karo)"]
    Q3 -- Nahi --> H
```

Jab aapka program chalta hai, operating system use memory deta hai jo hisson (regions) mein bati hoti hai:

```
High address  ┌──────────────────────┐
              │        STACK         │  local variables & function calls
              │          ↓           │  (neeche ki taraf badhta hai, apne aap free hota hai)
              │                      │
              │          ↑           │
              │         HEAP         │  malloc/calloc/realloc se mili memory
              │                      │  (tab tak rehti hai jab tak AAP free na bulao)
              ├──────────────────────┤
              │     DATA / BSS       │  global aur static variables
              ├──────────────────────┤
Low address   │    TEXT / RODATA     │  machine code, string literals (sirf padhne ke liye)
              └──────────────────────┘
```

| Region | Wahan kya rehta hai | Kab tak | Kaun free karta hai |
|--------|------------------|----------|--------------|
| Stack | local variables, function parameters | function return hone tak | apne aap |
| Heap | `malloc` kiye blocks | `free()` tak | **aap** |
| Data/BSS | globals, `static` variables | poora program | apne aap |
| Text/Rodata | code, `"string literals"` | poora program | apne aap, sirf padhne ke liye |

<a id="the-stack-and-function-calls"></a>
### Stack aur function calls

Har function call ko ek **stack frame** milta hai (uske locals ke liye stack memory ka ek block). Jab
function return hota hai, uska frame hata diya jaata hai aur wo locals ab exist nahi karte.

```
main() f() ko bulata hai, f() g() ko bulata hai:

   ┌─────────┐
   │ g frame │ <- top (sabse naya call)
   ├─────────┤
   │ f frame │
   ├─────────┤
   │main frame│
   └─────────┘
```

Ye sach mein ek **stack** data structure hai (last in, first out). Recursion (Phase 4) ise use karta hai,
aur **stack overflow** tab hota hai jab recursion bahut gehra chala jaaye aur stack ki jagah khatam ho jaaye
(Linux par aam taur par 8 MB).

**DSA ke liye khaas nateeja:** linked-list ka node use banane wale function ke return hone ke baad bhi
bachna chahiye, isliye nodes **heap** (`malloc`) par rehne chahiye, stack par kabhi nahi.

---

<a id="3-functions-and-pass-by-value"></a>
## 3. Functions aur pass-by-value

📄 Udaharan: `examples/04_pass_by_value.c`

> 🏠 **Asli zindagi ka udaharan:** function ko `int` dena aisa hai jaise kisi ko apne certificate ki **photocopy** dena.
> Wo photocopy par kuch bhi likh de, aapka original waisa hi rahega. Function ko **pointer** dena
> aisa hai jaise unhe apne **ghar ka pata** dena: wo wahan jaakar andar ki cheezein sach mein badal sakte hain.

```mermaid
sequenceDiagram
    participant M as main (x=10, y=20)
    participant W as swap_wrong(a, b)
    participant R as swap_right(*a, *b)
    M->>W: 10 aur 20 ki copy bhejta hai
    Note over W: apni copies swap karta hai<br/>a=20, b=10
    W-->>M: return, copies khatam
    Note over M: x=10, y=20 (koi badlav nahi)
    M->>R: addresses &x aur &y
    Note over R: addresses ke through likhta hai<br/>*a=20, *b=10
    R-->>M: return
    Note over M: x=20, y=10 (swap ho gaya)
```

C mein **har argument copy** hokar function mein jaata hai. Function apni copy par kaam karta hai.

```c
void swap_wrong(int a, int b) { int t = a; a = b; b = t; }

int x = 10, y = 20;
swap_wrong(x, y);    // x abhi bhi 10 hai, y abhi bhi 20!
```

Memory mein kya hua:

```
main's frame:   x=10   y=20
                  │      │   (values COPY hui)
                  ▼      ▼
swap's frame:   a=10   b=20   ──swap──►  a=20 b=10   (return par frame khatam)
```

**Hal:** *addresses* bhejo, aur function unke through likhe:

```c
void swap_right(int *a, int *b) { int t = *a; *a = *b; *b = t; }
swap_right(&x, &y);  // ab x=20, y=10
```

Pointers ke hone ki #1 wajah yahi hai. Isi liye `scanf("%d", &n)` mein `&` chahiye:
scanf ko aapke variable mein likhna hai, isliye use variable ka address chahiye.

**Output parameters:** function pointers mein likhkar kai values "return" kar sakta hai:

```c
void min_max(const int arr[], int n, int *min_out, int *max_out);
```

---

<a id="4-pointers-the-core-idea"></a>
## 4. Pointers: asli idea

📄 Udaharan: `examples/05_pointer_basics.c`

> 🏠 **Asli zindagi ka udaharan:** bank ke locker room mein har locker ka ek **number** (address) hota hai aur usmein
> kuch **keemti saamaan** (value) hota hai. Pointer ek parchi hai jis par locker number likha hai.
> - `&x` poochhta hai "x ka locker number kya hai?"
> - `*p` kehta hai "parchi p par likhe locker par jao aur use kholo".
> - `NULL` ek khaali parchi hai jo kisi locker ko point nahi karti. Khaali parchi se locker kholne ki koshish = crash.

```mermaid
flowchart LR
    P["p<br/>(parchi)<br/>value: 1000"] -- "point karta hai" --> X["x address 1000 par<br/>value: 42"]
    N["q = NULL<br/>(khaali parchi)"] -.-> Z["kuch nahi<br/>(kabhi dereference mat karo!)"]
```

**Pointer code kaise padhein:**

```mermaid
flowchart TD
    A{"Kya * ek<br/>declaration mein hai?<br/>int *p;"} -- Haan --> B["Matlab:<br/>p ek pointer hai"]
    A -- "Nahi, expression mein" --> C{"Kya ye = ke<br/>left mein hai?"}
    C -- "Haan: *p = 5" --> D["p jis variable ko point karta hai<br/>usmein 5 LIKHO"]
    C -- "Nahi: y = *p" --> E["p jis par point karta hai<br/>wo value PADHO"]
```

> **Pointer ek variable hai jiski value ek memory address hai.**

Memory ke har byte ka ek address (ek number) hota hai. Pointer un numbers mein se ek rakhta hai.

```c
int x = 42;
int *p = &x;
```

```
  address 1000              address 2000
  ┌──────────┐              ┌──────────┐
  │    42    │ ◄─────────── │   1000   │
  └──────────┘              └──────────┘
       x                         p
```

| Expression | Matlab | Yahan value |
|------------|---------|------------|
| `x` | x ki value | 42 |
| `&x` | x ka **address** | 1000 |
| `p` | p ki value (ek address) | 1000 |
| `*p` | address p par **value** (dereference) | 42 |
| `&p` | khud p ka address | 2000 |

<a id="the-two-operators"></a>
### Do operators

- `&` (address-of): "ye variable kahan rehta hai?"
- `*` (dereference): "is address par jao aur wahan ki value use karo."

Dono ulte hain: `*&x` matlab `x`.

> ⚠️ **`*` ke do matlab:**
> **Declaration** mein (`int *p;`), `*` ka matlab "p ek pointer hai".
> **Expression** mein (`*p = 5;`), `*` ka matlab "wo cheez jis par p point karta hai".

<a id="writing-through-a-pointer"></a>
### Pointer ke through likhna

```c
*p = 100;      // address 1000 par jaata hai aur 100 rakhta hai -> x ab 100 hai
```

### Pointer types

`int *`, `double *`, `char *`, `struct node *` ... Type compiler ko batata hai ki dereference karte waqt **kitne
bytes padhne hain** (int ke liye 4, double ke liye 8) aur `p + 1` kitna aage jaata hai.
Ek machine par saare pointers ka size same hota hai (64-bit par 8 bytes).

### `NULL`

`NULL` ka matlab "ye pointer kisi cheez ko point nahi karta". Ye standard "khaali" nishaan hai:
linked list ka end, tree mein missing child, hash table mein khaali slot.

```c
int *q = NULL;
if (q != NULL) { use(*q); }     // dereference se pehle HAMESHA check karo
```

`NULL` ko dereference karne se crash hota hai (**segmentation fault**).

<a id="uninitialised-pointers-are-dangerous"></a>
### Bina initialise kiye pointers khatarnak hain

```c
int *p;      // kachra rakhta hai: kisi random address ko point karta hai
*p = 5;      // random memory mein likhta hai -> crash ya chupchaap gadbad
```

Pointers ko hamesha initialise karo: ya to kisi valid address se ya `NULL` se.

---

## 5. Pointer arithmetic

📄 Udaharan: `examples/06_pointer_arithmetic.c`

> 🏠 **Asli zindagi ka udaharan:** ek gali mein jahan har ghar theek 4 plot chauda hai, "1 ghar aage jao"
> ka matlab 4 plot chalna hai, 1 nahi. `int *` par `p + 1` ek *element* (4 bytes) aage jaata hai, kyunki
> compiler pointer ke type se har ghar ki chaudai jaanta hai.

Pointer mein `1` jodne se wo **agle element** par jaata hai, agle byte par nahi. Wo
`sizeof(*p)` bytes aage badhta hai.

```
int arr[4] = {10, 20, 30, 40};     int *p = arr;

address:   1000    1004    1008    1012
          ┌──────┬──────┬──────┬──────┐
          │  10  │  20  │  30  │  40  │
          └──────┴──────┴──────┴──────┘
            p      p+1    p+2    p+3
```

| Operation | Allowed? | Result |
|-----------|----------|--------|
| `p + n`, `p - n` | ✅ | n elements aage/peeche wala pointer |
| `p++`, `p--` | ✅ | ek element khiskao |
| `p2 - p1` | ✅ (same array) | dono ke beech elements ki ginti (`ptrdiff_t`, `%td` se print) |
| `p1 < p2` | ✅ (same array) | positions compare karo |
| `p1 + p2` | ❌ | bematlab, compile error |

Aap **aakhri element ke ek aage** (`arr + 4`) point kar sakte ho end batane ke liye, par wahan
dereference nahi kar sakte.

### `*p++` vs `(*p)++`

```c
int v[3] = {1, 5, 9};
int *q = v;
int first = *q++;   // *q (1) padho, PHIR q ko v[1] par le jao   (++ q se judta hai)
(*q)++;             // value badhao: v[1] 5 -> 6
```

Niyam: postfix `++` `*` se zyada kas ke judta hai. Shak ho to brackets lagao.

---

<a id="6-arrays-and-pointers"></a>
## 6. Arrays aur pointers

📄 Udaharan: `examples/07_arrays_and_pointers.c`

> 🏠 **Asli zindagi ka udaharan:** array railway coach ki seats ki ek line jaisa hai jinke number 0, 1, 2, … hain.
> Agar pata hai seat 0 kahan hai, to seat 1 se 36 check kiye bina seedha seat 37 par ja sakte ho. Isi liye
> `a[i]` O(1) hai. Array ka naam "seat 0 ki jagah" hai, isliye wo pointer jaisa bartav karta hai.

Array ek hi type ke **contiguous** (agal-bagal) elements ka block hai. Yahi contiguity
`arr[i]` ko **O(1)** operation banati hai: address = start + i × size.

### Array decay

Lagbhag har expression mein array ka naam **apne pehle element ke pointer mein badal jaata
hai (decay)**:

```c
int arr[5];
int *p = arr;        // p = &arr[0]; ke barabar
```

Aur **indexing pointer arithmetic hi hai**:

```
arr[i]   ≡   *(arr + i)
```

<a id="arrays-are-not-pointers-though"></a>
### Phir bhi arrays pointers nahi hain

| | `int arr[5];` | `int *p = arr;` |
|---|---|---|
| `sizeof` | 20 (poora array) | 8 (sirf ek pointer) |
| Dobara assign ho sakta hai? | ❌ `arr = x;` error hai | ✅ |
| Memory ka maalik? | haan, 20 bytes | nahi, sirf memory ki taraf ishara karta hai |

<a id="passing-arrays-to-functions"></a>
### Functions ko arrays bhejna

Poora array by value **nahi** bhej sakte. Function ko sirf ek pointer milta hai:

```c
void print_array(const int arr[], int n);   // iske barabar: const int *arr
```

Isliye:
1. **Function ke andar `sizeof(arr)` 8 hai, array ka size nahi.** Length `n` bhejni padegi. (gcc iski warning bhi deta hai.)
2. Function caller ka array **badal sakta hai** (uske paas address hai).
3. Agar function sirf padhta hai to `const` lagao.

Elements ginne ki trick **sirf wahin kaam karti hai jahan array declare hua hai**:

```c
int n = sizeof(arr) / sizeof(arr[0]);
```

<a id="initialisation-rules"></a>
### Initialisation ke niyam

```c
int a[5] = {1, 2};      // {1, 2, 0, 0, 0}  -> bache elements 0 ho jaate hain
int b[5] = {0};         // sab zero
int c[] = {4, 5, 6};    // size apne aap = 3
int d[5];               // local: KACHRA values! global: zeros
```

---

## 7. Strings

📄 Udaharan: `examples/08_strings.c`

> 🏠 **Asli zindagi ka udaharan:** C string ek train jaisi hai jiska aakhri dibba ek khaas **guard van**
> (`'\0'`) hai. Train ko khud apni lambai nahi pata. Dibbe ginne ke liye engine se chalna padta hai
> jab tak guard van na aa jaaye. `strlen` bilkul yahi karta hai, isi liye `strlen` O(n) hai.

```mermaid
flowchart TD
    A["len = 0"] --> B{"s[len] == '\0' ?"}
    B -- Nahi --> C["len++"] --> B
    B -- Haan --> D["return len"]
```

C mein koi string type nahi hai. String ek **`'\0'` par khatam hone wala `char` array** hai (null character,
value 0). Har string function `'\0'` milne tak chalta hai.

```c
char s[] = "CAT";
```

```
┌─────┬─────┬─────┬──────┐
│ 'C' │ 'A' │ 'T' │ '\0' │   sizeof(s) = 4,  strlen(s) = 3
└─────┴─────┴─────┴──────┘
```

> **Golden rule:** length n ki string ko **n + 1** bytes chahiye.

<a id="two-ways-to-create-a-string"></a>
### String banane ke do tareeke

```c
char a[] = "hello";        // array: stack par badli ja sakne wali COPY
const char *b = "hello";   // sirf-padhne-wale literal ka pointer
a[0] = 'H';                // OK
b[0] = 'H';                // UNDEFINED BEHAVIOUR (aam taur par crash)
```

<a id="characters-are-numbers-ascii"></a>
### Characters numbers hain (ASCII)

| Char | Code | Kaam ki trick |
|------|------|--------------|
| `'0'`–`'9'` | 48–57 | digit ki value = `c - '0'` |
| `'A'`–`'Z'` | 65–90 | lowercase = `c + 32` ya `c - 'A' + 'a'` |
| `'a'`–`'z'` | 97–122 | alphabet mein index = `c - 'a'` (0..25) |

`c - 'a'` trick frequency arrays (anagrams, tries) mein bahut use hogi.

<a id="writing-string-functions-yourself"></a>
### String functions khud likhna

Example mein `my_strlen`, `my_strcpy`, `my_strcmp`, `my_strcat` aur `my_reverse` banaye gaye hain.
Mool pattern ye hai: **`'\0'` tak loop karo**.

```c
size_t my_strlen(const char *s) {
    size_t len = 0;
    while (s[len] != '\0')
        len++;
    return len;
}
```

`"CAT"` ka dry run: len=0 'C' → 1 'A' → 2 'T' → 3 '\0' ruko → 3 return.

<a id="stringh-functions-once-you-know-how-they-work"></a>
### `string.h` functions (jab samajh aa jaaye ki kaise kaam karte hain)

| Function | Kya karta hai |
|----------|------|
| `strlen(s)` | length (O(n) — ye string par chalta hai!) |
| `strcpy(d, s)` / `strncpy` | copy |
| `strcat(d, s)` | peeche jodna |
| `strcmp(a, b)` | compare: <0, 0, >0 |
| `strchr(s, c)` | ek char dhundho |
| `strstr(s, sub)` | substring dhundho |
| `memcpy`, `memset`, `memcmp` | raw byte operations |

> ⚠️ Performance ka jaal: `for (i = 0; i < strlen(s); i++)` har iteration mein strlen bulata hai →
> O(n²). Length ek baar store karo: `size_t n = strlen(s);`.

---

## 8. Pointer to pointer

📄 Udaharan: `examples/09_double_pointers.c`

> 🏠 **Asli zindagi ka udaharan:** aapka dost aapka locker number ek parchi par rakhta hai, aur parchi *uski*
> daraaz mein hai. Agar aap chahte ho ki wo **doosra locker** use kare, to aapko parchi tak pahunch kar
> use dobara likhna hoga. Purane locker ka saamaan badalna kaafi nahi. Jo function caller ke pointer ko
> *kaunsi* memory ki taraf point karwana hai ye badalna chahe, use us pointer ka address chahiye: `int **`.

```mermaid
flowchart TD
    Q{"Function ko caller ke liye<br/>kya badalna hai?"}
    Q -- "ek value, jaise int" --> A["int * bhejo<br/>f(&x)"]
    Q -- "pointer kahan point kare<br/>(list ka head,<br/>malloc ka result)" --> B["int ** bhejo<br/>f(&p)"]
    Q -- "kuch nahi, sirf padhta hai" --> C["value bhejo,<br/>ya const pointer"]
```

Pointer bhi ek variable hai, isliye uska bhi address hota hai. Pointer to pointer wahi address rakhta hai.

```c
int x = 5;
int *p = &x;
int **pp = &p;
```

```
   x            p             pp
┌─────┐     ┌───────┐     ┌───────┐
│  5  │ ◄── │  &x   │ ◄── │  &p   │
└─────┘     └───────┘     └───────┘
**pp == *p == x == 5
```

<a id="when-do-you-need-"></a>
### `**` kab chahiye?

**Jab function ko caller ka pointer hi badalna ho.** Ye wahi pass-by-value
niyam hai jo section 3 mein tha, bas ek level upar:

| Aap chahte ho function badle... | Bhejo... |
|---|---|
| ek `int` | `int *` |
| ek `int *` (wo kahan point karta hai) | `int **` |

```c
void allocate_right(int **ptr) {
    *ptr = malloc(sizeof(int));   // caller ka pointer badalta hai
}
int *a = NULL;
allocate_right(&a);               // a ab heap memory ko point karta hai
```

**Linked list mein head par insertion bilkul aise hi kaam karta hai** (Phase 6):

```c
void push_front(Node **head, int value);   // head kahan point kare ye badalna hai
```

Aur upyog: strings ke arrays (`char **argv`), aur row pointers se bane 2D arrays (agla section).

---

<a id="9-2d-arrays-three-ways"></a>
## 9. 2D arrays, teen tareeke

📄 Udaharan: `examples/10_2d_arrays.c`

> 🏠 **Asli zindagi ka udaharan:** cinema hall mein rows aur seats hoti hain. (A) aisa hall hai jiska layout banate waqt
> hi tay ho gaya. (B) aisa hall hai jismein har row alag se bani, shayad alag lambai ki (balcony ki rows
> chhoti hain). (C) ek lambi bench hai jahan "row i, seat j" ko `i * seats_per_row + j` se nikaalte ho.

```mermaid
flowchart TD
    Q1{"Size code likhte waqt<br/>pata hai?"} -- Haan --> A["(A) int m[R][C]"]
    Q1 -- Nahi --> Q2{"Alag lambai ki<br/>rows chahiye?"}
    Q2 -- Haan --> B["(B) int **m<br/>row pointers ka array"]
    Q2 -- Nahi --> C["(C) int *m<br/>ek flat block, m[i*C+j]<br/>(sabse tez)"]
```

Grids aur matrices DP tables (Phase 12) aur adjacency matrices (Phase 10) mein aate hain.

<a id="a-static-2d-array--size-known-at-compile-time"></a>
### (A) Static 2D array — size compile time par pata

```c
int m[3][4];
```

**Row-major** mein store hota hai: pehle poori row 0, phir row 1, aur aage. `m[i][j]` ka address =
start + (i × 4 + j) × sizeof(int). Function mein bhejte waqt column count zaruri hai:
`void f(int m[][4], int rows)`.

<a id="b-array-of-row-pointers--size-decided-at-run-time"></a>
### (B) Row pointers ka array — size run time par tay

```
  m ──► ┌────┐     ┌────┬────┬────┐
        │ ●──┼───► │    │    │    │  row 0 (alag malloc)
        ├────┤     └────┴────┴────┘
        │ ●──┼───► ┌────┬────┬────┐
        └────┘     │    │    │    │  row 1
                   └────┴────┴────┘
```

```c
int **m = malloc(rows * sizeof(int *));
for (i = 0; i < rows; i++) m[i] = calloc(cols, sizeof(int));
// use: m[i][j]
// free: pehle har row, phir m
```

Rows alag lambai ki ho sakti hain ("jagged arrays"). Adjacency lists aise hi bante hain.

<a id="c-one-flat-block--fastest"></a>
### (C) Ek flat block — sabse tez

```c
int *m = malloc(rows * cols * sizeof(int));
m[i * cols + j] = value;
free(m);                       // ek free
```

Ek allocation, contiguous, cache-friendly. Index ka hisaab khud lagana padta hai.

| | Static | Row pointers | Flat |
|---|---|---|---|
| Run time par size | ❌ | ✅ | ✅ |
| Syntax `m[i][j]` | ✅ | ✅ | ❌ (`m[i*c+j]`) |
| Kitne mallocs | 0 | rows + 1 | 1 |
| Jagged rows | ❌ | ✅ | ❌ |

---

<a id="10-structures-and-typedef"></a>
## 10. Structures aur `typedef`

📄 Udaharan: `examples/11_structs.c`

> 🏠 **Asli zindagi ka udaharan:** `struct` ek admission form jaisa hai jismein tay fields hain: roll number, naam,
> CGPA. Form ka design `struct` type hai. Har bhara hua form ek struct variable hai. `s.name` haath mein pakde
> form se field padhta hai, aur `ps->name` diye gaye address wale form se field padhta hai.

`struct` jude hue values ko ek naye type mein jodta hai. Is course ke har data structure ka
har node ek struct hai.

```c
struct student {
    int    roll;
    char   name[20];
    double cgpa;
};
struct student s1;
s1.roll = 1;                 // . member access karta hai
```

<a id="typedef--shorter-names"></a>
### `typedef` — chhote naam

```c
typedef struct point { int x, y; } Point;
Point p = {3, 4};            // iski jagah: struct point p
```

### `.` vs `->`

| Aapke paas hai | Member aise access karo |
|----------|--------------------|
| ek struct variable `s` | `s.member` |
| struct ka pointer `ps` | `ps->member` (`(*ps).member` ke barabar) |

Aap `->` hazaaron baar type karoge: `node->next`, `root->left`, `graph->adj[i]`.

<a id="passing-structs"></a>
### Structs bhejna

- **By value** (`void f(Point p)`): poora struct copy hota hai. Function original nahi badal sakta.
- **By pointer** (`void f(Point *p)`): koi copy nahi, aur function original badal sakta hai. **Data structures ke liye yahi aam choice hai** (`void push(Stack *s, int x)`).

### Initialisation

```c
struct student s2 = { .roll = 2, .name = "Diya", .cgpa = 9.1 };  // designated (saaf)
Point pts[3] = { {0,0}, {3,4}, {-1,2} };                            // structs ka array
```

Ek struct ko doosre mein assign karna (`copy = s1;`) **saare** members copy karta hai, andar ke arrays bhi.
Structs ko `==` se compare **nahi** kar sakte. Member-by-member compare karo.

### Padding

Compiler kuch bekaar bytes daal sakta hai taaki har member aise address par baithe jo
uske size ka multiple ho (alignment). Isliye `sizeof(struct)` members ke jod se **bada** ho sakta hai:

```
struct { char c; int i; char d; }      →  c _ _ _ i i i i d _ _ _   = 12 bytes
struct { int i; char c; char d; }      →  i i i i c d _ _           =  8 bytes
```

Members ko bade se chhote kram mein rakhne se aam taur par memory bachti hai.

---

## 11. Self-referential structures

📄 Udaharan: `examples/12_self_referential.c`

> 🏠 **Asli zindagi ka udaharan:** ek **khazane ki khoj** (treasure hunt). Har clue (node) mein ek inaam (data) hai aur wo batata hai
> agla clue kahan chhupa hai (next pointer). Aakhri clue kehta hai "khoj yahin khatam" (NULL). Clue 5 tak pahunchne ke liye
> clue 1 se 4 tak follow karne padenge. Koi chhalaang nahi, isi liye linked-list access O(n) hai.

```mermaid
flowchart LR
    H(["head"]) --> A["10 | next"]
    A --> B["20 | next"]
    B --> C["30 | next"]
    C --> N(["NULL"])
```

**List ko safely free karna:**

```mermaid
flowchart TD
    S["cur = head"] --> Q{"cur != NULL ?"}
    Q -- Haan --> A["next = cur->next<br/>(PEHLE save karo)"]
    A --> B["free(cur)"]
    B --> C["cur = next"]
    C --> Q
    Q -- Nahi --> E["head = NULL<br/>ho gaya"]
```

Struct khud ko andar nahi rakh sakta (wo anant bada ho jaayega), par wo **apne hi type ka
pointer rakh sakta hai**. Phase 6–10 ke liye ye sabse zaruri idea hai.

```c
typedef struct node {
    int data;
    struct node *next;    // 'struct node', kyunki typedef wala naam abhi define nahi hua
} Node;
```

```
 head
  │
  ▼
┌────┬───┐    ┌────┬───┐    ┌────┬──────┐
│ 10 │ ●─┼──► │ 20 │ ●─┼──► │ 30 │ NULL │
└────┴───┘    └────┴───┘    └────┴──────┘
```

**Traversal pattern** (yaad kar lo):

```c
for (Node *cur = head; cur != NULL; cur = cur->next)
    printf("%d ", cur->data);
```

**Free karne ka pattern** (free se pehle `next` save karo):

```c
while (cur != NULL) {
    Node *next = cur->next;   // agar pehle free kiya to cur->next chala gaya
    free(cur);
    cur = next;
}
```

| Structure | Self-pointers |
|-----------|---------------|
| Singly linked list | `next` |
| Doubly linked list | `prev`, `next` |
| Binary tree | `left`, `right` |
| Trie | `children[26]` |

---

## 12. Dynamic memory

📄 Udaharan: `examples/13_dynamic_memory.c`

> 🏠 **Asli zindagi ka udaharan:** `malloc` hotel room mein check-in karne jaisa hai. Aapko room number (pointer) milta hai,
> aur room checkout (`free`) tak aapka hai. `calloc` aisa room hai jo aane se pehle saaf kiya gaya (zero).
> `realloc` bada room maangna hai: hotel aapko naye room number par shift kar sakta hai, aapka saamaan
> (aapka data) saath le jaakar. Checkout ke baad purani chaabi (pointer) use nahi karni. Use `NULL` karke phenk do.

```mermaid
flowchart TD
    A["p = malloc(n * sizeof *p)"] --> B{"p == NULL ?"}
    B -- Haan --> E["error batao,<br/>saaf karo, return"]
    B -- Nahi --> C["p[0] .. p[n-1] use karo"]
    C --> D["free(p)"]
    D --> F["p = NULL"]
```

**realloc se block ko safely badhana:**

```mermaid
flowchart TD
    A["tmp = realloc(p, new_size)"] --> B{"tmp == NULL ?"}
    B -- Haan --> C["p ABHI BHI valid hai<br/>error sambhalo<br/>(p mat khona!)"]
    B -- Nahi --> D["p = tmp<br/>(purana address ja chuka ho sakta hai)"]
```

Stack memory seemit hai aur function return hote hi gayab ho jaati hai. Jab aisi memory chahiye
jiska **size sirf run time par pata ho**, ya jo **function ke baad bhi bachi rahe**, to aap
heap se maangte ho. `<stdlib.h>` include karo.

| Function | Kya karta hai | Memory mein kya hai |
|----------|--------------|-----------------|
| `malloc(bytes)` | ek block allocate | **kachra** |
| `calloc(count, size)` | count × size allocate | **sab zero** |
| `realloc(ptr, new_bytes)` | block ka size badlo (khisak sakta hai) | purana content rehta hai |
| `free(ptr)` | block wapas do | — |

Teeno allocators fail hone par `NULL` return karte hain.

<a id="the-correct-pattern"></a>
### Sahi pattern

```c
int *a = malloc(n * sizeof *a);   // sizeof *a = ek element ka size; type badle to bhi sahi rehta hai
if (a == NULL) {                  // 1. check karo
    perror("malloc");
    return 1;
}
/* 2. a[0] .. a[n-1] use karo */
free(a);                          // 3. theek ek baar free karo
a = NULL;                         // 4. galti se dobara use hone se roko
```

### `realloc` safely

`realloc` aapka data naye address par le ja sakta hai aur wo naya address return karta hai. Fail hone par
ye `NULL` return karta hai aur **purana block abhi bhi valid hai**. Isliye kabhi `a = realloc(a, ...)` mat likho:
fail hone par purane block ka ikloota pointer kho doge (leak).

```c
int *tmp = realloc(a, new_n * sizeof *a);
if (tmp == NULL) { /* a abhi bhi valid hai; error sambhalo */ }
else a = tmp;
```

<a id="rules-of-ownership"></a>
### Ownership ke niyam

1. Har `malloc`/`calloc`/`realloc` ko **theek ek** `free` chahiye.
2. Tay karo code ka kaunsa hissa har block ka **maalik** hai (kaun use free karega). Ise likh do.
3. `free(NULL)` safe hai aur kuch nahi karta.
4. Jo memory aapne allocate nahi ki (jaise stack variable) use free karna undefined behaviour hai.

---

<a id="13-building-a-dynamic-array"></a>
## 13. Dynamic array banana

📄 Udaharan: `examples/14_dynamic_array.c`

> 🏠 **Asli zindagi ka udaharan:** kiraye ke flat mein badhta parivaar. Flat bhar jaane par wo har bachche ke
> janm par sirf ek extra kamre wale flat mein nahi jaate (shift karna mehnga hai!). Wo
> **do guna bade** flat mein jaate hain. Shift kam hote hain, isliye har naye sadasya ka ausat kharcha kam rehta hai.
> Bilkul isi wajah se capacity **double** hoti hai.

```mermaid
flowchart TD
    A["push(value)"] --> B{"size == capacity ?"}
    B -- Nahi --> D["data[size] = value<br/>size++"]
    B -- Haan --> C["new_cap = capacity * 2<br/>tmp = realloc(...)"]
    C --> C2{"tmp == NULL ?"}
    C2 -- Haan --> F["failure return karo<br/>(purana data abhi bhi safe)"]
    C2 -- Nahi --> C3["data = tmp<br/>capacity = new_cap"]
    C3 --> D
```

Ye hamara pehla asli data structure hai: ek **badhne wala array** (C++ `vector` ya Python `list` jaisa).

```c
typedef struct {
    int    *data;      // heap block
    size_t  size;      // use mein elements
    size_t  capacity;  // kitne elements aa sakte hain
} IntVector;
```

```
size = 3, capacity = 4
┌────┬────┬────┬────┐
│ 10 │ 20 │ 30 │ ?? │
└────┴────┴────┴────┘
```

**Push algorithm:**
1. Agar `size == capacity`, to `realloc` se capacity **double** karo.
2. `data[size] = value; size++;`

<a id="why-double"></a>
### Double hi kyun?

Agar har baar 1 se badhate, to har push saare elements copy karta: 1 + 2 + 3 + … + n = kul O(n²).
Double karne se copies kabhi-kabhi hi hoti hain (size 4, 8, 16, 32 … par). Kul copy ka kaam
2n se kam hai, isliye **har push ausatan O(1) hai**. Ise *amortised O(1)* kehte hain, Phase 1 ise samjhata hai.

Example achha API design bhi dikhata hai: functions success/failure ke liye `1`/`0` return karte hain aur
results ke liye output pointers (`int *out`) use karte hain. Aage ke saare data structures isi style ko follow karte hain.

---

## 14. Memory bugs

📄 Udaharan: `examples/15_memory_bugs.c`

**Jab program crash ho ya ajeeb bartav kare to kya karein:**

```mermaid
flowchart TD
    A["Program crash ya kachra print"] --> B["-g ke saath compile<br/>(aur -Wall -Wextra)"]
    B --> C["Chalao: valgrind --leak-check=full ./prog"]
    C --> D{"Ye kya report karta hai?"}
    D -- "Invalid read/write" --> E["bounds ke bahar ya<br/>use-after-free:<br/>us line par indices aur<br/>free ka kram check karo"]
    D -- "uninitialised value" --> F["koi variable ya malloc block<br/>set hone se pehle padha gaya"]
    D -- "definitely lost" --> G["ek free() chhoot gaya:<br/>us block ka maalik kaun?"]
    D -- "Invalid free" --> H["double free ya<br/>non-heap pointer free kiya"]
    D -- "kuch nahi, phir bhi segfault" --> I["gdb ./prog phir run,<br/>phir bt se line dekho"]
```

Ye bugs aksar **turant crash nahi karte**. Ye chupchaap memory kharab karte hain aur baad mein,
kahin aur crash karte hain. `valgrind` (section 19) inhe pakadta hai.

| # | Bug | Example | Bachav |
|---|-----|---------|------------|
| 1 | Local ka address return karna | `int x; return &x;` | heap memory ya value return karo |
| 2 | **Memory leak** | block ka aakhri pointer kho dena | reassign se pehle free; ek maalik |
| 3 | **Use after free** | `free(p); *p = 1;` | free ke baad `p = NULL` |
| 4 | **Double free** | `free(p); free(p);` | free ke baad `p = NULL` |
| 5 | **Buffer overflow** | `char s[5]; strcpy(s, "Hello");` | `len + 1` allocate karo; loops ki seema rakho |
| 6 | Off-by-one | `for (i = 0; i <= n; i++)` | valid indices `0 .. n-1` hain |
| 7 | Uninitialised read | `malloc` phir read | `calloc`, ya initialise karo |
| 8 | NULL dereference | head NULL ho tab `head->next` | pehle `!= NULL` check karo |

**Segmentation fault ("segfault")** = program ne aisi memory chhui jiski use ijazat nahi hai
(aam taur par NULL, free ki hui memory, ya bounds se bahut bahar). `gdb` se debug karo (section 19 dekho).

---

<a id="15-const-with-pointers"></a>
## 15. Pointers ke saath `const`

📄 Udaharan: `examples/18_const_and_pointers.c`

Declarations ko **daayein se baayein** padho:

| Declaration | Aise padho | `*p` badal sakte? | `p` khiska sakte? |
|-------------|---------|--------------|-----------|
| `const int *p` | p ek const int ka pointer hai | ❌ | ✅ |
| `int *const p` | p ek int ka const pointer hai | ✅ | ❌ |
| `const int *const p` | const int ka const pointer | ❌ | ❌ |

Function jo pointer parameter sirf padhta hai, har aise parameter par `const` lagao:
`int sum(const int *arr, int n)`. Ye irada saaf karta hai aur compiler galtiyon ko rokta hai.

`#define MAX 100` seedha text replace hai (koi type nahi). `const int max = 100;` type wala
sirf-padhne-wala variable hai. Constants ke liye dono use hote hain.

---

## 16. Function pointers

📄 Udaharan: `examples/16_function_pointers.c`

> 🏠 **Asli zindagi ka udaharan:** TV remote ke har button se alag kaam hota hai. Function pointer ek
> **programmable button** jaisa hai: aap tay karte ho wo kaunsa kaam chalaye. `qsort` ek sorting machine hai jismein ek
> programmable button hai, "in dono ko compare karo". Aap apna comparison lagao aur baaki sab wo karta hai.

```mermaid
sequenceDiagram
    participant Y as aapka code
    participant Q as qsort
    participant C as aapka cmp function
    Y->>Q: qsort(arr, n, size, cmp)
    loop sort karte waqt kai baar
        Q->>C: cmp(&elem_i, &elem_j)
        C-->>Q: negative / 0 / positive
        Note over Q: jawab ke hisaab se<br/>elements swap ya move karta hai
    end
    Q-->>Y: array sort ho gaya
```

Functions bhi addresses par rehte hain, isliye unhe point kar sakte ho, store kar sakte ho aur idhar-udhar bhej sakte ho.

```c
int add(int a, int b) { return a + b; }

int (*op)(int, int) = add;   // *op ke aas-paas brackets ZARURI hain
int r = op(2, 3);            // add ko bulata hai -> 5
```

Brackets ke bina `int *op(int, int)` ek *int\* return karne wala function* declare karega.

<a id="make-it-readable-with-typedef"></a>
### `typedef` se padhne layak banao

```c
typedef int (*BinaryOp)(int, int);
BinaryOp table[] = { add, sub, mul };   // dispatch table
```

### Callbacks

Jo function doosra function leta hai, wo caller ko behaviour ka ek hissa tay karne deta hai:

```c
void map_array(int *arr, int n, int (*transform)(int));
map_array(arr, n, square);
```

<a id="qsort--the-most-important-use-in-dsa"></a>
### `qsort` — DSA mein sabse zaruri upyog

```c
void qsort(void *base, size_t n, size_t size,
           int (*cmp)(const void *, const void *));
```

Comparator ko **do elements ke pointers** milte hain aur wo negative / zero / positive return karta hai:

```c
int cmp_ascending(const void *a, const void *b) {
    int x = *(const int *)a;
    int y = *(const int *)b;
    return (x > y) - (x < y);   // -1, 0 ya 1 return karta hai
}
qsort(arr, n, sizeof arr[0], cmp_ascending);
```

> ⚠️ Mashhoor `return x - y;` badi values par overflow kar sakta hai (jaise `INT_MAX - (-1)`).
> `(x > y) - (x < y)` hamesha safe hai.

---

<a id="17-void-pointers-and-generic-code"></a>
## 17. Void pointers aur generic code

📄 Udaharan: `examples/17_void_pointers_generic.c`

> 🏠 **Asli zindagi ka udaharan:** courier company band dabbe bina jaane le jaati hai ki andar kya hai. Use sirf
> dabbe ka **size** (`size_t size`) aur address chahiye. `void *` wahi band dabba hai. Sirf bhejne wala aur
> lene wala (aapke callback functions) use kholte hain aur jaante hain ki usmein `int`, `double` ya struct hai.

`void *` ek "anjaan type ka pointer" hai. Koi bhi object pointer apne aap `void *` mein aur wapas
badal jaata hai. C aise hi **generic** code likhta hai (saare types ke liye ek function), jaise
`qsort`, `memcpy` aur khud `malloc` (wo `void *` return karta hai).

**Niyam:**
1. `void *` ko dereference nahi kar sakte (size pata nahi). Pehle cast karo: `*(int *)vp`.
2. Standard C mein `void *` par arithmetic nahi kar sakte. `char *`/`unsigned char *` mein cast karo
   (har kadam 1 byte): `(char *)base + i * size` = element i ka address.
3. **Element ka size** bhejo taaki function ko pata ho kitne bytes sambhalne hain.
4. Type-specific operations (compare, print, free) ke liye **function pointer** bhejo.

```c
void generic_swap(void *a, void *b, size_t size) {
    unsigned char tmp[64];
    memcpy(tmp, a, size);
    memcpy(a, b, size);
    memcpy(b, tmp, size);
}
```

Aage ke phases is idea se aise data structures banate hain jo koi bhi type rakh sakein. Seekhne ke liye
phases zyadatar `int` use karte hain taaki dhyaan algorithm par rahe.

---

## 18. Multi-file programs

📄 Udaharan: `examples/19_multi_file/` (stack.h, stack.c, main.c, Makefile)

> 🏠 **Asli zindagi ka udaharan:** restaurant ka **menu** (`stack.h`) customers ko batata hai kaun se dishes hain aur kya
> milega. **Kitchen** (`stack.c`) mein hai ki har dish asal mein kaise banti hai. Customers (`main.c`) sirf
> menu padhte hain. Kitchen menu dobara chhape bina recipe badal sakti hai, jab tak dishes wahi rahein.

```mermaid
flowchart LR
    H["stack.h<br/>(declarations)"] -. "#include" .-> M["main.c"]
    H -. "#include" .-> S["stack.c"]
    M -- "gcc -c" --> MO["main.o"]
    S -- "gcc -c" --> SO["stack.o"]
    MO --> L["linker"]
    SO --> L
    L --> E["stack_demo"]
```

`make` is graph ko dekhta hai. Agar sirf `stack.c` badla, to wo `stack.o` dobara banata hai aur relink karta hai, `main.o` chhod deta hai.

Asli projects code ko modules mein baant-te hain. Is course ka har data structure
**apna module** banne ke liye hai, taaki aakhir tak aapki apni DSA library ho.

| File | Kya hai |
|------|----------|
| `stack.h` (header) | **interface**: type definitions aur function prototypes |
| `stack.c` | **implementation**: function bodies |
| `main.c` | module ko **use** karne wala code, `#include "stack.h"` ke through |

### Header guards

```c
#ifndef STACK_H
#define STACK_H
/* declarations */
#endif
```

Agar header do baar include hua, to doosri baar `STACK_H` pehle se defined hota hai, isliye
content chhoot jaata hai. Isse "redefinition" errors nahi aate.

- `#include <stdio.h>` — angle brackets: system headers.
- `#include "stack.h"` — quotes: aapke apne headers (pehle current folder mein dhoondhe jaate hain).

### `static` functions

`static` function sirf apni `.c` file ke andar dikhta hai, ek private helper ki tarah
(`stack.c` mein `is_full`).

<a id="compiling-multiple-files"></a>
### Kai files compile karna

```bash
gcc -Wall -Wextra -g main.c stack.c -o stack_demo
```

### Makefile

`make` build ko automate karta hai aur sirf badli hui files dobara compile karta hai.

```make
stack_demo: main.o stack.o
	gcc main.o stack.o -o stack_demo     # ye line TAB se hi shuru honi CHAHIYE

main.o: main.c stack.h
	gcc -c main.c                       # -c = sirf compile, main.o banao
```

Build ke liye `make` aur build files mitane ke liye `make clean` chalao.

---

## 19. Debugging tools

📄 Udaharan: `examples/20_assert_debug.c`

**Har baar follow karne ke liye ek simple debugging routine:**

```mermaid
flowchart TD
    A["Code ka ek chhota hissa likho"] --> B["Compile: gcc -Wall -Wextra -g"]
    B --> C{"Koi warning?"}
    C -- Haan --> D["Pehle unhe theek karo"] --> B
    C -- Nahi --> E["Asserts / test cases ke saath chalao"]
    E --> F{"Output sahi?"}
    F -- Nahi --> G["gdb: break, next, print<br/>logic ko kadam-kadam dekho"] --> A
    F -- Haan --> H["valgrind --leak-check=full"]
    H --> I{"0 errors, koi leak nahi?"}
    I -- Nahi --> J["batayi gayi line theek karo"] --> B
    I -- Haan --> K["Ho gaya: aage badho"]
```

### `assert`

```c
#include <assert.h>
assert(i >= 0 && i < n);
```

Agar condition false hai, to program ruk jaata hai aur file aur line print karta hai. Ye
maanyataon ko check karne aur **self-tests** likhne ke liye badhiya hai (is course ka har solution ise use karta hai).
`-DNDEBUG` ke saath compile karne se saare asserts hat jaate hain.

<a id="gdb--step-through-your-program"></a>
### `gdb` — program ko kadam-kadam chalao

```bash
gcc -g prog.c -o prog
gdb ./prog
```

| Command | Matlab |
|---------|---------|
| `break main` / `b 25` | function `main` / line 25 par ruko |
| `run` (`r`) | program shuru karo |
| `next` (`n`) | agli line chalao (functions mein mat ghuso) |
| `step` (`s`) | agli line chalao, functions mein ghuskar |
| `print x` (`p x`) | variable dikhao: `p *node`, `p arr[3]`, `p *arr@5` (5 elements) |
| `backtrace` (`bt`) | call stack dikhao: **segfault ke turant baad ise use karo** |
| `continue` (`c`) | agle breakpoint tak chalao |
| `watch x` | jab bhi x badle, ruko |
| `quit` (`q`) | bahar niklo |

**10 second mein segfault dhoondhna:** `gdb ./prog` → `run` → crash hota hai → `bt` → ye
theek line dikhata hai → us line ke pointers ko `p` karo, unmein se ek NULL ya kachra hoga.

<a id="valgrind--find-memory-bugs"></a>
### `valgrind` — memory bugs dhoondho

```bash
valgrind --leak-check=full ./prog
```

Output mein kya dekhna hai:

| Message | Matlab |
|---------|---------|
| `Invalid read/write of size 4` | bounds ke bahar ya use-after-free (ye line dikhata hai!) |
| `Conditional jump depends on uninitialised value` | kachra memory padhna |
| `Invalid free()` | double free ya non-heap pointer free karna |
| `definitely lost: 40 bytes in 1 blocks` | memory leak |
| `All heap blocks were freed -- no leaks are possible` | 🎉 perfect |

**Poore course ki aadat:** jo bhi data structure likho use valgrind ke under tab tak chalao jab tak wo
*"ERROR SUMMARY: 0 errors"* ke saath *"All heap blocks were freed"* na kahe.

---

## 20. Phase 0 checklist

Phase 1 par tabhi jao jab ye sab **kuch bhi dekhe bina** kar sako:

- [ ] `-Wall -Wextra -g` ke saath compile karo aur har warning theek karo
- [ ] Stack vs heap samjhao, aur linked-list nodes heap par kyun jaate hain
- [ ] Samjhao `swap(int a, int b)` kyun fail hota hai aur pointer version likho
- [ ] `int x; int *p = &x; int **pp = &p;` ke memory diagrams banao
- [ ] `arr[i] == *(arr + i)` samjhao aur function ke andar `sizeof` kyun alag hai
- [ ] `strlen`, `strcpy`, `strcmp`, `strcat` aur reverse shuru se likho
- [ ] Pata ho `**` kab chahiye (function jo caller ka pointer badle)
- [ ] Run time par 2D array allocate aur free karo
- [ ] `typedef` se struct define karo, `.` aur `->` use karo, padding samjhao
- [ ] Haath se 3-node linked list banao, print karo aur free karo
- [ ] NULL checks aur safe realloc ke saath `malloc`/`calloc`/`realloc`/`free` use karo
- [ ] Badhne wala dynamic array banao aur samjhao capacity double kyun hoti hai
- [ ] 8 memory bugs ke naam aur har ek se kaise bachein
- [ ] `qsort` comparator likho, ascending aur descending
- [ ] `void *` + size + function pointer se ek generic function likho
- [ ] Module ko header guards ke saath `.h` + `.c` mein baanto aur Makefile se build karo
- [ ] `gdb` → `bt` se segfault aur `valgrind` se leak dhoondho
- [ ] `problems/PROBLEMS.md` ke 36 mein se kam se kam 30 problems solve karo

**Agla:** Phase 1 — Complexity Analysis (Big-O, recurrences, Master Theorem).
