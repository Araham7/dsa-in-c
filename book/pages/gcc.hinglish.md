# Apne computer par gcc se chalao

Book ka compiler browser mein chalta hai aur is course ki C ko cover karta hai. Asli projects mein poora compiler, jaise **gcc**, use hota hai. Book ka har program gcc se bhi chalta hai, aur ye raha tareeka.

```mermaid
flowchart LR
    A["file.c likho"] --> B["gcc compile karta hai"]
    B --> C["./prog chalata hai"]
    C --> D["make test poora part chalata hai"]
```

## 1. gcc install karo

| Computer | Kya type karna hai |
|---|---|
| Windows | [MSYS2](https://www.msys2.org/) install karo, "MSYS2 UCRT64" kholo aur `pacman -S mingw-w64-ucrt-x86_64-gcc make` likho |
| Ubuntu / Debian Linux | `sudo apt install build-essential` |
| Fedora Linux | `sudo dnf install gcc make` |
| macOS | `xcode-select --install` (isse clang aata hai, `gcc` likhne par wahi chalta hai) |
| Android phone | F-Droid se Termux install karo, phir `pkg install clang make` |

Jaanch lo: `gcc --version` version dikhata hai.

## 2. Ek program compile karke chalao

Program ke card par ⬇ button se download karo, ya file mein copy karo, phir:

```bash
gcc -std=c11 -Wall -Wextra -g file.c -o prog -lm
./prog
```

- `-Wall -Wextra` warnings dikhata hai, jo aksar asli galti ki taraf ishara karti hain.
- `-g` debugger (`gdb ./prog`) ke liye line numbers rakhta hai.
- `-lm` math library (`sqrt`, `pow` waghera) jodta hai.
- Windows par program `prog.exe` banta hai; MSYS2 window mein `./prog` se chalao.

## 3. Poora course make se

```bash
git clone https://github.com/Araham7/dsa-in-c
cd dsa-in-c/hinglish/phase-05-searching-sorting
make          # har example aur solution build/ mein banata hai
make test     # sab chalata hai; PASS matlab program ne khud ko check kar liya
QUICK=1 make test   # yahi, chhote data ke saath, jaldi
```

Apni bhasha ka folder lo: `en`, `hinglish`, `hi` ya `bn`. Code chaaron mein ek jaisa hai.

## 4. Jab browser "not supported" bole

Kuch cheezein sirf poore compiler mein chalti hain: `goto`, bit-fields, `_Generic`, aur `<unistd.h>` ya `<pthread.h>` jaise headers. Agar book ka compiler aisa message dikhaye, to program upar wale tareeke se gcc par chalao.
