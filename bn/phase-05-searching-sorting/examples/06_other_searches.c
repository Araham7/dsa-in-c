/*
 * 06_other_searches.c
 * -------------------
 * বিষয় : অন্যান্য search অ্যালগরিদম আর কখন সেগুলো গুরুত্বপূর্ণ।
 *
 * 1. Exponential (galloping) search: অজানা বা বিশাল আকারের sorted ডেটা।
 *    1, 2, 4, 8 ... যাচাই যতক্ষণ না a[bound] >= key, তারপর
 *    [bound/2, bound]-এ binary search।  O(log i) যেখানে i key-এর অবস্থান।
 * 2. Interpolation search: মান থেকে অবস্থান অনুমান, যেমন "water"-এর জন্য
 *    অভিধান 'w'-এর কাছে খোলা।  সমভাবে ছড়ানো ডেটায় O(log log n),
 *    সবচেয়ে খারাপ O(n)।
 * 3. Jump search: sqrt(n) ধাপ লাফাও, তারপর পেছনে স্ক্যান।  O(sqrt n)।
 * 4. Ternary search: UNIMODAL ফাংশনের (ওঠে, তারপর নামে) সর্বোচ্চ।
 */

#include <stdio.h>
#include <math.h>
#include <assert.h>

static int probes;

int binary_range(const int *a, int lo, int hi, int key)
{
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2; probes++;
        if (a[mid] == key) return mid;
        if (a[mid] < key) lo = mid + 1; else hi = mid - 1;
    }
    return -1;
}

int exponential_search(const int *a, int n, int key)
{
    if (n == 0) return -1;
    int bound = 1;
    while (bound < n && a[bound] < key) { bound *= 2; probes++; }
    return binary_range(a, bound / 2, bound < n ? bound : n - 1, key);
}

int interpolation_search(const int *a, int n, int key)
{
    int lo = 0, hi = n - 1;
    while (lo <= hi && key >= a[lo] && key <= a[hi]) {
        probes++;
        if (a[hi] == a[lo]) return a[lo] == key ? lo : -1;
        /* মানের অনুপাতে অবস্থান অনুমান */
        int pos = lo + (int)((double)(key - a[lo]) * (hi - lo) / (a[hi] - a[lo]));
        if (a[pos] == key) return pos;
        if (a[pos] < key) lo = pos + 1; else hi = pos - 1;
    }
    return -1;
}

int jump_search(const int *a, int n, int key)
{
    int step = (int)sqrt(n), prev = 0, cur = step;
    while (cur < n && a[cur - 1] < key) { prev = cur; cur += step; probes++; }   /* লাফাও */
    for (int i = prev; i < cur && i < n; i++) { probes++; if (a[i] == key) return i; }   /* হাঁটো */
    return -1;
}

/* unimodal f-এর জন্য [lo, hi]-এ f-এর সর্বোচ্চ, প্রতি ধাপে এক-তৃতীয়াংশ ছোট করে */
double ternary_max(double (*f)(double), double lo, double hi)
{
    for (int it = 0; it < 200; it++) {
        double m1 = lo + (hi - lo) / 3, m2 = hi - (hi - lo) / 3;
        if (f(m1) < f(m2)) lo = m1;   /* সর্বোচ্চ [lo, m1]-এ নেই */
        else hi = m2;                 /* সর্বোচ্চ [m2, hi]-এ নেই */
    }
    return (lo + hi) / 2;
}
static double parabola(double x) { return -(x - 3.7) * (x - 3.7) + 10; }

int main(void)
{
    enum { N = 1000000 };
    static int a[N];
    for (int i = 0; i < N; i++) a[i] = 5 * i;

    int key = 5 * 123456;
    probes = 0; assert(exponential_search(a, N, key) == 123456);   printf("exponential: %d probes\n", probes);
    probes = 0; assert(interpolation_search(a, N, key) == 123456); printf("interpolation: %d probe(s) on uniform data\n", probes);
    probes = 0; assert(jump_search(a, N, key) == 123456);          printf("jump: %d probes\n", probes);
    assert(exponential_search(a, N, 7) == -1 && interpolation_search(a, N, 7) == -1 && jump_search(a, N, 7) == -1);

    double x = ternary_max(parabola, 0, 10);
    printf("ternary search: max of -(x-3.7)^2+10 at x = %.6f\n", x);
    assert(fabs(x - 3.7) < 1e-6);
    return 0;
}
