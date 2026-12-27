# The DSA in C book website

This folder turns the course into a book website on GitHub Pages, in **English, Hinglish, Hindi and Bangla**,
with a code editor and a C compiler of its own that runs in the browser.

**Read it:** https://araham7.github.io/dsa-in-c/

## What the book has

- **14 parts** (Phase 0 to 13), each `##` section of a phase README is one chapter: concept, diagram, code, complexity.
- **Practice problems** of every part with hints and a solution that opens on a click.
- **Run** on every example and solution: the program runs in the page, and the book reports the exit code and any memory that was not freed (like valgrind).
- **Code editor**: colours, line numbers, auto-indent, brackets, live error check while you type, `Ctrl+Enter` runs, input for `scanf`, the files of the part on the left. Changes are kept in the browser.
- **Visualizers** inside the chapters: sorting (bubble, selection, insertion, shell, merge, quick, heap), binary search, linked list (insert, delete, reverse), stack, queue, BST (insert and traversals), BFS, DFS and Dijkstra. Each visualizer has a **2D** tab (SVG) and a **3D** tab (WebGL).
- Language toggle on every page, search (`/` or `Ctrl+K`), dark mode, works on phones.
- **Bangla** pages use the Noto Serif Bengali and Noto Sans Bengali fonts (SIL Open Font License), loaded from jsDelivr only on Bangla pages, so Bengali letters look the same on every device.

## How it is built

The `.md` notes and the `.c` files are read straight from `en/`, `hinglish/` and `hi/`, so the course stays the single source:
a fix in a `.c` or `.md` file shows up in the book after the next push.

```mermaid
flowchart LR
    A["en/ hinglish/ hi/<br/>README.md, PROBLEMS.md, .c, .h"] --> B["book/build.js<br/>markdown to HTML,<br/>chapters, problems, search"]
    B --> C["_site/data/*.json"]
    A --> D["_site/src/ (the C files)"]
    E["book/site/<br/>app, editor, visualizers"] --> F["_site/"]
    G["book/cc/<br/>C compiler"] --> F
    C --> F
    D --> F
    F --> H["GitHub Pages"]
```

On every push to `main`, [`.github/workflows/book.yml`](../.github/workflows/book.yml) does this:

```mermaid
flowchart TD
    P["push to main"] --> M["make test in every phase (gcc)"]
    M --> T["book/test/cc-test.js:<br/>every program with gcc and with the book's compiler,<br/>outputs compared"]
    T --> B["node book/build.js"]
    B --> D["deploy to GitHub Pages"]
```

## The C compiler (`book/cc/`)

Plain JavaScript, no library. It compiles C11 to JavaScript and runs it in a Web Worker, so a program with an endless loop never freezes the page (Stop ends it).

```mermaid
flowchart LR
    S["C source"] --> PP["pp.js<br/>lexer and preprocessor<br/>#include, #define, #if"]
    PP --> PA["parse.js<br/>syntax tree and types"]
    PA --> G["gen.js<br/>JavaScript code"]
    G --> R["rt.js<br/>memory, malloc/free, printf, scanf,<br/>string.h, math.h, qsort, rand"]
    R --> O["output in the page"]
```

- Memory is one `ArrayBuffer`. Pointers are byte addresses, so pointer arithmetic, casts, unions, `memcpy` and `struct` layout work as in gcc on x86-64 (`sizeof(long)` and `sizeof(void *)` are 8).
- `int` is a JavaScript number with 32-bit wrap-around. `long`, `long long`, `size_t` and `unsigned __int128` are `BigInt`, so 64-bit overflow and `% 1000000007` give exactly the numbers that gcc gives.
- `printf` formats doubles exactly (round half to even, like glibc), `rand()` gives the same numbers as glibc, and the arguments of a call are evaluated from right to left, like gcc.
- `malloc` finds double `free`, a `free` of a pointer that malloc never gave, and memory that was never freed.
- `int a[n]` (variable-size arrays), `struct` by value, function pointers, `qsort` with your own compare function, several `.c` files in one program (`examples/19_multi_file/`).
- Not supported: `goto`, bit-fields, `_Generic`, files (`fopen`), threads. Deep recursion can hit the browser's stack limit sooner than a real program.

## Testing

```bash
node book/test/cc-test.js en              # all 770 programs: gcc vs the book's compiler
node book/test/cc-test.js en phase-06     # one part
```

