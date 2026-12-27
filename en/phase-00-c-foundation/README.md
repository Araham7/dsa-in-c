# Phase 0 — C Foundation for DSA
<!-- visual-update-v1 -->

> **Goal of this phase:** build the C skills that every data structure depends on:
> memory, pointers, arrays, strings, structs, dynamic memory, function pointers, `void *`,
> multi-file programs, and the debugging tools `gdb` and `valgrind`.
>
> **Estimated time:** 1–2 weeks (about 2 hours a day)
>
> **Why this phase matters:** a linked list is structs plus pointers plus `malloc`. A tree is the same
> thing with two pointers. A graph is an array of linked lists. A hash table is an array of pointers.
> If you are weak at pointers, every later phase will feel hard. If you are strong at
> pointers, the later phases will feel easy.

---

## How to use this folder

```
phase-00-c-foundation/
├── README.md          <- you are here (theory + explanations)
├── examples/          <- 20 runnable example programs, read them WITH this README
├── problems/
│   └── PROBLEMS.md    <- 36 practice problems with hints
├── solutions/         <- full commented solution for every problem
└── Makefile           <- `make` builds everything, `make test` runs + checks for leaks
```

**Study method for each section:**
1. Read the section here.
2. Open the matching example file. Read every comment.
3. Compile and run it. Change something and predict the output *before* running it again.
4. Solve the matching problems **without** looking at the solution. Use the hint only when stuck for 20+ minutes.
5. Compare your solution with the given one.

---

## Table of Contents

