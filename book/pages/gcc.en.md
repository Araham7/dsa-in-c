# Run on your computer with gcc

The book's compiler runs in the browser and covers the C that this course uses. Real projects use a full compiler such as **gcc**. Every program of the book also runs with gcc, and this is how to do it.

```mermaid
flowchart LR
    A["Write file.c"] --> B["gcc compiles it"]
    B --> C["./prog runs it"]
    C --> D["make test runs a whole part"]
```

## 1. Install gcc

| Computer | What to type |
|---|---|
| Windows | Install [MSYS2](https://www.msys2.org/), open "MSYS2 UCRT64" and type `pacman -S mingw-w64-ucrt-x86_64-gcc make` |
| Ubuntu / Debian Linux | `sudo apt install build-essential` |
| Fedora Linux | `sudo dnf install gcc make` |
| macOS | `xcode-select --install` (this installs clang, which `gcc` also calls) |
| Android phone | Install Termux from F-Droid, then `pkg install clang make` |

Check it: `gcc --version` prints the version.

## 2. Compile and run one program

Download a program with the ⬇ button on its card, or copy it into a file, then:

```bash
gcc -std=c11 -Wall -Wextra -g file.c -o prog -lm
./prog
```

- `-Wall -Wextra` shows warnings, which often point at real mistakes.
- `-g` keeps line numbers for a debugger (`gdb ./prog`).
- `-lm` links the math library (`sqrt`, `pow` and so on).
- On Windows the program is `prog.exe`; run it with `./prog` in the MSYS2 window.

## 3. The whole course with make

```bash
git clone https://github.com/Araham7/dsa-in-c
cd dsa-in-c/en/phase-05-searching-sorting
make          # builds every example and solution into build/
make test     # runs them all; PASS means the program checked itself
QUICK=1 make test   # the same with smaller data, faster
```

Use the folder of your language: `en`, `hinglish`, `hi` or `bn`. The code is the same in all four.

## 4. When the browser says "not supported"

A few things work only with a full compiler: `goto`, bit-fields, `_Generic`, and headers such as `<unistd.h>` or `<pthread.h>`. If the book's compiler shows such a message, run the program with gcc as above.
