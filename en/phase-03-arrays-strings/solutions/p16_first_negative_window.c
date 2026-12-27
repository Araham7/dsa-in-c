/* Problem 16: For every window of size k, print the FIRST negative number
 *             (0 if there is none).
 *   [12,-1,-7,8,-15,30,16,28], k = 3 -> -1 -1 -7 -15 -15 0
 * Keep the indices of negatives in a queue (array + head pointer).
 * Drop indices that slid out of the window; the front is the answer. O(n)
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "common_rand.h"

void first_negatives(const int *a, int n, int k, int *out)
{
    int *q = malloc(n * sizeof *q), head = 0, tail = 0;
    if (!q) return;
    for (int i = 0; i < n; i++) {
        if (a[i] < 0) q[tail++] = i;
        if (i >= k - 1) {
            while (head < tail && q[head] <= i - k) head++;   /* out of window */
            out[i - k + 1] = (head < tail) ? a[q[head]] : 0;
        }
    }
    free(q);
}

int main(void)
{
    int a[] = {12, -1, -7, 8, -15, 30, 16, 28}, o[300];
    first_negatives(a, 8, 3, o);
    int e[] = {-1, -1, -7, -15, -15, 0};
    for (int i = 0; i < 6; i++) assert(o[i] == e[i]);
    int r[300];
    for (int t = 0; t < 300; t++) {
        int n = rnd_range(1, 300), k = rnd_range(1, n);
        for (int i = 0; i < n; i++) r[i] = rnd_range(-5, 20);
        first_negatives(r, n, k, o);
        for (int s = 0; s + k <= n; s++) {
            int want = 0;
            for (int j = s; j < s + k; j++) if (r[j] < 0) { want = r[j]; break; }
            assert(o[s] == want);
        }
    }
    printf("p16 OK\n");
    return 0;
}