0. [Setting up: compiling and running](#0-setting-up-compiling-and-running)
1. [Data types and `sizeof`](#1-data-types-and-sizeof)
2. [How memory is organised (stack, heap, static)](#2-how-memory-is-organised)
3. [Functions and pass-by-value](#3-functions-and-pass-by-value)
4. [Pointers: the core idea](#4-pointers-the-core-idea)
5. [Pointer arithmetic](#5-pointer-arithmetic)
6. [Arrays and pointers](#6-arrays-and-pointers)
7. [Strings](#7-strings)
8. [Pointer to pointer (`**`)](#8-pointer-to-pointer)
9. [2D arrays, three ways](#9-2d-arrays-three-ways)
10. [Structures and `typedef`](#10-structures-and-typedef)
11. [Self-referential structures](#11-self-referential-structures)
12. [Dynamic memory: `malloc`, `calloc`, `realloc`, `free`](#12-dynamic-memory)
13. [Building a dynamic array](#13-building-a-dynamic-array)
14. [Memory bugs and how to avoid them](#14-memory-bugs)
15. [`const` with pointers](#15-const-with-pointers)
16. [Function pointers](#16-function-pointers)
17. [`void *` and generic code](#17-void-pointers-and-generic-code)
18. [Multi-file programs, header files, Makefile](#18-multi-file-programs)
19. [Debugging: `assert`, `gdb`, `valgrind`](#19-debugging-tools)
20. [Phase 0 checklist](#20-phase-0-checklist)

---

## 0. Setting up: compiling and running

📄 Example: `examples/01_hello_compile.c`

> 🏠 **Real-life example:** think of an architect's drawing for a house. Workers can't build directly from
> the architect's sketches. Someone first checks them, converts them into construction drawings, and orders
> materials. Only then is the house built. Your `.c` file is the sketch. `gcc` turns it into a program the
> CPU can actually run.

```mermaid
flowchart LR
    A["hello.c<br/>(your source code)"] --> B["Preprocessor<br/>pastes #include files,<br/>replaces #define"]
    B --> C["Compiler<br/>C code to assembly"]
    C --> D["Assembler<br/>assembly to machine code<br/>(hello.o)"]
    D --> E["Linker<br/>joins your .o files<br/>with libraries (printf)"]
    E --> F["./hello<br/>executable"]
```

Every time you change the code you must **compile again**. The executable doesn't update itself.

C is a **compiled** language. Your `.c` text file is converted into a machine-code executable
before it runs.

```
 hello.c ──► [preprocessor] ──► [compiler] ──► [assembler] ──► [linker] ──► ./hello
             handles #include    C → assembly    → object file   joins .o files
             and #define                         (hello.o)       + libraries
```

**The command you will use for the entire course:**

```bash
gcc -Wall -Wextra -g file.c -o program
./program
```

| Flag | Meaning |
|------|---------|
| `-Wall -Wextra` | Show warnings. **Treat every warning as a bug** until you understand it. |
| `-g` | Add debug info (line numbers) for `gdb` and `valgrind`. |
| `-o program` | Name of the output file (default is `a.out`). |
| `-std=c11` | Use the C11 standard (optional but good). |
| `-O2` | Optimise (use later, when measuring speed). |

### `printf` format specifiers (memorise these)

| Specifier | Type | Example |
|-----------|------|---------|
| `%d` | `int` | `printf("%d", 5)` |
| `%u` | `unsigned int` | |
| `%ld` / `%lld` | `long` / `long long` | |
| `%f` / `%.2f` | `double` (2 decimals) | |
| `%c` | `char` | |
| `%s` | string (`char *`) | |
| `%p` | pointer (cast to `void *`) | `printf("%p", (void*)&x)` |
| `%zu` | `size_t` (result of `sizeof`) | |
| `%%` | a literal `%` | |

### Reading input

```c
int n;
scanf("%d", &n);          // & is needed: scanf must WRITE into n (see section 3)

char line[100];
fgets(line, sizeof line, stdin);   // safe: never writes more than 100 bytes
```

> ⚠️ `scanf("%s", buf)` can write past the end of `buf` if the user types a long word.
> Prefer `fgets`, or limit the width: `scanf("%99s", buf)`.

---

## 1. Data types and `sizeof`

📄 Example: `examples/02_types_sizeof.c`

> 🏠 **Real-life example:** data types are like containers in a kitchen. A `char` is a small spice box
> (1 byte), an `int` is a medium jar (4 bytes), and a `long long` is a big storage drum (8 bytes). If you pour
> 10 litres into a 1-litre jar it overflows. That is exactly what **integer overflow** is, and the extra
> doesn't go anywhere sensible.

Every variable occupies some **bytes** in memory. `sizeof` tells you how many.

| Type | Typical size (64-bit Linux) | Typical range |
|------|-----------------------------|---------------|
| `char` | 1 | −128 to 127 |
| `short` | 2 | −32,768 to 32,767 |
| `int` | 4 | about ±2.1 × 10⁹ |
| `long` | 8 | about ±9.2 × 10¹⁸ |
| `long long` | 8 | about ±9.2 × 10¹⁸ |
| `float` | 4 | ~7 significant digits |
| `double` | 8 | ~15 significant digits |
| any pointer | 8 | (an address) |

### Why this matters in DSA

1. **Memory cost.** An array of 1,000,000 `int` = 4 MB. Of `long long` = 8 MB.
2. **Overflow.** `int` holds at most about 2.1 billion. Summing large values or multiplying
   two numbers like 100,000 × 100,000 = 10¹⁰ **overflows** an `int`. Use `long long`:

```c
int a = 100000, b = 100000;
long long wrong = a * b;              // multiplication happens in int -> overflow FIRST
long long right = (long long)a * b;   // convert first, then multiply
```

3. **Integer division.** `7 / 2` is `3`, not `3.5`. The fraction is thrown away.
   `7 % 2` is `1` (the remainder). `%` will come up again and again (hashing, circular queues).

---

## 2. How memory is organised

📄 Example: `examples/03_memory_layout.c`

> 🏠 **Real-life example:**
> - The **stack** is like the stack of plates in a canteen. The last plate put on top is the first one taken
>   off. Every function call puts a "plate" (its frame) on top, and when the function returns that plate is removed.
> - The **heap** is like a storage godown where you rent space. You ask for space (`malloc`) and it stays
>   yours until **you** hand it back (`free`). If you forget to hand it back, you keep paying rent for space
>   you no longer use: a **memory leak**.
> - **Static/global** memory is like a notice board fixed on the wall. It's there for as long as the building
>   (the program) exists.

**How to decide where a variable should live:**

```mermaid
flowchart TD
    Q1{"Must the data survive<br/>after the function returns?"}
    Q1 -- No --> Q2{"Is the size known<br/>when writing the code,<br/>and reasonably small?"}
    Q2 -- Yes --> S["STACK<br/>normal local variable<br/>int arr[100];"]
    Q2 -- No --> H["HEAP<br/>malloc / free"]
    Q1 -- Yes --> Q3{"Needed for the whole<br/>program, by many functions?"}
    Q3 -- Yes --> G["STATIC / GLOBAL<br/>(use sparingly)"]
    Q3 -- No --> H
```

When your program runs, the operating system gives it memory divided into regions:

```
High address  ┌──────────────────────┐
              │        STACK         │  local variables & function calls
              │          ↓           │  (grows downward, freed automatically)
              │                      │
              │          ↑           │
              │         HEAP         │  memory from malloc/calloc/realloc
              │                      │  (lives until YOU call free)
              ├──────────────────────┤
              │     DATA / BSS       │  global and static variables
              ├──────────────────────┤
Low address   │    TEXT / RODATA     │  machine code, string literals (read-only)
              └──────────────────────┘
```

| Region | What lives there | Lifetime | Who frees it |
|--------|------------------|----------|--------------|
| Stack | local variables, function parameters | until the function returns | automatic |
| Heap | `malloc`'ed blocks | until `free()` | **you** |
| Data/BSS | globals, `static` variables | whole program | automatic |
| Text/Rodata | code, `"string literals"` | whole program | automatic, read-only |

### The stack and function calls

Each function call gets a **stack frame** (a block of stack memory for its locals). When the
function returns, its frame is popped and those locals no longer exist.

```
main() calls f() calls g():

   ┌─────────┐
   │ g frame │ <- top (most recent call)
   ├─────────┤
   │ f frame │
   ├─────────┤
   │main frame│
   └─────────┘
```

This is literally a **stack** data structure (last in, first out). Recursion (Phase 4) uses it,
and a **stack overflow** happens when recursion goes too deep and runs out of stack space
(typically 8 MB on Linux).

**Key DSA consequence:** a linked-list node must survive after the function that created
it returns, so nodes must live on the **heap** (`malloc`), never on the stack.

---

## 3. Functions and pass-by-value

📄 Example: `examples/04_pass_by_value.c`

> 🏠 **Real-life example:** giving a function an `int` is like giving someone a **photocopy** of your
> certificate. They can scribble on the photocopy, but your original stays unchanged. Giving a function a
> **pointer** is like giving them your **house address**: they can go there and actually change what's inside.

```mermaid
sequenceDiagram
    participant M as main (x=10, y=20)
    participant W as swap_wrong(a, b)
    participant R as swap_right(*a, *b)
    M->>W: copies 10 and 20
    Note over W: swaps its own copies<br/>a=20, b=10
    W-->>M: returns, copies destroyed
    Note over M: x=10, y=20 (unchanged)
    M->>R: addresses &x and &y
    Note over R: writes through the addresses<br/>*a=20, *b=10
    R-->>M: returns
    Note over M: x=20, y=10 (swapped)
```

In C, **every argument is copied** into the function. The function works on its copy.

```c
void swap_wrong(int a, int b) { int t = a; a = b; b = t; }

int x = 10, y = 20;
swap_wrong(x, y);    // x is still 10, y is still 20!
```

What happened in memory:

```
main's frame:   x=10   y=20
                  │      │   (values COPIED)
                  ▼      ▼
swap's frame:   a=10   b=20   ──swap──►  a=20 b=10   (frame destroyed on return)
```

**Fix:** pass the *addresses*, and have the function write through them:

```c
void swap_right(int *a, int *b) { int t = *a; *a = *b; *b = t; }
swap_right(&x, &y);  // now x=20, y=10
```

This is the #1 reason pointers exist. It is also why `scanf("%d", &n)` needs the `&`:
scanf has to write into your variable, so it needs the variable's address.

**Output parameters:** a function can "return" several values by writing into pointers:

```c
void min_max(const int arr[], int n, int *min_out, int *max_out);
```

---

## 4. Pointers: the core idea

📄 Example: `examples/05_pointer_basics.c`

> 🏠 **Real-life example:** in a bank's locker room every locker has a **number** (an address) and holds
> some **valuables** (a value). A pointer is a slip of paper with a locker number written on it.
> - `&x` asks "what is x's locker number?"
> - `*p` says "go to the locker written on slip p and open it".
> - `NULL` is a blank slip that points to no locker. Trying to open a locker from a blank slip is a crash.

```mermaid
flowchart LR
    P["p<br/>(slip of paper)<br/>value: 1000"] -- "points to" --> X["x at address 1000<br/>value: 42"]
    N["q = NULL<br/>(blank slip)"] -.-> Z["nothing<br/>(never dereference!)"]
```

**Reading pointer code:**

```mermaid
flowchart TD
    A{"Is the * in a<br/>declaration?<br/>int *p;"} -- Yes --> B["It means:<br/>p is a pointer"]
    A -- "No, in an expression" --> C{"Is it on the left<br/>of = ?"}
    C -- "Yes: *p = 5" --> D["WRITE 5 into the<br/>variable p points to"]
    C -- "No: y = *p" --> E["READ the value<br/>p points to"]
```

> **A pointer is a variable whose value is a memory address.**

Every byte of memory has an address (a number). A pointer stores one of those numbers.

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

| Expression | Meaning | Value here |
|------------|---------|------------|
| `x` | value of x | 42 |
| `&x` | **address of** x | 1000 |
| `p` | value of p (an address) | 1000 |
| `*p` | **value at** address p (dereference) | 42 |
| `&p` | address of p itself | 2000 |

### The two operators

- `&` (address-of): "where does this variable live?"
- `*` (dereference): "go to this address and use the value there."

They are opposites: `*&x` is `x`.

> ⚠️ **Two meanings of `*`:**
> In a **declaration** (`int *p;`), `*` means "p is a pointer".
> In an **expression** (`*p = 5;`), `*` means "the thing p points to".

### Writing through a pointer

```c
*p = 100;      // goes to address 1000 and stores 100 -> x is now 100
```

### Pointer types

`int *`, `double *`, `char *`, `struct node *` ... The type tells the compiler **how many
bytes to read** when dereferencing (4 for int, 8 for double) and how far `p + 1` moves.
On a given machine all pointers have the same size (8 bytes on 64-bit).

### `NULL`

`NULL` means "this pointer points to nothing". It is the standard "empty" marker:
the end of a linked list, a missing child in a tree, an empty slot in a hash table.

```c
int *q = NULL;
if (q != NULL) { use(*q); }     // ALWAYS check before dereferencing
```

Dereferencing `NULL` causes a crash (**segmentation fault**).

### Uninitialised pointers are dangerous

```c
int *p;      // contains garbage: points to a random address
*p = 5;      // writes to random memory -> crash or silent corruption
```

Always initialise pointers: either to a valid address or to `NULL`.

---

## 5. Pointer arithmetic

📄 Example: `examples/06_pointer_arithmetic.c`

> 🏠 **Real-life example:** on a street where every house is exactly 4 plots wide, "go 1 house ahead"
> means walk 4 plots, not 1. `p + 1` on an `int *` moves one *element* (4 bytes) ahead, because the
> compiler knows each house's width from the pointer's type.

Adding `1` to a pointer moves it to the **next element**, not the next byte. It moves
by `sizeof(*p)` bytes.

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
| `p + n`, `p - n` | ✅ | pointer n elements forward/back |
| `p++`, `p--` | ✅ | move by one element |
| `p2 - p1` | ✅ (same array) | number of elements between them (`ptrdiff_t`, print `%td`) |
| `p1 < p2` | ✅ (same array) | compare positions |
| `p1 + p2` | ❌ | meaningless, compile error |

You may point **one past the last element** (`arr + 4`) to mark the end, but you must not
dereference it.

### `*p++` vs `(*p)++`

```c
int v[3] = {1, 5, 9};
int *q = v;
int first = *q++;   // read *q (1), THEN move q to v[1]   (++ binds to q)
(*q)++;             // increment the value: v[1] 5 -> 6
```

Rule: postfix `++` binds tighter than `*`. When in doubt, use parentheses.

---

## 6. Arrays and pointers

📄 Example: `examples/07_arrays_and_pointers.c`

> 🏠 **Real-life example:** an array is like a row of seats in a railway coach numbered 0, 1, 2, …
> If you know where seat 0 is, you can walk straight to seat 37 without checking seats 1 to 36. That is why
> `a[i]` is O(1). The array name is "the location of seat 0", which is why it behaves like a pointer.

An array is a block of **contiguous** (side-by-side) elements of the same type. Contiguity
is what makes `arr[i]` an **O(1)** operation: address = start + i × size.

### Array decay

In almost every expression, the array name **turns into (decays to) a pointer to its first
element**:

```c
int arr[5];
int *p = arr;        // same as  p = &arr[0];
```

And **indexing is pointer arithmetic**:

```
arr[i]   ≡   *(arr + i)
```

### Arrays are not pointers, though

| | `int arr[5];` | `int *p = arr;` |
|---|---|---|
| `sizeof` | 20 (whole array) | 8 (just a pointer) |
| Can be re-assigned? | ❌ `arr = x;` is an error | ✅ |
| Owns memory? | yes, 20 bytes | no, only refers to memory |

### Passing arrays to functions

You **cannot** pass a whole array by value. The function only receives a pointer:

```c
void print_array(const int arr[], int n);   // identical to: const int *arr
```

So:
1. **Inside the function, `sizeof(arr)` is 8, not the array size.** You must pass the length `n`. (gcc even warns about this.)
2. The function **can modify** the caller's array (it has the address).
3. Use `const` if the function only reads.

The number-of-elements trick works **only where the array is declared**:

```c
int n = sizeof(arr) / sizeof(arr[0]);
```

### Initialisation rules

```c
int a[5] = {1, 2};      // {1, 2, 0, 0, 0}  -> missing elements become 0
int b[5] = {0};         // all zeros
int c[] = {4, 5, 6};    // size deduced = 3
int d[5];               // local: GARBAGE values! global: zeros
```

---

## 7. Strings

📄 Example: `examples/08_strings.c`

> 🏠 **Real-life example:** a C string is like a train whose last coach is a special **guard van**
> (`'\0'`). The train itself doesn't know its length. To count the coaches you walk from the engine
> until you reach the guard van. That walk is exactly what `strlen` does, and it's why `strlen` is O(n).

```mermaid
flowchart TD
    A["len = 0"] --> B{"s[len] == '\0' ?"}
    B -- No --> C["len++"] --> B
    B -- Yes --> D["return len"]
```

C has no string type. A string is a **`char` array ending with `'\0'`** (the null character,
value 0). Every string function walks until it finds `'\0'`.

```c
char s[] = "CAT";
```

```
┌─────┬─────┬─────┬──────┐
│ 'C' │ 'A' │ 'T' │ '\0' │   sizeof(s) = 4,  strlen(s) = 3
└─────┴─────┴─────┴──────┘
```

> **Golden rule:** a string of length n needs **n + 1** bytes.

### Two ways to create a string

```c
char a[] = "hello";        // array: a modifiable COPY on the stack
const char *b = "hello";   // pointer to a READ-ONLY literal
a[0] = 'H';                // OK
b[0] = 'H';                // UNDEFINED BEHAVIOUR (usually a crash)
```

### Characters are numbers (ASCII)

| Char | Code | Useful trick |
|------|------|--------------|
| `'0'`–`'9'` | 48–57 | digit value = `c - '0'` |
| `'A'`–`'Z'` | 65–90 | lowercase = `c + 32` or `c - 'A' + 'a'` |
| `'a'`–`'z'` | 97–122 | index in alphabet = `c - 'a'` (0..25) |

The `c - 'a'` trick will be used a lot for frequency arrays (anagrams, tries).

### Writing string functions yourself

The example implements `my_strlen`, `my_strcpy`, `my_strcmp`, `my_strcat` and `my_reverse`.
Here is the core pattern: **loop until `'\0'`**.

```c
size_t my_strlen(const char *s) {
    size_t len = 0;
    while (s[len] != '\0')
        len++;
    return len;
}
```

Dry run for `"CAT"`: len=0 'C' → 1 'A' → 2 'T' → 3 '\0' stop → return 3.

### `string.h` functions (once you know how they work)

| Function | Does |
|----------|------|
| `strlen(s)` | length (O(n) — it walks the string!) |
| `strcpy(d, s)` / `strncpy` | copy |
| `strcat(d, s)` | append |
| `strcmp(a, b)` | compare: <0, 0, >0 |
| `strchr(s, c)` | find a char |
| `strstr(s, sub)` | find a substring |
| `memcpy`, `memset`, `memcmp` | raw byte operations |

> ⚠️ Performance trap: `for (i = 0; i < strlen(s); i++)` calls strlen every iteration →
> O(n²). Store the length once: `size_t n = strlen(s);`.

---

## 8. Pointer to pointer

📄 Example: `examples/09_double_pointers.c`

> 🏠 **Real-life example:** your friend keeps your locker number on a slip, and the slip is kept in
> *their* drawer. If you want them to start using a **different locker**, you must be able to reach the slip
> itself and rewrite it. Changing the contents of the old locker isn't enough. A function that must change
> *which* memory the caller's pointer refers to needs the address of that pointer: `int **`.

```mermaid
flowchart TD
    Q{"What must the function<br/>change for the caller?"}
    Q -- "a value, e.g. an int" --> A["pass int *<br/>f(&x)"]
    Q -- "where a pointer points<br/>(head of a list,<br/>result of malloc)" --> B["pass int **<br/>f(&p)"]
    Q -- "nothing, it only reads" --> C["pass the value,<br/>or a const pointer"]
```

A pointer is a variable, so it has an address too. A pointer to a pointer stores that address.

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

### When do you need `**`?

**When a function must change the caller's pointer itself.** This is the same pass-by-value
rule as in section 3, one level up:

| You want the function to change... | Pass... |
|---|---|
| an `int` | `int *` |
| an `int *` (where it points) | `int **` |

```c
void allocate_right(int **ptr) {
    *ptr = malloc(sizeof(int));   // changes caller's pointer
}
int *a = NULL;
allocate_right(&a);               // a now points to heap memory
```

**This is exactly how linked-list insertion at the head works** (Phase 6):

```c
void push_front(Node **head, int value);   // must change where head points
```

Other uses: arrays of strings (`char **argv`), and 2D arrays made of row pointers (next section).

---

## 9. 2D arrays, three ways

📄 Example: `examples/10_2d_arrays.c`

> 🏠 **Real-life example:** a cinema hall has rows and seats. (A) is a hall whose layout is fixed when it's
> built. (B) is a hall where each row was built separately, possibly with different lengths (balcony rows are
> shorter). (C) is one long bench where you work out "row i, seat j" as `i * seats_per_row + j`.

```mermaid
flowchart TD
    Q1{"Size known when<br/>writing the code?"} -- Yes --> A["(A) int m[R][C]"]
    Q1 -- No --> Q2{"Rows of different<br/>lengths needed?"}
    Q2 -- Yes --> B["(B) int **m<br/>array of row pointers"]
    Q2 -- No --> C["(C) int *m<br/>one flat block, m[i*C+j]<br/>(fastest)"]
```

Grids and matrices show up in DP tables (Phase 12) and adjacency matrices (Phase 10).

### (A) Static 2D array — size known at compile time

```c
int m[3][4];
```

Stored **row-major**: row 0 completely, then row 1, and so on. Address of `m[i][j]` =
start + (i × 4 + j) × sizeof(int). When passing to a function, the column count is required:
`void f(int m[][4], int rows)`.

### (B) Array of row pointers — size decided at run time

```
  m ──► ┌────┐     ┌────┬────┬────┐
        │ ●──┼───► │    │    │    │  row 0 (separate malloc)
        ├────┤     └────┴────┴────┘
        │ ●──┼───► ┌────┬────┬────┐
        └────┘     │    │    │    │  row 1
                   └────┴────┴────┘
```

```c
int **m = malloc(rows * sizeof(int *));
for (i = 0; i < rows; i++) m[i] = calloc(cols, sizeof(int));
// use: m[i][j]
// free: each row first, then m
```

Rows can have different lengths ("jagged arrays"). This is how adjacency lists are built.

### (C) One flat block — fastest

```c
int *m = malloc(rows * cols * sizeof(int));
m[i * cols + j] = value;
free(m);                       // one free
```

One allocation, contiguous, cache-friendly. You do the index maths yourself.

| | Static | Row pointers | Flat |
|---|---|---|---|
| Size at run time | ❌ | ✅ | ✅ |
| Syntax `m[i][j]` | ✅ | ✅ | ❌ (`m[i*c+j]`) |
| Number of mallocs | 0 | rows + 1 | 1 |
| Jagged rows | ❌ | ✅ | ❌ |

---

## 10. Structures and `typedef`

📄 Example: `examples/11_structs.c`

> 🏠 **Real-life example:** a `struct` is like an admission form with fixed fields: roll number, name,
> CGPA. The form design is the `struct` type. Each filled-in form is a struct variable. `s.name` reads a field
> from a form in your hand, and `ps->name` reads a field from the form at a given address.

A `struct` groups related values into one new type. Every node of every data structure
in this course is a struct.

```c
struct student {
    int    roll;
    char   name[20];
    double cgpa;
};
struct student s1;
s1.roll = 1;                 // . accesses a member
```

### `typedef` — shorter names

```c
typedef struct point { int x, y; } Point;
Point p = {3, 4};            // instead of: struct point p
```

### `.` vs `->`

| You have | Access member with |
|----------|--------------------|
| a struct variable `s` | `s.member` |
| a pointer to struct `ps` | `ps->member` (same as `(*ps).member`) |

You will type `->` thousands of times: `node->next`, `root->left`, `graph->adj[i]`.

### Passing structs

- **By value** (`void f(Point p)`): copies the whole struct. The function can't change the original.
- **By pointer** (`void f(Point *p)`): no copy, and the function can modify the original. **This is the normal choice for data structures** (`void push(Stack *s, int x)`).

### Initialisation

```c
struct student s2 = { .roll = 2, .name = "Diya", .cgpa = 9.1 };  // designated (clear)
Point pts[3] = { {0,0}, {3,4}, {-1,2} };                            // array of structs
```

Assigning one struct to another (`copy = s1;`) copies **all** members, including arrays inside it.
You **cannot** compare structs with `==`. Compare member by member.

### Padding

The compiler may insert unused bytes so that each member sits at an address that is a
multiple of its size (alignment). So `sizeof(struct)` can be **bigger** than the sum of its members:

```
struct { char c; int i; char d; }      →  c _ _ _ i i i i d _ _ _   = 12 bytes
struct { int i; char c; char d; }      →  i i i i c d _ _           =  8 bytes
```

Ordering members from largest to smallest usually saves memory.

---

## 11. Self-referential structures

📄 Example: `examples/12_self_referential.c`

> 🏠 **Real-life example:** a **treasure hunt**. Each clue (node) holds a prize (data) and tells you where
> the next clue is hidden (next pointer). The last clue says "the hunt ends here" (NULL). To reach clue 5 you
> must follow clues 1 to 4. There is no jumping, which is why linked-list access is O(n).

```mermaid
flowchart LR
    H(["head"]) --> A["10 | next"]
    A --> B["20 | next"]
    B --> C["30 | next"]
    C --> N(["NULL"])
```

**Freeing a list safely:**

```mermaid
flowchart TD
    S["cur = head"] --> Q{"cur != NULL ?"}
    Q -- Yes --> A["next = cur->next<br/>(save it FIRST)"]
    A --> B["free(cur)"]
    B --> C["cur = next"]
    C --> Q
    Q -- No --> E["head = NULL<br/>done"]
```

A struct cannot contain itself (it would be infinitely big), but it **can contain a
pointer to its own type**. This is the single most important idea for Phases 6–10.

```c
typedef struct node {
    int data;
    struct node *next;    // 'struct node', because the typedef name isn't defined yet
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

**Traversal pattern** (memorise it):

```c
for (Node *cur = head; cur != NULL; cur = cur->next)
    printf("%d ", cur->data);
```

**Freeing pattern** (save `next` before freeing):

```c
while (cur != NULL) {
    Node *next = cur->next;   // if you free first, cur->next is gone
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

📄 Example: `examples/13_dynamic_memory.c`

> 🏠 **Real-life example:** `malloc` is like checking into a hotel room. You get a room number (the pointer),
> and the room is yours until you check out (`free`). `calloc` is a room cleaned before you arrive (zeroed).
> `realloc` is asking for a bigger room: the hotel may move you to a new room number, carrying your luggage
> (your data) along. After checkout, the old key (pointer) must not be used. Throw it away by setting it to `NULL`.

```mermaid
flowchart TD
    A["p = malloc(n * sizeof *p)"] --> B{"p == NULL ?"}
    B -- Yes --> E["report error,<br/>clean up, return"]
    B -- No --> C["use p[0] .. p[n-1]"]
    C --> D["free(p)"]
    D --> F["p = NULL"]
```

**Growing a block safely with realloc:**

```mermaid
flowchart TD
    A["tmp = realloc(p, new_size)"] --> B{"tmp == NULL ?"}
    B -- Yes --> C["p is STILL valid<br/>handle the error<br/>(don't lose p!)"]
    B -- No --> D["p = tmp<br/>(old address may be gone)"]
```

Stack memory is limited and disappears when a function returns. When you need memory
whose **size is known only at run time**, or that must **outlive the function**, you
ask the heap. Include `<stdlib.h>`.

| Function | What it does | Memory contents |
|----------|--------------|-----------------|
| `malloc(bytes)` | allocate a block | **garbage** |
| `calloc(count, size)` | allocate count × size | **all zeros** |
| `realloc(ptr, new_bytes)` | resize a block (may move it) | old content kept |
| `free(ptr)` | give the block back | — |

All three allocators return `NULL` on failure.

### The correct pattern

```c
int *a = malloc(n * sizeof *a);   // sizeof *a = size of one element; stays right if type changes
if (a == NULL) {                  // 1. check
    perror("malloc");
    return 1;
}
/* 2. use a[0] .. a[n-1] */
free(a);                          // 3. free exactly once
a = NULL;                         // 4. prevent accidental reuse
```

### `realloc` safely

`realloc` may move your data to a new address and return that new address. If it fails,
it returns `NULL` and **the old block is still valid**. So never write `a = realloc(a, ...)`:
on failure you lose the only pointer to the old block (a leak).

```c
int *tmp = realloc(a, new_n * sizeof *a);
if (tmp == NULL) { /* a is still valid; handle error */ }
else a = tmp;
```

### Rules of ownership

1. Every `malloc`/`calloc`/`realloc` needs **exactly one** `free`.
2. Decide which part of the code **owns** each block (who frees it). Document it.
3. `free(NULL)` is safe and does nothing.
4. Freeing memory you didn't allocate (e.g. a stack variable) is undefined behaviour.

---

## 13. Building a dynamic array

📄 Example: `examples/14_dynamic_array.c`

> 🏠 **Real-life example:** a growing family in a rented flat. When the flat is full, they don't move to a
> flat with just one extra room every time a child is born (moving is expensive!). They move to a flat
> **twice as big**. Moves become rare, so the average cost per new family member stays small. That's
> exactly why the capacity **doubles**.

```mermaid
flowchart TD
    A["push(value)"] --> B{"size == capacity ?"}
    B -- No --> D["data[size] = value<br/>size++"]
    B -- Yes --> C["new_cap = capacity * 2<br/>tmp = realloc(...)"]
    C --> C2{"tmp == NULL ?"}
    C2 -- Yes --> F["return failure<br/>(old data still safe)"]
    C2 -- No --> C3["data = tmp<br/>capacity = new_cap"]
    C3 --> D
```

This is our first real data structure: a **growable array** (like C++ `vector` or Python `list`).

```c
typedef struct {
    int    *data;      // heap block
    size_t  size;      // elements in use
    size_t  capacity;  // elements that fit
} IntVector;
```

```
size = 3, capacity = 4
┌────┬────┬────┬────┐
│ 10 │ 20 │ 30 │ ?? │
└────┴────┴────┴────┘
```

**Push algorithm:**
1. If `size == capacity`, **double** the capacity with `realloc`.
2. `data[size] = value; size++;`

### Why double?

If we grew by 1 each time, every push would copy all elements: 1 + 2 + 3 + … + n = O(n²) total.
Doubling means copies happen rarely (at sizes 4, 8, 16, 32 …). The total copy work is under
2n, so **each push is O(1) on average**. This is called *amortised O(1)*, and Phase 1 explains it.

The example also shows good API design: functions return `1`/`0` for success/failure and
use output pointers (`int *out`) for results. All later data structures follow this style.

---

## 14. Memory bugs

📄 Example: `examples/15_memory_bugs.c`

**What to do when your program crashes or behaves strangely:**

```mermaid
flowchart TD
    A["Program crashes or prints garbage"] --> B["Compile with -g<br/>(and -Wall -Wextra)"]
    B --> C["Run: valgrind --leak-check=full ./prog"]
    C --> D{"What does it report?"}
    D -- "Invalid read/write" --> E["out of bounds or<br/>use-after-free:<br/>check the indices and<br/>free order on that line"]
    D -- "uninitialised value" --> F["a variable or malloc block<br/>was read before being set"]
    D -- "definitely lost" --> G["a missing free():<br/>who owns that block?"]
    D -- "Invalid free" --> H["double free or<br/>freeing a non-heap pointer"]
    D -- "nothing, but it still segfaults" --> I["gdb ./prog then run,<br/>then bt to see the line"]
```

These bugs often **don't crash immediately**. They corrupt memory silently and crash later,
somewhere else. `valgrind` (section 19) finds them.

| # | Bug | Example | Prevention |
|---|-----|---------|------------|
| 1 | Returning address of a local | `int x; return &x;` | return heap memory, or a value |
| 2 | **Memory leak** | lose the last pointer to a block | free before reassigning; one owner |
| 3 | **Use after free** | `free(p); *p = 1;` | `p = NULL` after free |
| 4 | **Double free** | `free(p); free(p);` | `p = NULL` after free |
| 5 | **Buffer overflow** | `char s[5]; strcpy(s, "Hello");` | allocate `len + 1`; bound loops |
| 6 | Off-by-one | `for (i = 0; i <= n; i++)` | valid indices are `0 .. n-1` |
| 7 | Uninitialised read | `malloc` then read | `calloc`, or initialise |
| 8 | NULL dereference | `head->next` when head is NULL | check `!= NULL` first |

**Segmentation fault ("segfault")** = your program touched memory it isn't allowed to
(usually NULL, freed memory, or far out of bounds). Debug with `gdb` (see section 19).

---

## 15. `const` with pointers

📄 Example: `examples/18_const_and_pointers.c`

Read declarations **right to left**:

| Declaration | Read as | Change `*p`? | Move `p`? |
|-------------|---------|--------------|-----------|
| `const int *p` | p is a pointer to a const int | ❌ | ✅ |
| `int *const p` | p is a const pointer to an int | ✅ | ❌ |
| `const int *const p` | const pointer to const int | ❌ | ❌ |

Use `const` on every pointer parameter the function only reads:
`int sum(const int *arr, int n)`. It documents intent and the compiler blocks mistakes.

`#define MAX 100` is plain text substitution (no type). `const int max = 100;` is a typed
read-only variable. Both are used for constants.

---

## 16. Function pointers

📄 Example: `examples/16_function_pointers.c`

> 🏠 **Real-life example:** a TV remote has buttons that each call a different action. A function pointer is
> like a **programmable button**: you decide which action it triggers. `qsort` is a sorting machine with one
> programmable button, "compare these two". You plug in your own comparison and it does all the rest.

```mermaid
sequenceDiagram
    participant Y as your code
    participant Q as qsort
    participant C as your cmp function
    Y->>Q: qsort(arr, n, size, cmp)
    loop many times while sorting
        Q->>C: cmp(&elem_i, &elem_j)
        C-->>Q: negative / 0 / positive
        Note over Q: swaps or moves elements<br/>based on the answer
    end
    Q-->>Y: array is sorted
```

Functions also live at addresses, so you can point to them, store them and pass them around.

```c
int add(int a, int b) { return a + b; }

int (*op)(int, int) = add;   // parentheses around *op are REQUIRED
int r = op(2, 3);            // calls add -> 5
```

Without the parentheses, `int *op(int, int)` would declare a *function returning int\**.

### Make it readable with `typedef`

```c
typedef int (*BinaryOp)(int, int);
BinaryOp table[] = { add, sub, mul };   // dispatch table
```

### Callbacks

A function that takes another function lets the caller decide part of the behaviour:

```c
void map_array(int *arr, int n, int (*transform)(int));
map_array(arr, n, square);
```

### `qsort` — the most important use in DSA

```c
void qsort(void *base, size_t n, size_t size,
           int (*cmp)(const void *, const void *));
```

The comparator gets **pointers to two elements** and returns negative / zero / positive:

```c
int cmp_ascending(const void *a, const void *b) {
    int x = *(const int *)a;
    int y = *(const int *)b;
    return (x > y) - (x < y);   // returns -1, 0 or 1
}
qsort(arr, n, sizeof arr[0], cmp_ascending);
```

> ⚠️ The popular `return x - y;` can overflow for large values (e.g. `INT_MAX - (-1)`).
> `(x > y) - (x < y)` is always safe.

---

## 17. Void pointers and generic code

📄 Example: `examples/17_void_pointers_generic.c`

> 🏠 **Real-life example:** a courier company moves sealed boxes without knowing what's inside. It only
> needs the box **size** (`size_t size`) and the address. `void *` is that sealed box. Only the sender and
> receiver (your callback functions) open it and know whether it holds an `int`, a `double` or a struct.

`void *` is a "pointer to unknown type". Any object pointer converts to and from `void *`
automatically. This is how C writes **generic** code (one function for all types), like
`qsort`, `memcpy` and `malloc` itself (it returns `void *`).

**Rules:**
1. You can't dereference `void *` (the size is unknown). Cast first: `*(int *)vp`.
2. You can't do arithmetic on `void *` in standard C. Cast to `char *`/`unsigned char *`
   (1 byte per step): `(char *)base + i * size` = address of element i.
3. Pass the **element size** so the function knows how many bytes to handle.
4. Pass a **function pointer** for type-specific operations (compare, print, free).

```c
void generic_swap(void *a, void *b, size_t size) {
    unsigned char tmp[64];
    memcpy(tmp, a, size);
    memcpy(a, b, size);
    memcpy(b, tmp, size);
}
```

Later phases use this idea to build data structures that store any type. For learning, the
phases mostly use `int` to keep the focus on the algorithm.

---

## 18. Multi-file programs

📄 Example: `examples/19_multi_file/` (stack.h, stack.c, main.c, Makefile)

> 🏠 **Real-life example:** a restaurant **menu** (`stack.h`) tells customers what dishes exist and what you
> get. The **kitchen** (`stack.c`) contains how each dish is actually cooked. Customers (`main.c`) only read
> the menu. The kitchen can change its recipes without reprinting the menu, as long as the dishes stay the same.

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

`make` looks at this graph. If only `stack.c` changed, it rebuilds `stack.o` and relinks, and skips `main.o`.

Real projects split code into modules. Each data structure in this course is meant to become
**its own module**, so by the end you have your own DSA library.

| File | Contains |
|------|----------|
| `stack.h` (header) | the **interface**: type definitions and function prototypes |
| `stack.c` | the **implementation**: function bodies |
| `main.c` | code that **uses** the module, via `#include "stack.h"` |

### Header guards

```c
#ifndef STACK_H
#define STACK_H
/* declarations */
#endif
```

If the header is included twice, the second time `STACK_H` is already defined, so the
content is skipped. This prevents "redefinition" errors.

- `#include <stdio.h>` — angle brackets: system headers.
- `#include "stack.h"` — quotes: your own headers (searched in the current folder first).

### `static` functions

A `static` function is visible only inside its own `.c` file, like a private helper
(`is_full` in `stack.c`).

### Compiling multiple files

```bash
gcc -Wall -Wextra -g main.c stack.c -o stack_demo
```

### Makefile

`make` automates the build and recompiles only the files that changed.

```make
stack_demo: main.o stack.o
	gcc main.o stack.o -o stack_demo     # this line MUST start with a TAB

main.o: main.c stack.h
	gcc -c main.c                       # -c = compile only, produce main.o
```

Run `make` to build and `make clean` to delete the build files.

---

## 19. Debugging tools

📄 Example: `examples/20_assert_debug.c`

**A simple debugging routine to follow every time:**

```mermaid
flowchart TD
    A["Write a small piece of code"] --> B["Compile: gcc -Wall -Wextra -g"]
    B --> C{"Any warnings?"}
    C -- Yes --> D["Fix them first"] --> B
    C -- No --> E["Run with asserts / test cases"]
    E --> F{"Correct output?"}
    F -- No --> G["gdb: break, next, print<br/>step through the logic"] --> A
    F -- Yes --> H["valgrind --leak-check=full"]
    H --> I{"0 errors, no leaks?"}
    I -- No --> J["fix the reported line"] --> B
    I -- Yes --> K["Done: move on"]
```

### `assert`

```c
#include <assert.h>
assert(i >= 0 && i < n);
```

If the condition is false, the program stops and prints the file and line. This is great for
checking assumptions and for writing **self-tests** (every solution in this course uses it).
Compiling with `-DNDEBUG` removes all asserts.

### `gdb` — step through your program

```bash
gcc -g prog.c -o prog
gdb ./prog
```

| Command | Meaning |
|---------|---------|
| `break main` / `b 25` | stop at function `main` / line 25 |
| `run` (`r`) | start the program |
| `next` (`n`) | run the next line (don't enter functions) |
| `step` (`s`) | run the next line, entering functions |
| `print x` (`p x`) | show a variable: `p *node`, `p arr[3]`, `p *arr@5` (5 elements) |
| `backtrace` (`bt`) | show the call stack: **use this right after a segfault** |
| `continue` (`c`) | run until the next breakpoint |
| `watch x` | stop whenever x changes |
| `quit` (`q`) | exit |

**Finding a segfault in 10 seconds:** `gdb ./prog` → `run` → it crashes → `bt` → it shows the
exact line → `p` the pointers on that line, and one of them will be NULL or garbage.

### `valgrind` — find memory bugs

```bash
valgrind --leak-check=full ./prog
```

What to look for in the output:

| Message | Meaning |
|---------|---------|
| `Invalid read/write of size 4` | out of bounds or use-after-free (it shows the line!) |
| `Conditional jump depends on uninitialised value` | reading garbage memory |
| `Invalid free()` | double free or freeing a non-heap pointer |
| `definitely lost: 40 bytes in 1 blocks` | memory leak |
| `All heap blocks were freed -- no leaks are possible` | 🎉 perfect |

**Habit for this whole course:** run every data structure you write under valgrind until it says
*"All heap blocks were freed"* with *"ERROR SUMMARY: 0 errors"*.

---

## 20. Phase 0 checklist

Move to Phase 1 only when you can do all of these **without looking anything up**:

- [ ] Compile with `-Wall -Wextra -g` and fix every warning
- [ ] Explain stack vs heap, and why linked-list nodes go on the heap
- [ ] Explain why `swap(int a, int b)` fails and write the pointer version
- [ ] Draw memory diagrams for `int x; int *p = &x; int **pp = &p;`
- [ ] Explain `arr[i] == *(arr + i)` and why `sizeof` differs inside a function
- [ ] Write `strlen`, `strcpy`, `strcmp`, `strcat` and reverse from scratch
- [ ] Know when you need `**` (a function changing the caller's pointer)
- [ ] Allocate and free a 2D array at run time
- [ ] Define a struct with `typedef`, use `.` and `->`, explain padding
- [ ] Build a 3-node linked list by hand, print it and free it
- [ ] Use `malloc`/`calloc`/`realloc`/`free` with NULL checks and safe realloc
- [ ] Build a growable dynamic array and explain why capacity doubles
- [ ] Name 8 memory bugs and how to avoid each one
- [ ] Write a `qsort` comparator, ascending and descending
- [ ] Write a generic function using `void *` + size + a function pointer
- [ ] Split a module into `.h` + `.c` with header guards and build it with a Makefile
- [ ] Find a segfault with `gdb` → `bt`, and a leak with `valgrind`
- [ ] Solve at least 30 of the 36 problems in `problems/PROBLEMS.md`

**Next:** Phase 1 — Complexity Analysis (Big-O, recurrences, the Master Theorem).
