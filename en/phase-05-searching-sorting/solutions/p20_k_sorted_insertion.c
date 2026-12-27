/* Problem 20: A "k-sorted" array: every element is at most k positions away from
 *             its sorted position. Sort it.
 * Insertion sort moves each element at most k steps -> O(n k), which beats
 * O(n log n) when k is small. (A heap of size k+1 gives O(n log k) - Phase 9.)
 * We generate k-sorted arrays by shuffling within windows and check the shift count.
 */
#include <stdio.h>
#include <assert.h>
#include "sort_check.h"

long long insertion(int *a, int n)
{
    long long moves = 0;
    for (int i = 1; i < n; i++) {
        int key = a[i], j = i - 1;
        while (j >= 0 && a[j] > key) { a[j + 1] = a[j]; j--; moves++; }
        a[j + 1] = key;
    }
    return moves;
}

int main(void)
{
    enum { N = 5000 };
    static int a[N], b[N];
    for (int k = 1; k <= 20; k += 4) {
        for (int i = 0; i < N; i++) a[i] = i;
        for (int start = 0; start < N; start += k + 1)          /* shuffle inside blocks of k+1 */
            for (int i = start; i < start + k && i + 1 < N; i++) {
                int j = i + sc_rand(0, (start + k < N - 1 ? start + k : N - 1) - i);
                int t = a[i]; a[i] = a[j]; a[j] = t;
            }
        for (int i = 0; i < N; i++) { assert(a[i] - i <= k && i - a[i] <= k); b[i] = a[i]; }
        long long mv = insertion(b, N);
        assert(sc_same_as_qsort(a, b, N));
        assert(mv <= (long long)N * k);
        printf("k=%2d: %lld shifts (bound n*k = %d)\n", k, mv, N * k);
    }
    printf("p20 OK\n");
    return 0;
}