Every program is compiled with `gcc -std=c11 -g` and run with `QUICK=1` (as `make test` does), then compiled and run with the book's
compiler, and stdout and the exit code are compared. Programs that print times or addresses are compared by exit code only.
Last result: **770 of 770** programs give the same result as gcc (761 the same output byte for byte, 9 print times or addresses).
The book shows the latest result on its page "About the C compiler".

```bash
node book/test/expected.js         # gcc's output of every solution -> book/test/expected.json (for Submit)
node book/test/practice-test.js    # every solution passes its own Submit check, and every starter compiles
STARTER=1 node book/test/practice-test.js   # also lists starters that would pass while still empty
```

Last result: **522 of 522** solutions pass their own Submit check (509 check functions, 13 compare the whole program's output).

## Build it on your computer

```bash
node book/build.js                 # writes _site/
cd _site && python3 -m http.server 8000
# open http://localhost:8000
```

You need Node.js 20 or newer. The diagrams are drawn by Mermaid, loaded from jsDelivr when a page has one.

## 2D and 3D visualizers

Every visualizer has two tabs. Both draw the same step of the algorithm, so you can switch at any moment.
The 3D tab starts only when you open it, and the book remembers which tab you used last.

```mermaid
flowchart LR
    A["Algorithm steps<br/>(viz.js)"] --> B{"Tab"}
    B -->|2D| C["SVG drawing"]
    B -->|3D| D["Scene: boxes, rods,<br/>spheres, labels"]
    D --> E["viz3d.js<br/>WebGL engine"]
    E --> S["1. Shadow map<br/>(depth from the light)"]
    S --> R["2. Reflection on the floor<br/>(stencil, mirrored scene)"]
    R --> M["3. Floor with grid,<br/>then the parts (GGX light)"]
    M --> L["4. Labels and the step<br/>on a 2D canvas"]
```

What the 3D view does:

- **Controls:** drag to turn; two fingers, right-drag or Shift-drag to move; pinch or wheel to zoom; double-tap or double-click to put the view back; Top, Front and Side buttons.
- **Light:** physically based shading (GGX), soft shadows from a shadow map, a floor with a grid that shows the parts mirrored in it. Light and dark mode have their own colours.
- **Animation:** smooth easing between steps; when two bars are swapped they jump over each other in an arc; new parts grow in and removed parts shrink away; the parts being compared or visited glow and pulse.
- **Labels:** each number sits on a small card that follows the part, and the current step is shown at the top.
- **Phones:** it draws only when something changes, at most 30 frames a second for the glow, and stops when the visualizer is off the screen. If a phone is slow, it turns down the resolution, the shadow detail and the reflection by itself.

If the device has no WebGL, the 3D tab is hidden and the 2D tab keeps working.

## Practice: Submit

Every practice problem has a **Khud likho / Try it yourself** button. It opens the code editor with a starter: the solution file with
the body of each function you have to write replaced by a TODO, and a small `main` of your own for trying things with **Run**.
**Submit** then checks your code with the book's own tests.

```mermaid
flowchart LR
    A["Your functions"] --> C["Your code + the solution's main<br/>(assert lines become counted checks)"]
    B["Tested solution"] --> C
    C --> D["Book's C compiler<br/>in a Web Worker, 20 s limit"]
    D --> E["X of Y checks pass,<br/>first failing check"]
    D --> F["Output compared with<br/>gcc's output (expected.json)"]
    E --> G{"All pass, no empty<br/>starter left?"}
    F --> G
    G -->|yes| H["Solved: saved in the browser,<br/>progress on the part and problems pages"]
```

- The checks are the solution's own `assert` tests; the build makes the expected output by running every solution with gcc in GitHub Actions (`book/test/expected.js`), nobody writes it by hand.
- 13 solutions have no separate function to write; there the whole program is yours and its output is compared.
- 4 problems of Part 1 (P02, P03, P05, P06) are proofs on paper with no program. They show the worked answer from `solutions/SOLUTIONS.md` and an **I solved it** button, so every one of the 526 problems can be marked solved.
- 5 solutions print something that changes from run to run (time, addresses); for those only the checks count.
- A function that is still the empty starter never counts as solved, even when the tests happen to pass.
- Solved problems are kept in this browser (`localStorage`), so they show on this device only.

## Report a mistake

At the end of every chapter and problems page there is **Report a mistake**. It opens a new GitHub issue in
[Araham7/dsa-in-c](https://github.com/Araham7/dsa-in-c/issues) with the page link and the language filled in; the reader only writes
what is wrong. A GitHub account is needed to send it.

## When the browser compiler is not enough

The book's compiler covers the C of this course, not all of C. When it meets something it does not have (`goto`, bit-fields,
`_Generic`, headers like `<unistd.h>`), the message says so and links the page **Run on your computer with gcc**
(`book/pages/gcc.<lang>.md`, in all four languages): installing gcc on Windows, Linux, macOS and Android (Termux), compiling one file,
and `make` / `make test` for a whole part. Every code card and every full program in a chapter has a ⬇ download button.

## Phone, tablet, laptop and PC

The book is laid out for every screen. On a phone the sidebar opens from the menu button, the visualizer buttons
wrap onto two lines, the code editor puts the file list above the code, and Previous / Next stay at the bottom of the
screen. Wide screens get a wider page. A layout check opened every kind of page in Chrome at 360, 412, 768, 1024 and
1440 pixels wide and found nothing wider than the screen. The check lives on the branch `layout-test`
(`.github/workflows/layout.yml` and `.github/layout/shots.mjs`): merge `main` into it and push, and it commits fresh
screenshots and a report (`layout-shots/`) to that branch.

## Diagrams

The Mermaid diagrams from the course READMEs are drawn in the page. Each one keeps a box of a fixed size while it
is being drawn, so the page does not jump, and then fits the width of the page with a limit on its height
(440 px, 300 px on a phone). Tap or click a diagram to open it on the full screen: pinch or scroll to zoom,
drag to move, double-tap or ⟲ to fit it again, ✕ or Esc to close.

## Install as an app, and offline

The book is a Progressive Web App. Chrome, Edge and Android show an **Install** button in the top bar (the arrow
icon); on iPhone and iPad the button says how to add the book from Safari's Share menu. Once installed it opens from
the home screen like an app.

```mermaid
flowchart LR
    A["First visit"] --> B["sw.js keeps the page,<br/>the compiler and the code"]
    B --> C["In the background:<br/>all chapters of your language"]
    C --> D["Offline: chapters, editor,<br/>compiler and visualizers work"]
    E["New version of the book"] --> F["New file names (?v=…),<br/>the old copy is removed"]
```

Every file the page asks for carries the version of the book (`?v=` and a hash of the site, the compiler, the
chapters and the programs), so after a change readers never keep an old copy. Example programs are kept as they
are opened.

## Files

| File | What it does |
|---|---|
| `build.js` | builds `_site/` from the course folders |
| `site/index.html`, `site/app.css`, `site/app.js` | the book: pages, sidebar, language toggle, search, dark mode, Run buttons |
| `site/editor.js` | the code editor page |
| `site/viz.js` | the visualizers: the steps of each algorithm, drawn in 2D (SVG) and as a 3D scene |
| `site/viz3d.js` | the 3D engine: plain WebGL, no library; boxes, rods, cones, spheres, GGX light, shadow map, floor reflection and grid, touch controls, view buttons, animation, labels, frame-rate control |
| `site/i18n.js` | the words of the interface in English, Hinglish, Hindi and Bangla |
| `site/hl.js` | colours C code (used by the build and by the editor) |
| `site/worker.js` | compiles and runs one program in a Web Worker |
| `site/sw.js` | the service worker: keeps the book for offline use (the build writes its version and file list) |
| `site/manifest.webmanifest`, `site/icon-*.png`, `site/apple-touch-icon.png` | what a phone or computer needs to install the book as an app |
| `cc/pp.js`, `cc/headers.js`, `cc/parse.js`, `cc/gen.js`, `cc/rt.js` | the C compiler and its library |
| `test/cc-test.js` | compares every course program with gcc |
| `test/expected.js` | gcc's output of every solution, for Submit |
| `test/practice-test.js` | every solution passes its own Submit check |
| `site/practice.js` | Submit: makes the starter and the check from a solution, reads the result (used by the page and by the test) |
| `pages/*.md` | extra pages, such as "Run on your computer with gcc", one file per language |
| `vendor/marked.js` | Markdown parser [marked](https://github.com/markedjs/marked) (MIT License) |
