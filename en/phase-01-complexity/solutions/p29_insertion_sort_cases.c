/* Problem 29: Count comparisons of insertion sort for the best, worst and a
 *             random input of size n.
 *   best  (already sorted) : n - 1 comparisons        -> O(n)
 *   worst (reverse sorted) : n(n-1)/2 comparisons     -> O(n^2)
 *   random                 : about n^2/4              -> O(n^2) on average
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

static long long cmps;

void insertion_sort(int *a, int n)
{
    for (int i = 1; i < n; i++) {
        int key = a[i], j = i - 1;
        while (j >= 0) {
            cmps++;                          /* one comparison a[j] > key */
            if (a[j] <= key) break;
            a[j + 1] = a[j];
            j--;
        }
        a[j + 1] = key;
    }
}

int main(void)
{
    enum { N = 2000 };
    static int a[N];

    for (int i = 0; i < N; i++) a[i] = i;              /* sorted */
    cmps = 0; insertion_sort(a, N);
    assert(cmps == N - 1);
    printf("best    : %lld\n", cmps);

    for (int i = 0; i < N; i++) a[i] = N - i;          /* reverse */
    cmps = 0; insertion_sort(a, N);
    assert(cmps == (long long)N * (N - 1) / 2);
    printf("worst   : %lld\n", cmps);

    srand(1);
    for (int i = 0; i < N; i++) a[i] = rand();
    cmps = 0; insertion_sort(a, N);
    double ratio = cmps / ((double)N * N / 4);
    printf("random  : %lld  (%.3f x n^2/4)\n", cmps, ratio);
    assert(ratio > 0.9 && ratio < 1.1);
    for (int i = 1; i < N; i++) assert(a[i - 1] <= a[i]);
    printf("p29 OK\n");
    return 0;
}
