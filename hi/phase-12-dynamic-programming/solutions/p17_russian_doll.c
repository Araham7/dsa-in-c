/* प्रश्न 17: Russian doll envelopes। (w, h) (W, H) के अंदर fit होता है अगर w < W और h < H।
 *             एक के अंदर एक nested envelopes की अधिकतम संख्या?
 *   [[5,4],[6,4],[6,7],[2,3]] -> 3   (2,3) < (5,4) < (6,7)
 * Trick: width ASCENDING से sort करें, और बराबर widths के लिए height DESCENDING से; फिर
 * उत्तर heights का LIS है (सख़्ती से बढ़ता), O(n log n)।
 * Descending tie-break समान width के दो envelopes को दोनों चुने जाने से
 * रोकता है (उनकी heights घटती होंगी, इसलिए एक बढ़ते sequence में नहीं)।
 * 2-D "अंदर fit" relation पर O(n^2) DP से जाँचा गया।
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "rnd.h"

typedef struct { int w, h; } Env;
static int cmp(const void *a, const void *b) { const Env *x = a, *y = b; return x->w != y->w ? x->w - y->w : y->h - x->h; }

int max_envelopes(Env *e, int n)
{
    qsort(e, n, sizeof(Env), cmp);
    int tails[5000], len = 0;
    for (int i = 0; i < n; i++) {
        int lo = 0, hi = len;
        while (lo < hi) { int mid = (lo + hi) / 2; if (tails[mid] < e[i].h) lo = mid + 1; else hi = mid; }
        tails[lo] = e[i].h;
        if (lo == len) len++;
    }
    return len;
}

static int cmpw(const void *a, const void *b) { const Env *x = a, *y = b; return x->w != y->w ? x->w - y->w : x->h - y->h; }

int main(void)
{
    Env a[] = {{5, 4}, {6, 4}, {6, 7}, {2, 3}};
    assert(max_envelopes(a, 4) == 3);
    Env e[400], f[400];
    for (int it = 0; it < 500; it++) {
        int n = rnd(1, 300);
        for (int i = 0; i < n; i++) { e[i].w = rnd(1, 30); e[i].h = rnd(1, 30); f[i] = e[i]; }
        qsort(f, n, sizeof(Env), cmpw);
        int dp[400], best = 0;
        for (int i = 0; i < n; i++) {
            dp[i] = 1;
            for (int j = 0; j < i; j++) if (f[j].w < f[i].w && f[j].h < f[i].h && dp[j] + 1 > dp[i]) dp[i] = dp[j] + 1;
            if (dp[i] > best) best = dp[i];
        }
        assert(max_envelopes(e, n) == best);
    }
    printf("p17 OK\n");
    return 0;
}
