/* Problem 22: Count inversions in O(n log n) with merge sort, for n = 10^5
 *             (brute force would need 5 * 10^9 comparisons).
 * Verified against brute force on small random arrays; the big case is checked
 * against the formula for a reversed array.
 */
#include <stdio.h>
#include <assert.h>
#include "sort_check.h"

static long long merge_count(int *a, int *t, int lo, int hi)
{
    if (hi - lo < 2) return 0;
    int mid = lo + (hi - lo) / 2;
    long long c = merge_count(a, t, lo, mid) + merge_count(a, t, mid, hi);
    int i = lo, j = mid, k = lo;
    while (i < mid && j < hi) {
        if (a[i] <= a[j]) t[k++] = a[i++];
        else { t[k++] = a[j++]; c += mid - i; }
    }
    while (i < mid) t[k++] = a[i++];
    while (j < hi) t[k++] = a[j++];
    memcpy(a + lo, t + lo, (hi - lo) * sizeof *a);
    return c;
}

long long inversions(int *a, int n)
{
    int *t = malloc((n + 1) * sizeof *t);
    if (!t) return -1;
    long long c = merge_count(a, t, 0, n);
    free(t);
    return c;
}

int main(void)
{
    int b[300];
    for (int t = 0; t < 300; t++) {
        int n = sc_rand(0, 300);
        long long brute = 0;
        for (int i = 0; i < n; i++) b[i] = sc_rand(0, 20);
        for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) brute += b[i] > b[j];
        assert(inversions(b, n) == brute);
    }
    int n = 100000;
    int *a = malloc(n * sizeof *a);
    if (!a) return 1;
    for (int i = 0; i < n; i++) a[i] = n - i;
    assert(inversions(a, n) == (long long)n * (n - 1) / 2);
    free(a);
    printf("p22 OK\n");
    return 0;
}
