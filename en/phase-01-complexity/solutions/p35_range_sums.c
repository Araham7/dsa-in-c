/* Problem 35: Given an array of n numbers and q queries "sum of a[l..r]".
 *   (a) loop for every query          O(n * q)
 *   (b) prefix sums: P[i] = a[0]+...+a[i-1], answer = P[r+1] - P[l]
 *       build O(n), each query O(1)   -> O(n + q)
 * With n = q = 10^5: (a) ~10^10 steps (too slow), (b) ~2*10^5 steps.
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

long long range_loop(const int *a, int l, int r)
{
    long long s = 0;
    for (int i = l; i <= r; i++) s += a[i];
    return s;
}

int main(void)
{
    int n = 20000, q = 2000;
    int *a = malloc(n * sizeof *a);
    long long *P = malloc((n + 1) * sizeof *P);
    if (!a || !P) return 1;
    srand(5);
    for (int i = 0; i < n; i++) a[i] = rand() % 1000 - 500;

    P[0] = 0;                                   /* prefix sums, O(n) */
    for (int i = 0; i < n; i++) P[i + 1] = P[i] + a[i];

    for (int k = 0; k < q; k++) {
        int l = rand() % n, r = rand() % n;
        if (l > r) { int t = l; l = r; r = t; }
        assert(range_loop(a, l, r) == P[r + 1] - P[l]);   /* O(1) answer */
    }
    printf("%d queries answered both ways, all equal\np35 OK\n", q);
    free(a);
    free(P);
    return 0;
}
