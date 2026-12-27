/* Problem 16: Size k ki har window ke liye, PEHLA negative number print karo
 *             (na ho to 0).
 *   [12,-1,-7,8,-15,30,16,28], k = 3 -> -1 -1 -7 -15 -15 0
 * Negatives ke indices queue mein rakho (array + head pointer).
 * Window se bahar khiske indices hatao; aage wala jawab hai. O(n)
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
            while (head < tail && q[head] <= i - k) head++;   /* window se bahar */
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
