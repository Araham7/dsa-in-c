/* Problem 05: Garden [0, n] ko paani dene ke liye minimum TAPS. Position i par tap i
 *             range r[i] ke saath [i - r[i], i + r[i]] cover karta hai. Asambhav ho to -1.
 * "Jump game" mein badlo: best[x] = kisi bhi tap ka sabse door right end jiska
 * interval x par (ya pehle, x tak clip karke) shuru ho. Phir greedily coverage badhao
 * min_jumps ki tarah: current covered end se, covered hisse ke andar shuru hone walon mein
 * sabse door pahunchne wala interval chuno.  O(n).
 * (Wahi algorithm "video stitching" hal karta hai: [0, T] cover karne wale sabse kam clips.)
 * Taps ke subsets par brute force se jaancha gaya.
 */
#include <stdio.h>
#include <assert.h>
#include "rnd.h"

int min_taps(int n, const int *r)
{
    int best[256] = {0};
    for (int i = 0; i <= n; i++) {
        int l = i - r[i] < 0 ? 0 : i - r[i], rr = i + r[i] > n ? n : i + r[i];
        if (rr > best[l]) best[l] = rr;
    }
    int taps = 0, covered = 0, far = 0;
    for (int x = 0; x < n; x++) {                      /* unit segments [x, x+1] par chalo */
        if (best[x] > far) far = best[x];
        if (x == covered) {                            /* 'covered' ke paar jaane ke liye ek aur tap kholna padega */
            if (far <= x) return -1;
            taps++;
            covered = far;
        }
    }
    return taps;
}

int main(void)
{
    int a[] = {3, 4, 1, 1, 0, 0}, b[] = {0, 0, 0, 0};
    assert(min_taps(5, a) == 1 && min_taps(3, b) == -1);
    int r[20];
    for (int it = 0; it < 5000; it++) {
        int n = rnd(1, 12);
        for (int i = 0; i <= n; i++) r[i] = rnd(0, 3);
        int want = -1;
        for (int mask = 0; mask < (1 << (n + 1)); mask++) {
            int cnt = __builtin_popcount(mask);
            if (want >= 0 && cnt >= want) continue;
            char cov[32] = {0};                        /* unit segment [x, x+1] covered? */
            for (int i = 0; i <= n; i++) if (mask >> i & 1) for (int x = i - r[i]; x < i + r[i]; x++) if (x >= 0 && x < n) cov[x] = 1;
            int ok = 1;
            for (int x = 0; x < n; x++) if (!cov[x]) ok = 0;
            if (ok) want = cnt;
        }
        assert(min_taps(n, r) == want);
    }
    printf("p05 OK\n");
    return 0;
}
