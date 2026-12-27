/*
 * 04_linear_vs_binary_search.c
 * ----------------------------
 * Topic : O(n) vs O(log n). We count COMPARISONS for the worst case
 *         (searching a key that is not present).
 *
 * Binary search (sorted array only): look at the middle; throw away the half
 * that cannot contain the key. Size goes n -> n/2 -> n/4 -> ... -> 1, so about
 * log2(n) + 1 steps. Phase 5 covers it in full detail.
 */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

static long long cmp_count;

int linear_search(const int *a, int n, int key)
{
    for (int i = 0; i < n; i++) {
        cmp_count++;
        if (a[i] == key) return i;
    }
    return -1;
}

int binary_search(const int *a, int n, int key)
{
    int lo = 0, hi = n - 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;   /* avoids (lo + hi) overflow */
        cmp_count++;
        if (a[mid] == key) return mid;
        if (a[mid] < key) lo = mid + 1; /* key is in the right half */
        else              hi = mid - 1; /* key is in the left half  */
    }
    return -1;
}

int main(void)
{
    int max_n = 1 << 20;                       /* about one million */
    int *a = malloc(max_n * sizeof *a);
    if (!a) return 1;
    for (int i = 0; i < max_n; i++) a[i] = 2 * i;   /* sorted, even numbers */

    printf("%10s %16s %16s %10s\n", "n", "linear cmps", "binary cmps", "log2(n)");
    for (int n = 16; n <= max_n; n *= 4) {
        long long lin, bin;
        cmp_count = 0; linear_search(a, n, -1); lin = cmp_count;   /* -1 absent */
        cmp_count = 0; binary_search(a, n, -1); bin = cmp_count;
        printf("%10d %16lld %16lld %10.0f\n", n, lin, bin, log2(n));
    }
    free(a);
    return 0;
}
