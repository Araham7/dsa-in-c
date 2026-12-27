/*
 * 05_best_avg_worst.c
 * -------------------
 * Topic : Best, average and worst case of linear search, measured.
 *
 *   best    : key is at index 0          -> 1 comparison        -> O(1)
 *   worst   : key is last or missing     -> n comparisons       -> O(n)
 *   average : key equally likely anywhere-> (1+2+...+n)/n = (n+1)/2 -> O(n)
 */

#include <stdio.h>

static long long cmps;

int linear_search(const int *a, int n, int key)
{
    for (int i = 0; i < n; i++) {
        cmps++;
        if (a[i] == key) return i;
    }
    return -1;
}

int main(void)
{
    enum { N = 1000 };
    int a[N];
    for (int i = 0; i < N; i++) a[i] = i;

    cmps = 0; linear_search(a, N, 0);       printf("best    (key at front) : %lld comparisons\n", cmps);
    cmps = 0; linear_search(a, N, N - 1);   printf("worst   (key at end)   : %lld comparisons\n", cmps);
    cmps = 0; linear_search(a, N, -5);      printf("worst   (key missing)  : %lld comparisons\n", cmps);

    /* average over every possible present key */
    long long total = 0;
    for (int key = 0; key < N; key++) {
        cmps = 0;
        linear_search(a, N, key);
        total += cmps;
    }
    printf("average (all keys)     : %.1f comparisons (formula (n+1)/2 = %.1f)\n",
           (double)total / N, (N + 1) / 2.0);
    return 0;
}
