/* Example 09: DIVIDE AND CONQUER - ek problem par teen kadam.
 *
 *   DIVIDE   array ko aadhe mein todo
 *   CONQUER  har aadhe ko recursively hal karo
 *   COMBINE  best subarray left half mein hai, right half mein, ya woh
 *            beech ko PAAR karta hai (left ka best suffix + right ka best prefix)
 * Recurrence T(n) = 2T(n/2) + O(n)  ->  O(n log n).
 * Kadane (Phase 3) ise O(n) mein karta hai - D&C hamesha sabse tez nahi, par yeh
 * pattern (aur har aadhe se extra jaankari return karna) woh hai jo segment trees
 * (Phase 9) use karte hain. Ek samajhdaar combine jo har aadhe se (sum, best prefix, best suffix,
 * best) return kare T(n) = 2T(n/2) + O(1) = O(n) deta hai.
 * Dono Kadane se jaanche gaye.
 */
#include <stdio.h>
#include <assert.h>
#include "../solutions/rnd.h"

static long long mx(long long a, long long b) { return a > b ? a : b; }

long long dc(const int *a, int lo, int hi)             /* a[lo..hi] mein best non-empty subarray */
{
    if (lo == hi) return a[lo];                        /* base case */
    int mid = (lo + hi) / 2;
    long long left = dc(a, lo, mid), right = dc(a, mid + 1, hi);
    long long s = 0, best_l = a[mid], best_r = a[mid + 1];
    for (int i = mid; i >= lo; i--) { s += a[i]; best_l = mx(best_l, s); }        /* left ka best suffix */
    s = 0;
    for (int i = mid + 1; i <= hi; i++) { s += a[i]; best_r = mx(best_r, s); }    /* right ka best prefix */
    return mx(mx(left, right), best_l + best_r);
}

typedef struct { long long sum, pre, suf, best; } Info;
Info dc_linear(const int *a, int lo, int hi)           /* O(n): har aadha 4 numbers return karta hai */
{
    if (lo == hi) { Info x = {a[lo], a[lo], a[lo], a[lo]}; return x; }
    int mid = (lo + hi) / 2;
    Info L = dc_linear(a, lo, mid), R = dc_linear(a, mid + 1, hi), r;
    r.sum = L.sum + R.sum;
    r.pre = mx(L.pre, L.sum + R.pre);
    r.suf = mx(R.suf, R.sum + L.suf);
    r.best = mx(mx(L.best, R.best), L.suf + R.pre);
    return r;
}

int main(void)
{
    int a[2000];
    for (int it = 0; it < 500; it++) {
        int n = rnd(1, 2000);
        for (int i = 0; i < n; i++) a[i] = rnd(-50, 50);
        long long best = a[0], cur = 0;
        for (int i = 0; i < n; i++) { cur = cur > 0 ? cur + a[i] : a[i]; if (cur > best) best = cur; }
        assert(dc(a, 0, n - 1) == best && dc_linear(a, 0, n - 1).best == best);
    }
    printf("divide-and-conquer max subarray OK\n");
    return 0;
}
