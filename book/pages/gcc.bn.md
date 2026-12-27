# নিজের কম্পিউটারে gcc দিয়ে চালান

বইয়ের কম্পাইলার ব্রাউজারে চলে আর এই কোর্সের C কভার করে। আসল প্রজেক্টে পুরো কম্পাইলার, যেমন **gcc**, ব্যবহার হয়। বইয়ের প্রতিটি প্রোগ্রাম gcc দিয়েও চলে, আর এই হলো উপায়।

```mermaid
flowchart LR
    A["file.c লিখুন"] --> B["gcc কম্পাইল করে"]
    B --> C["./prog চালায়"]
    C --> D["make test পুরো অংশ চালায়"]
```

## 1. gcc ইনস্টল করুন

| কম্পিউটার | কী টাইপ করবেন |
|---|---|
| Windows | [MSYS2](https://www.msys2.org/) ইনস্টল করুন, "MSYS2 UCRT64" খুলুন আর `pacman -S mingw-w64-ucrt-x86_64-gcc make` লিখুন |
| Ubuntu / Debian Linux | `sudo apt install build-essential` |
| Fedora Linux | `sudo dnf install gcc make` |
| macOS | `xcode-select --install` (এতে clang আসে, `gcc` লিখলে সেটাই চলে) |
| Android ফোন | F-Droid থেকে Termux ইনস্টল করুন, তারপর `pkg install clang make` |

যাচাই করুন: `gcc --version` ভার্সন দেখায়।

## 2. একটি প্রোগ্রাম কম্পাইল করে চালান

প্রোগ্রামের কার্ডে ⬇ বোতাম দিয়ে ডাউনলোড করুন, বা ফাইলে কপি করুন, তারপর:

```bash
gcc -std=c11 -Wall -Wextra -g file.c -o prog -lm
./prog
```

- `-Wall -Wextra` সতর্কবার্তা দেখায়, যা প্রায়ই আসল ভুলের দিকে ইঙ্গিত করে।
- `-g` ডিবাগারের (`gdb ./prog`) জন্য লাইন নম্বর রাখে।
- `-lm` math লাইব্রেরি (`sqrt`, `pow` ইত্যাদি) যোগ করে।
- Windows-এ প্রোগ্রাম `prog.exe` হয়; MSYS2 উইন্ডোতে `./prog` দিয়ে চালান।

## 3. পুরো কোর্স make দিয়ে

```bash
git clone https://github.com/Araham7/dsa-in-c
cd dsa-in-c/bn/phase-05-searching-sorting
make          # প্রতিটি উদাহরণ আর সমাধান build/-এ তৈরি করে
make test     # সব চালায়; PASS মানে প্রোগ্রাম নিজেকে যাচাই করেছে
QUICK=1 make test   # একই, ছোট ডেটা নিয়ে, দ্রুত
```

নিজের ভাষার ফোল্ডার নিন: `en`, `hinglish`, `hi` বা `bn`। কোড চারটিতেই একই।

## 4. ব্রাউজার যখন "not supported" বলে

কিছু জিনিস শুধু পুরো কম্পাইলারে চলে: `goto`, bit-fields, `_Generic`, আর `<unistd.h>` বা `<pthread.h>`-এর মতো হেডার। বইয়ের কম্পাইলার এমন বার্তা দেখালে প্রোগ্রামটি ওপরের উপায়ে gcc দিয়ে চালান।
