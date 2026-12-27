/* সমস্যা 05: বাগান [0, n]-এ জল দিতে ন্যূনতম TAP। অবস্থান i-তে tap i
 *             range r[i]-সহ [i - r[i], i + r[i]] ঢাকে। অসম্ভব হলে -1।
 * "Jump game"-এ বদলাও: best[x] = যেকোনো tap-এর সবচেয়ে দূরের right end যার
 * interval x-এ (বা আগে, x-এ clip করে) শুরু। তারপর greedily coverage বাড়াও
 * min_jumps-এর মতো: বর্তমান ঢাকা end থেকে, ঢাকা অংশের ভেতরে শুরু হওয়াদের মধ্যে
 * সবচেয়ে দূরে পৌঁছানো interval বাছো।  O(n)।
 * (একই অ্যালগরিদম "video stitching" সমাধান করে: [0, T] ঢাকা সবচেয়ে কম clip।)
 * Tap-এর subset-এ brute force দিয়ে যাচাই।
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
    for (int x = 0; x < n; x++) {                      /* unit segment [x, x+1] ধরে চলো */
        if (best[x] > far) far = best[x];
        if (x == covered) {                            /* 'covered' পেরোতে আরেকটি tap খুলতে হবে */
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
            char cov[32] = {0};                        /* unit segment [x, x+1] ঢাকা? */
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
