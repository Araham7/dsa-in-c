/* sort_check.h - sorting উদাহরণের ভাগ করা ছোট সহায়ক:
 * একটি নির্ধারণমূলক random generator, একটি is_sorted যাচাই, আর একটি
 * "same multiset" যাচাই (sorted আউটপুট ইনপুটের বিন্যাস হতে হবে)।
 */
#ifndef SORT_CHECK_H
#define SORT_CHECK_H
#include <stdlib.h>
#include <string.h>

static unsigned long long sc_state = 0x9E3779B97F4A7C15ULL;
static inline int sc_rand(int lo, int hi)
{
    sc_state ^= sc_state << 13; sc_state ^= sc_state >> 7; sc_state ^= sc_state << 17;
    return lo + (int)((sc_state >> 33) % (unsigned long long)(hi - lo + 1));
}
static inline int sc_is_sorted(const int *a, int n)
{
    for (int i = 1; i < n; i++) if (a[i - 1] > a[i]) return 0;
    return 1;
}
static int sc_cmp(const void *x, const void *y) { int a = *(const int *)x, b = *(const int *)y; return (a > b) - (a < b); }
/* 1 যদি 'sorted' ঠিক 'original'-এর sorted সংস্করণ */
static inline int sc_same_as_qsort(const int *original, const int *sorted, int n)
{
    int *ref = malloc((n ? n : 1) * sizeof *ref);
    if (!ref) return 0;
    memcpy(ref, original, n * sizeof *ref);
    qsort(ref, n, sizeof *ref, sc_cmp);
    int ok = memcmp(ref, sorted, n * sizeof *ref) == 0;
    free(ref);
    return ok;
}
#endif
