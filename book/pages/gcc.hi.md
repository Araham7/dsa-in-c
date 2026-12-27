# अपने कंप्यूटर पर gcc से चलाएँ

किताब का कंपाइलर ब्राउज़र में चलता है और इस कोर्स की C को कवर करता है। असली प्रोजेक्ट में पूरा कंपाइलर, जैसे **gcc**, इस्तेमाल होता है। किताब का हर प्रोग्राम gcc से भी चलता है, और यह रहा तरीका।

```mermaid
flowchart LR
    A["file.c लिखें"] --> B["gcc कंपाइल करता है"]
    B --> C["./prog चलाता है"]
    C --> D["make test पूरा भाग चलाता है"]
```

## 1. gcc इंस्टॉल करें

| कंप्यूटर | क्या टाइप करें |
|---|---|
| Windows | [MSYS2](https://www.msys2.org/) इंस्टॉल करें, "MSYS2 UCRT64" खोलें और `pacman -S mingw-w64-ucrt-x86_64-gcc make` लिखें |
| Ubuntu / Debian Linux | `sudo apt install build-essential` |
| Fedora Linux | `sudo dnf install gcc make` |
| macOS | `xcode-select --install` (इससे clang आता है, `gcc` लिखने पर वही चलता है) |
| Android फ़ोन | F-Droid से Termux इंस्टॉल करें, फिर `pkg install clang make` |

जाँच लें: `gcc --version` वर्ज़न दिखाता है।

## 2. एक प्रोग्राम कंपाइल करके चलाएँ

प्रोग्राम के कार्ड पर ⬇ बटन से डाउनलोड करें, या फ़ाइल में कॉपी करें, फिर:

```bash
gcc -std=c11 -Wall -Wextra -g file.c -o prog -lm
./prog
```

- `-Wall -Wextra` चेतावनियाँ दिखाता है, जो अक्सर असली ग़लती की ओर इशारा करती हैं।
- `-g` डीबगर (`gdb ./prog`) के लिए लाइन नंबर रखता है।
- `-lm` math लाइब्रेरी (`sqrt`, `pow` आदि) जोड़ता है।
- Windows पर प्रोग्राम `prog.exe` बनता है; MSYS2 विंडो में `./prog` से चलाएँ।

## 3. पूरा कोर्स make से

```bash
git clone https://github.com/Araham7/dsa-in-c
cd dsa-in-c/hi/phase-05-searching-sorting
make          # हर उदाहरण और हल build/ में बनाता है
make test     # सब चलाता है; PASS का मतलब प्रोग्राम ने ख़ुद को जाँच लिया
QUICK=1 make test   # यही, छोटे डेटा के साथ, जल्दी
```

अपनी भाषा का फ़ोल्डर लें: `en`, `hinglish`, `hi` या `bn`। कोड चारों में एक जैसा है।

## 4. जब ब्राउज़र "not supported" कहे

कुछ चीज़ें सिर्फ़ पूरे कंपाइलर में चलती हैं: `goto`, bit-fields, `_Generic`, और `<unistd.h>` या `<pthread.h>` जैसे हेडर। अगर किताब का कंपाइलर ऐसा संदेश दिखाए, तो प्रोग्राम ऊपर बताए तरीके से gcc पर चलाएँ।
