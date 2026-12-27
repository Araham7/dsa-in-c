/*
 * 04_linear_vs_binary_search.c
 * ----------------------------
 * Topic : O(n) vs O(log n). Hum worst case ke COMPARISONS ginte hain
 *         (aisi key dhoondhna jo maujood nahi).
 *
 * Binary search (sirf sorted array): beech mein dekho; wo aadha phenk do
 * jismein key nahi ho sakti. Size n -> n/2 -> n/4 -> ... -> 1 hota hai, to lagbhag
 * log2(n) + 1 steps. Phase 5 ise poori detail mein samjhata hai.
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
        int mid = lo + (hi - lo) / 2;   /* (lo + hi) overflow se bachata hai */
        cmp_count++;
        if (a[mid] == key) return mid;
        if (a[mid] < key) lo = mid + 1; /* key right half mein hai */
        else              hi = mid - 1; /* key left half mein hai  */
    }
    return -1;
}

int main(void)
{
    int max_n = 1 << 20;                       /* lagbhag das lakh */
    int *a = malloc(max_n * sizeof *a);
    if (!a) return 1;
    for (int i = 0; i < max_n; i++) a[i] = 2 * i;   /* sorted, even numbers */

    printf("%10s %16s %16s %10s\n", "n", "linear cmps", "binary cmps", "log2(n)");
    for (int n = 16; n <= max_n; n *= 4) {
        long long lin, bin;
        cmp_count = 0; linear_search(a, n, -1); lin = cmp_count;   /* -1 gayab hai */
        cmp_count = 0; binary_search(a, n, -1); bin = cmp_count;
        printf("%10d %16lld %16lld %10.0f\n", n, lin, bin, log2(n));
    }
    free(a);
    return 0;
}
