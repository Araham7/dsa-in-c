/*
 * 16_rabin_karp.c
 * ---------------
 * विषय : Rabin-Karp: ROLLING HASH के साथ pattern matching।
 *
 * स्ट्रिंग को आधार B में एक संख्या मानें, एक बड़े अभाज्य M के modulo:
 *   h("abc") = (a*B^2 + b*B + c) mod M
 * Window को O(1) में एक कदम दाएँ खिसकाना:
 *   बायाँ अक्षर हटाएँ   : h - s[i]*B^(m-1)
 *   खिसकाएँ             : * B
 *   नया अक्षर जोड़ें    : + s[i+m]
 * पहले hash की तुलना करें; सिर्फ़ मेल होने पर अक्षरों की तुलना करें (ताकि
 * COLLISION को हटाया जा सके - समान hash वाली अलग स्ट्रिंग)।
 * अपेक्षित O(n + m)। बहुत collisions हों तो सबसे बुरा मामला O(n*m) (अच्छे M के साथ दुर्लभ)।
 * समान लंबाई के कई patterns खोजने, या substring प्रश्नों के लिए चमकता है।
 */

#include <stdio.h>
#include <string.h>
#include <assert.h>

#define B 131ULL
#define M 1000000007ULL

int rabin_karp(const char *t, const char *p, int *pos)
{
    int n = (int)strlen(t), m = (int)strlen(p), count = 0;
    if (m == 0 || m > n) return 0;

    unsigned long long hp = 0, ht = 0, power = 1;      /* power = B^(m-1) mod M */
    for (int i = 0; i < m; i++) {
        hp = (hp * B + (unsigned char)p[i]) % M;
        ht = (ht * B + (unsigned char)t[i]) % M;
        if (i < m - 1) power = power * B % M;
    }
    for (int i = 0; ; i++) {
        if (hp == ht && memcmp(t + i, p, m) == 0)     /* ग़लत positives से बचने के लिए जाँचें */
            pos[count++] = i;
        if (i + m >= n) break;
        /* roll: t[i] हटाएँ, t[i+m] जोड़ें   (+ M*... मान को अऋणात्मक रखता है) */
        ht = (ht + M - (unsigned char)t[i] * power % M) % M;
        ht = (ht * B + (unsigned char)t[i + m]) % M;
    }
    return count;
}

int main(void)
{
    int pos[64];
    int c = rabin_karp("abracadabra", "abra", pos);
    printf("\"abra\" found %d times at %d and %d\n", c, pos[0], pos[1]);
    assert(c == 2 && pos[0] == 0 && pos[1] == 7);

    c = rabin_karp("aaaaa", "aa", pos);
    assert(c == 4);
    c = rabin_karp("hello", "xyz", pos);
    assert(c == 0);
    return 0;
}
