/*
 * 09_recursion_space.c
 * --------------------
 * বিষয় : রিকার্শনের স্পেস জটিলতা = কল স্ট্যাকের সর্বোচ্চ গভীরতা।
 *
 *   sum_rec(n) sum_rec(n-1)-কে ডাকে ... 0 পর্যন্ত  -> গভীরতা n      -> O(n) জায়গা
 *   binary search রিকার্শন প্রতিবার অর্ধেক করে      -> গভীরতা log n  -> O(log n) জায়গা
 *   iterative লুপ                                 -> গভীরতা 1      -> O(1) জায়গা
 *
 * প্রতিটি অপেক্ষমাণ কল নিজের স্ট্যাক ফ্রেম জীবিত রাখে, তাই গভীর রিকার্শন
 * স্ট্যাক ওভারফ্লো ঘটাতে পারে (Linux-এর ডিফল্ট স্ট্যাক ~8 MB)।
 */

#include <stdio.h>
#include <assert.h>

static int depth, max_depth;

long long sum_rec(int n)
{
    depth++;
    if (depth > max_depth) max_depth = depth;
    long long r = (n == 0) ? 0 : n + sum_rec(n - 1);
    depth--;                                     /* এই ফ্রেম সরে যায় */
    return r;
}

int bsearch_rec(const int *a, int lo, int hi, int key)
{
    depth++;
    if (depth > max_depth) max_depth = depth;
    int r;
    if (lo > hi) r = -1;
    else {
        int mid = lo + (hi - lo) / 2;
        if (a[mid] == key)     r = mid;
        else if (a[mid] < key) r = bsearch_rec(a, mid + 1, hi, key);
        else                   r = bsearch_rec(a, lo, mid - 1, key);
    }
    depth--;
    return r;
}

long long sum_iter(int n)                        /* একই উত্তর, O(1) জায়গা */
{
    long long s = 0;
    for (int i = 1; i <= n; i++) s += i;
    return s;
}

int main(void)
{
    for (int n = 10; n <= 10000; n *= 10) {
        depth = max_depth = 0;
        long long s = sum_rec(n);
        assert(s == sum_iter(n));
        printf("sum_rec(%5d): max stack depth = %5d  (O(n))\n", n, max_depth);
    }

    static int a[1 << 16];
    for (int i = 0; i < (1 << 16); i++) a[i] = i;
    for (int n = 16; n <= (1 << 16); n *= 16) {
        depth = max_depth = 0;
        bsearch_rec(a, 0, n - 1, -1);            /* অনুপস্থিত key = সবচেয়ে গভীর পথ */
        printf("bsearch_rec(n=%5d): max stack depth = %2d  (O(log n))\n", n, max_depth);
    }
    return 0;
}
