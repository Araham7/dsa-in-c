/* উদাহরণ 10: ROLLING HASH আর Rabin-Karp string search।
 *
 * Window s[i..i+m-1]-এর hash base B-তে একটি সংখ্যা হিসেবে, mod M:
 *     H = s[i]*B^(m-1) + s[i+1]*B^(m-2) + ... + s[i+m-1]      (mod M)
 * O(1)-এ এক ধাপ ডানে সরাও:
 *     H' = (H - s[i]*B^(m-1)) * B + s[i+m]
 * বাস্তব জীবন: গত 7 দিনের বৃষ্টির চলতি "যোগফল" - আজকেরটা যোগ করো, window থেকে
 * বেরিয়ে যাওয়া দিন বিয়োগ করো; সব 7 দিন আবার যোগের দরকার নেই।
 *
 * Hash মিললেও আমরা স্ট্রিং তুলনা করি (collision সম্ভব), তাই
 * উত্তর সবসময় সঠিক; প্রত্যাশিত সময় O(n + m)।
 * Collision দেখাতে ইচ্ছে করে ছোট modulus দিয়ে ভুয়া alarm গুনি।
 */
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <assert.h>
#include "../solutions/rnd.h"

/* match-এর সংখ্যা ফেরত দেয়, অবস্থান রাখে; *false_alarms = যেসব hash hit match ছিল না */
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
        ht = (ht + M - (unsigned char)t[i] * pw % M) % M;     /* বাম char সরাও (+M একে অ-ঋণাত্মক রাখে) */
        ht = (ht * B + (unsigned char)t[i + m]) % M;         /* ডান char যোগ করো */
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
        assert(rabin_karp(t, p, 13, pos, &fa) == want);           fa_small += fa;   /* তবুও সঠিক! */
    }
    printf("Rabin-Karp OK. false alarms: M=1e9+7 -> %ld,  M=13 -> %ld (more collisions, same answers)\n", fa_big, fa_small);
    return 0;
}
