/*
 * 18_sliding_window_max.c
 * -----------------------
 * Topic : Maximum of every window of size k in O(n) with a MONOTONIC DEQUE.
 *
 * Keep indices in a deque so their VALUES are decreasing from front to back.
 *   - before pushing i, pop from the back every index with a[back] <= a[i]
 *     (they can never be a maximum again: i is newer AND at least as big)
 *   - pop from the front if it has left the window (index <= i - k)
 *   - the front is the maximum of the current window
 * Every index is pushed once and popped at most once -> O(n).
 *
 *   a = [1 3 -1 -3 5 3 6 7], k = 3  ->  3 3 5 5 6 7
 * (Here the deque is a plain array with head/tail indices; Phase 7 builds a real one.)
 */

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

int *window_max(const int *a, int n, int k)    /* returns n-k+1 values (caller frees) */
{
    int *dq = malloc(n * sizeof *dq), *res = malloc((n - k + 1) * sizeof *res);
    if (!dq || !res) { free(dq); free(res); return NULL; }
    int head = 0, tail = 0;                     /* deque = dq[head .. tail-1] */
    for (int i = 0; i < n; i++) {
        while (tail > head && a[dq[tail - 1]] <= a[i]) tail--;   /* drop smaller from back */
        dq[tail++] = i;
        if (dq[head] <= i - k) head++;          /* front fell out of the window */
        if (i >= k - 1) res[i - k + 1] = a[dq[head]];
    }
    free(dq);
    return res;
}

int main(void)
{
    int a[] = {1, 3, -1, -3, 5, 3, 6, 7};
    int *r = window_max(a, 8, 3);
    if (!r) return 1;
    printf("window maxima: ");
    for (int i = 0; i < 6; i++) printf("%d ", r[i]);
    printf("\n");
    int e[] = {3, 3, 5, 5, 6, 7};
    for (int i = 0; i < 6; i++) assert(r[i] == e[i]);
    free(r);

    /* brute-force cross check on pseudo-random data */
    int b[200];
    unsigned s = 12345;
    for (int i = 0; i < 200; i++) { s = s * 1103515245u + 12345u; b[i] = (int)(s >> 16) % 1000; }
    for (int k = 1; k <= 30; k++) {
        int *w = window_max(b, 200, k);
        if (!w) return 1;
        for (int i = 0; i + k <= 200; i++) {
            int mx = b[i];
            for (int j = i; j < i + k; j++) if (b[j] > mx) mx = b[j];
            assert(w[i] == mx);
        }
        free(w);
    }
    return 0;
}
