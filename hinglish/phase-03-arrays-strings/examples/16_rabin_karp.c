/*
 * 16_rabin_karp.c
 * ---------------
 * Topic : Rabin-Karp: ROLLING HASH ke saath pattern matching.
 *
 * String ko base B mein ek number maano, ek bade prime M ke modulo:
 *   h("abc") = (a*B^2 + b*B + c) mod M
 * Window ko O(1) mein ek step right khiskana:
 *   left char hatao     : h - s[i]*B^(m-1)
 *   khiskao              : * B
 *   naya char jodo       : + s[i+m]
 * Pehle hashes compare karo; sirf match hone par characters compare karo (taaki
 * COLLISION ko hataya ja sake - same hash wali alag strings).
 * Apekshit O(n + m). Bahut collisions ho to worst case O(n*m) (acche M ke saath durlabh).
 * Same length ke BAHUT patterns dhoondhne, ya substring problems ke liye chamakta hai.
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
        if (hp == ht && memcmp(t + i, p, m) == 0)     /* galat positives se bachne ke liye verify karo */
            pos[count++] = i;
        if (i + m >= n) break;
        /* roll: t[i] hatao, t[i+m] jodo   (+ M*... value ko non-negative rakhta hai) */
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
