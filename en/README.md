# DSA in C — From Zero to Advanced

A complete, self-contained course in Data Structures & Algorithms using **pure C**.
No books needed: every topic has detailed notes, runnable examples, practice problems with hints,
and fully commented, tested solutions.

## How every phase folder is organised

```
phase-XX-name/
├── README.md        theory and explanations (read this first)
├── examples/        runnable example programs with inline comments
├── problems/
│   └── PROBLEMS.md  practice problems with hints and approaches
├── solutions/       full commented solutions (each one self-tests with assert)
└── Makefile         make / make test / make clean
```

## Requirements (Linux / WSL / macOS)

```bash
sudo apt install build-essential gdb valgrind     # Ubuntu / Debian / WSL
```

Compile a single file:

```bash
gcc -Wall -Wextra -g file.c -o prog && ./prog
```

Build and test a whole phase:

```bash
cd phase-00-c-foundation
make test        # every program runs under valgrind: PASS = correct output + no leaks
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

## Viewing the diagrams

The notes contain **Mermaid flowcharts** (code blocks starting with ` ```mermaid `). They render as pictures in:
- **GitHub / GitLab**: automatically, when you push this folder to a repository
- **VS Code**: install the extension *"Markdown Preview Mermaid Support"*, then open a README and press `Ctrl+Shift+V`
- **Obsidian** and **Typora**: automatically
- Anywhere else: paste the block into https://mermaid.live

Boxes marked 🏠 **Real-life example** explain each idea with an everyday situation before the technical details.

## Golden rules for the whole course
1. Type the code yourself. Don't copy-paste it.
2. Predict the output before you run anything.
3. Compile with `-Wall -Wextra` and fix every warning.
4. Run everything under `valgrind` until it reports 0 errors and no leaks.
5. Draw boxes and arrows on paper for every pointer operation.
