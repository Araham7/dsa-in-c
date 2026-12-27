/*
 * 03_difference_array.c
 * ---------------------
 * Topic : Difference array - apply MANY "add v to a[l..r]" updates in O(1) each,
 *         then rebuild the array once in O(n). (The reverse of prefix sums.)
 *
 *   D[l] += v;  D[r+1] -= v;          mark where the increase starts and stops
 *   a[i] = D[0] + D[1] + ... + D[i]   prefix sum of D rebuilds the values
 *
 *   n = 6, updates: +2 on [1,3], +5 on [2,5]
 *   D = [0, 2, 5, 0, -2, 0, -5]      (size n+1 so r+1 never overflows)
 *   a = [0, 2, 7, 7, 5, 5]
 */

#include <stdio.h>
#include <assert.h>

int main(void)
{
    enum { N = 6 };
    long long D[N + 1] = {0};

    int ups[][3] = { {1, 3, 2}, {2, 5, 5} };       /* {l, r, v} */
    for (int k = 0; k < 2; k++) {
        D[ups[k][0]]     += ups[k][2];
        D[ups[k][1] + 1] -= ups[k][2];
    }

    long long a[N], run = 0;
    for (int i = 0; i < N; i++) { run += D[i]; a[i] = run; }
    printf("result: ");
    for (int i = 0; i < N; i++) printf("%lld ", a[i]);
    printf("\n");

    long long expect[N] = {0, 2, 7, 7, 5, 5};
    for (int i = 0; i < N; i++) assert(a[i] == expect[i]);

    /* Typical use: "how many people are on the bus at each stop?",
       "how many meetings overlap each minute?" */
    return 0;
}
