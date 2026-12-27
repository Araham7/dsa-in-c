/*
 * 06_other_searches.c
 * -------------------
 * Topic : Doosre search algorithms aur woh kab maayne rakhte hain.
 *
 * 1. Exponential (galloping) search: ANJAAN ya bahut bade size ka sorted data.
 *    1, 2, 4, 8 ... check karo jab tak a[bound] >= key, phir
 *    [bound/2, bound] mein binary search.  O(log i) jahan i key ki position hai.
 * 2. Interpolation search: value se position ka ANDAAZA, jaise "water" ke liye
 *    dictionary 'w' ke paas kholna.  Ek samaan faile data par O(log log n),
 *    worst case O(n).
 * 3. Jump search: sqrt(n) steps kood, phir peeche scan.  O(sqrt n).
 * 4. Ternary search: UNIMODAL function (upar jaata, phir neeche) ka maximum.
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
        /* value ke anupaat mein position ka andaaza */
        int pos = lo + (int)((double)(key - a[lo]) * (hi - lo) / (a[hi] - a[lo]));
        if (a[pos] == key) return pos;
        if (a[pos] < key) lo = pos + 1; else hi = pos - 1;
    }
    return -1;
}

int jump_search(const int *a, int n, int key)
{
    int step = (int)sqrt(n), prev = 0, cur = step;
    while (cur < n && a[cur - 1] < key) { prev = cur; cur += step; probes++; }   /* kood */
    for (int i = prev; i < cur && i < n; i++) { probes++; if (a[i] == key) return i; }   /* chalo */
    return -1;
}

/* unimodal f ke liye [lo, hi] par f ka maximum, har step ek tihaai ghatakar */
double ternary_max(double (*f)(double), double lo, double hi)
{
    for (int it = 0; it < 200; it++) {
        double m1 = lo + (hi - lo) / 3, m2 = hi - (hi - lo) / 3;
        if (f(m1) < f(m2)) lo = m1;   /* maximum [lo, m1] mein nahi */
        else hi = m2;                 /* maximum [m2, hi] mein nahi */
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
