# DSA in C — Zero se Advanced tak

**Pure C** mein Data Structures & Algorithms ka ek complete, apne aap mein poora course.
Kisi book ki zarurat nahi: har topic ke detailed notes, chalne wale examples, hints ke saath practice problems,
aur poore comments wale, tested solutions.

<a id="how-every-phase-folder-is-organised"></a>
## Har phase folder kaise organise hai

```
phase-XX-name/
├── README.md        theory aur explanations (sabse pehle ise padho)
├── examples/        inline comments ke saath chalne wale example programs
├── problems/
│   └── PROBLEMS.md  hints aur approaches ke saath practice problems
├── solutions/       poore commented solutions (har ek assert se khud ko test karta hai)
└── Makefile         make / make test / make clean
```

<a id="requirements-linux--wsl--macos"></a>
## Zaruratein (Linux / WSL / macOS)

```bash
sudo apt install build-essential gdb valgrind     # Ubuntu / Debian / WSL
```

Ek single file compile karo:

```bash
gcc -Wall -Wextra -g file.c -o prog && ./prog
```

Poora phase build aur test karo:

```bash
cd phase-00-c-foundation
make test        # har program valgrind ke under chalta hai: PASS = sahi output + koi leak nahi
```

## Roadmap

| Phase | Topic | Status |
|-------|-------|--------|
| 0 | C foundation: pointers, memory, structs, function pointers, tools | ✅ ready |
| 1 | Complexity analysis: Big-O, recurrences, Master Theorem | ✅ ready |
| 2 | Math & bit manipulation | ✅ ready |
| 3 | Arrays & strings (two pointers, sliding window, KMP …) | ✅ ready |
| 4 | Recursion & backtracking | ✅ ready |
| 5 | Searching & sorting | ✅ ready |
| 6 | Linked lists | ✅ ready |
| 7 | Stacks & queues | ✅ ready |
| 8 | Hashing | ✅ ready |
| 9 | Trees (BST, AVL, heap, trie, segment tree, Fenwick) | ✅ ready |
| 10 | Graphs | ✅ ready |
| 11 | Greedy & divide and conquer | ✅ ready |
| 12 | Dynamic programming | ✅ ready |
| 13 | Advanced topics | ✅ ready |

<a id="viewing-the-diagrams"></a>
## Diagrams kaise dekhein

Notes mein **Mermaid flowcharts** hain (code blocks jo ` ```mermaid ` se shuru hote hain). Ye picture ban kar dikhte hain:
- **GitHub / GitLab**: apne aap, jab aap ye folder kisi repository mein push karte ho
- **VS Code**: extension *"Markdown Preview Mermaid Support"* install karo, phir README kholo aur `Ctrl+Shift+V` dabao
- **Obsidian** aur **Typora**: apne aap
- Kahin aur: block ko https://mermaid.live mein paste karo

🏠 **Asli zindagi ka udaharan** wale boxes har idea ko technical details se pehle roz ki zindagi ki kisi situation se samjhate hain.

<a id="golden-rules-for-the-whole-course"></a>
## Poore course ke golden rules
1. Code khud type karo. Copy-paste mat karo.
2. Kuch bhi chalane se pehle output predict karo.
3. `-Wall -Wextra` ke saath compile karo aur har warning theek karo.
4. Sab kuch `valgrind` ke under chalao jab tak wo 0 errors aur koi leak nahi bataye.
5. Har pointer operation ke liye kaagaz par boxes aur arrows banao.
