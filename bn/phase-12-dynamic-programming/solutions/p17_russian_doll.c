/* সমস্যা 17: Russian doll envelopes। (w, h) (W, H)-এর ভেতরে ধরে যদি w < W আর h < H।
 *             একটির ভেতরে আরেকটি nested envelope-এর সর্বোচ্চ সংখ্যা?
 *   [[5,4],[6,4],[6,7],[2,3]] -> 3   (2,3) < (5,4) < (6,7)
 * কৌশল: width ASCENDING অনুযায়ী sort করো, আর সমান width-এ height DESCENDING; তারপর
 * উত্তর height-এর LIS (কঠোরভাবে ঊর্ধ্বমুখী), O(n log n)।
 * Descending tie-break একই width-এর দুটি envelope-কে দুটোই বাছা থেকে
 * আটকায় (তাদের height কমতে থাকবে, তাই একটি ঊর্ধ্বমুখী sequence-এ নয়)।
 * 2-D "ভেতরে ধরে" সম্পর্কের ওপর O(n^2) DP দিয়ে যাচাই।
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
