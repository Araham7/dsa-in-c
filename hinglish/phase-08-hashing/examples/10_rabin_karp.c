/* Example 10: ROLLING HASH aur Rabin-Karp string search.
 *
 * Window s[i..i+m-1] ka hash base B mein ek number ki tarah, mod M:
 *     H = s[i]*B^(m-1) + s[i+1]*B^(m-2) + ... + s[i+m-1]      (mod M)
 * O(1) mein ek kadam right khiskao:
 *     H' = (H - s[i]*B^(m-1)) * B + s[i+m]
 * Asli zindagi: pichhle 7 dinon ki baarish ka chalta "jod" - aaj ka jodo, window se
 * bahar gaya din ghatao; saare 7 din dobara jodne ki zaroorat nahi.
 *
 * Agar hashes match karein to bhi hum strings COMPARE karte hain (collision sambhav hai), isliye
 * jawab hamesha sahi hai; expected time O(n + m).
 * Collisions dikhaane ke liye hum jaan-boojhkar chhote modulus ke saath jhoothe alarms ginte hain.
 */
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <assert.h>
#include "../solutions/rnd.h"

/* matches ki sankhya return karta hai, positions rakhta hai; *false_alarms = hash hits jo match nahi the */
int rabin_karp(const char *t, const char *p, uint64_t M, int *pos, int *false_alarms)
{
    int n = (int)strlen(t), m = (int)strlen(p), cnt = 0;
    *false_alarms = 0;
    if (m == 0 || m > n) return 0;
    const uint64_t B = 256;
    uint64_t hp = 0, ht = 0, pw = 1;                /* pw = B^(m-1) mod M */
    for (int i = 0; i < m - 1; i++) pw = pw * B % M;
    for (int i = 0; i < m; i++) { hp = (hp * B + (unsigned char)p[i]) % M; ht = (ht * B + (unsigned char)t[i]) % M; }
    for (int i = 0; ; i++) {
        if (hp == ht) {
            if (memcmp(t + i, p, m) == 0) pos[cnt++] = i;
            else (*false_alarms)++;
        }
        if (i + m >= n) break;
        ht = (ht + M - (unsigned char)t[i] * pw % M) % M;     /* left char hatao (+M ise non-negative rakhta hai) */
        ht = (ht * B + (unsigned char)t[i + m]) % M;         /* right char jodo */
    }
    return cnt;
}

int main(void)
{
    int pos[2000], fa;
    int k = rabin_karp("abracadabra", "abra", 1000000007ULL, pos, &fa);
    assert(k == 2 && pos[0] == 0 && pos[1] == 7);

    char t[2001], p[6];
    long fa_big = 0, fa_small = 0;
    for (int it = 0; it < 300; it++) {
        int n = rnd(1, 2000), m = rnd(1, 5);
        for (int i = 0; i < n; i++) t[i] = (char)('a' + rnd(0, 2));
        t[n] = '\0';
        for (int i = 0; i < m; i++) p[i] = (char)('a' + rnd(0, 2));
        p[m] = '\0';
        int want = 0;
        for (int i = 0; i + m <= n; i++) want += memcmp(t + i, p, m) == 0;
        assert(rabin_karp(t, p, 1000000007ULL, pos, &fa) == want); fa_big += fa;
        assert(rabin_karp(t, p, 13, pos, &fa) == want);           fa_small += fa;   /* phir bhi sahi! */
    }
    printf("Rabin-Karp OK. false alarms: M=1e9+7 -> %ld,  M=13 -> %ld (more collisions, same answers)\n", fa_big, fa_small);
    return 0;
}
