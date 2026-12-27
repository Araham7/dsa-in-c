/* Problem 36: 2^B se chhote n numbers diye hain, HAR ek ke liye gino array mein kitne
 *             numbers usse "compatible" hain: x & y == 0 (koi common set bit nahi - jaise
 *             log jinke free-time slots nahi takraate).
 * y x ke saath compatible hai  <=>  y ~x ka SUBMASK hai. Isliye:
 *   f[mask] = kitne numbers mask ke barabar hain;  SOS DP ise badalta hai
 *   g[mask] = kitne numbers mask ke submasks hain        O(B * 2^B) mein
 * aur x ka jawab g[~x & full] hai.
 * Saath hi nikaala: superset sums (mirror trick). O(n^2) / O(4^B) se jaancha gaya.
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "rnd.h"

#define B 12
#define FULL ((1 << B) - 1)

void sos_sub(int *g) { for (int b = 0; b < B; b++) for (int m = 0; m <= FULL; m++) if (m >> b & 1) g[m] += g[m ^ (1 << b)]; }
void sos_sup(int *g) { for (int b = 0; b < B; b++) for (int m = 0; m <= FULL; m++) if (!(m >> b & 1)) g[m] += g[m | (1 << b)]; }

int main(void)
{
    static int a[3000], g[1 << B], h[1 << B], f[1 << B];
    for (int it = 0; it < 20; it++) {
        int n = rnd(1, 3000), bits = rnd(1, B), lim = (1 << bits) - 1;
        memset(f, 0, sizeof f);
        for (int i = 0; i < n; i++) { a[i] = rnd(0, lim) & rnd(0, lim); f[a[i]]++; }   /* do ka AND: kam bits wale masks */
        memcpy(g, f, sizeof f); sos_sub(g);
        memcpy(h, f, sizeof f); sos_sup(h);
        for (int i = 0; i < n; i++) {
            int want = 0;
            for (int j = 0; j < n; j++) want += (a[i] & a[j]) == 0;
            assert(g[~a[i] & FULL] == want);
        }
        for (int q = 0; q < 200; q++) {
            int m = rnd(0, FULL), ws = 0, wp = 0;
            for (int s = m; ; s = (s - 1) & m) { ws += f[s]; if (!s) break; }   /* submask enumeration */
            for (int x = 0; x <= FULL; x++) if ((x & m) == m) wp += f[x];
            assert(g[m] == ws && h[m] == wp);
        }
    }
    printf("p36 OK\n");
    return 0;
}
