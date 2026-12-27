# DSA in C — From Zero to Advanced

A complete Data Structures & Algorithms course in **pure C**: 14 phases (0–13), detailed notes,
runnable examples, practice problems with hints, and fully commented, tested solutions.

## 📖 Read it as a book

**[Open the book](https://araham7.github.io/dsa-in-c/)** in English, Hinglish, Hindi or Bangla. Every chapter has its diagrams and code,
every example and solution has a **Run** button, and the **code editor** compiles and runs your C program right in the browser,
with a C compiler written for this book (it also reports memory that was never freed). Sorting, searching, linked lists, stacks,
queues, trees and graphs have step-by-step **visualizers**, each in a **2D** and a **3D** view (the 3D view is a small
WebGL engine written for the book, with no library: soft shadows, a reflective floor, animated steps; drag to turn,
two fingers to move, pinch to zoom). The book works on phones, tablets, laptops and PCs, and you can **install** it as an app
that also works offline. Every practice problem has a **Submit** button that checks your code with the book's own tests,
every page has **Report a mistake**, and a page shows how to run the programs on your computer with gcc. All 770 programs of the course were checked: the book's compiler
gives the same result as gcc. How the book is built: [book/README.md](book/README.md).

```mermaid
flowchart LR
    A["Course folders<br/>en, hinglish, hi, bn"] --> B["book/build.js"]
    B --> C["Book website<br/>on GitHub Pages"]
    D["book/cc<br/>own C compiler"] --> C
    C --> E["Read, Run, Edit,<br/>Visualize"]
```

The same course is available in four languages. Pick one:

| Language | Folder | Start here |
|---|---|---|
| 🇬🇧 English | [`en/`](en/) | [en/README.md](en/README.md) |
| 🇮🇳 Hinglish (Roman script) | [`hinglish/`](hinglish/) | [hinglish/README.md](hinglish/README.md) |
| 🇮🇳 हिन्दी (Hindi) | [`hi/`](hi/) | [hi/README.md](hi/README.md) |
| 🇧🇩🇮🇳 বাংলা (Bangla) | [`bn/`](bn/) | [bn/README.md](bn/README.md) |

All four folders contain **exactly the same C code**. Only the notes and the code comments are translated.

## Phases

| # | Topic |
|---|---|
| 0 | C foundation |
| 1 | Complexity analysis |
| 2 | Math & bit manipulation |
| 3 | Arrays & strings |
| 4 | Recursion & backtracking |
| 5 | Searching & sorting |
| 6 | Linked lists |
| 7 | Stacks & queues |
| 8 | Hashing |
| 9 | Trees |
| 10 | Graphs |
| 11 | Greedy & divide and conquer |
| 12 | Dynamic programming |
| 13 | Advanced topics |

## Build and test

You need `gcc` (or `clang`) and `make`, on Linux, WSL or macOS.

```bash
cd en/phase-03-arrays-strings    # or any language / phase folder
make          # build all examples and solutions
make test     # build and run every program; each one checks itself
make clean    # remove the build/ folder
```

## Book website

```bash
node book/build.js                 # builds the book into _site/
node book/test/cc-test.js en       # every program with gcc and with the book's compiler
```

On every push to `main`, GitHub Actions runs `make test` in every phase, compares all programs with gcc and puts the book on GitHub Pages.

## License

- **Code** (`.c`, `.h` files and Makefiles): [MIT License](LICENSE)
- **Notes and documentation** (the `.md` files, in every language): [CC BY 4.0](LICENSE-docs)

You are free to use, share and adapt this course, including for teaching, as long as you
credit the author and link back to this repository.
