/*
 * 16_rabin_karp.c
 * ---------------
 * Topic : Rabin-Karp: pattern matching with a ROLLING HASH.
 *
 * Treat a string as a number in base B, modulo a large prime M:
 *   h("abc") = (a*B^2 + b*B + c) mod M
 * Sliding the window one step right in O(1):
 *   remove the left char : h - s[i]*B^(m-1)
 *   shift                : * B
 *   add the new char     : + s[i+m]
 * Compare hashes first; only when they match, compare characters (to rule out
 * a COLLISION - different strings with the same hash).
 * Expected O(n + m). Worst case O(n*m) if many collisions (rare with a good M).
 * Shines for searching MANY patterns of the same length, or substring problems.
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
        if (hp == ht && memcmp(t + i, p, m) == 0)     /* verify to avoid false positives */
            pos[count++] = i;
        if (i + m >= n) break;
        /* roll: drop t[i], add t[i+m]   (+ M*... keeps the value non-negative) */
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
