/* উদাহরণ 09: DIVIDE AND CONQUER - একটি সমস্যায় তিনটি ধাপ।
 *
 *   DIVIDE   অ্যারে অর্ধেকে ভাঙো
 *   CONQUER  প্রতিটি অর্ধেক recursively সমাধান করো
 *   COMBINE  সেরা subarray left half-এ, right half-এ, বা তা
 *            মাঝখান পেরোয় (left-এর best suffix + right-এর best prefix)
 * Recurrence T(n) = 2T(n/2) + O(n)  ->  O(n log n).
 * Kadane (Phase 3) এটি O(n)-এ করে - D&C সবসময় দ্রুততম নয়, কিন্তু এই
 * pattern (আর প্রতিটি অর্ধেক থেকে বাড়তি তথ্য ফেরত) segment tree
 * (Phase 9) ব্যবহার করে। একটি বুদ্ধিমান combine যা প্রতিটি অর্ধেক থেকে (sum, best prefix, best suffix,
 * best) ফেরত দেয় তা T(n) = 2T(n/2) + O(1) = O(n) দেয়।
 * দুটোই Kadane দিয়ে যাচাই।
 */
#include <stdio.h>
#include <assert.h>
#include "../solutions/rnd.h"

static long long mx(long long a, long long b) { return a > b ? a : b; }

long long dc(const int *a, int lo, int hi)             /* a[lo..hi]-এ সেরা অ-ফাঁকা subarray */
{
    if (lo == hi) return a[lo];                        /* base case */
    int mid = (lo + hi) / 2;
    long long left = dc(a, lo, mid), right = dc(a, mid + 1, hi);
    long long s = 0, best_l = a[mid], best_r = a[mid + 1];
    for (int i = mid; i >= lo; i--) { s += a[i]; best_l = mx(best_l, s); }        /* left-এর best suffix */
    s = 0;
    for (int i = mid + 1; i <= hi; i++) { s += a[i]; best_r = mx(best_r, s); }    /* right-এর best prefix */
    return mx(mx(left, right), best_l + best_r);
}

typedef struct { long long sum, pre, suf, best; } Info;
Info dc_linear(const int *a, int lo, int hi)           /* O(n): প্রতিটি অর্ধেক 4টি সংখ্যা ফেরত দেয় */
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
