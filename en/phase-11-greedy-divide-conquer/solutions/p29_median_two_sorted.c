/* Problem 29: Median of two sorted arrays in O(log(min(m, n))).
 * Binary search a CUT in the smaller array A: take i from A and j = half - i from B
 * so the left part has half = (m+n+1)/2 elements. The cut is right when
 *     A[i-1] <= B[j]  and  B[j-1] <= A[i]
 * (everything on the left <= everything on the right). Move i by binary search.
 * Median = max(left side) (odd total) or the average of max(left) and min(right).
 * Also: the k-th smallest of two sorted arrays by discarding k/2 elements at a time.
 * Checked against merging.
 */
#include <stdio.h>
#include <limits.h>
#include <assert.h>
#include "rnd.h"

double median(const int *A, int m, const int *B, int n)
{
    if (m > n) return median(B, n, A, m);              /* binary search the smaller one */
    int half = (m + n + 1) / 2, lo = 0, hi = m;
    while (lo <= hi) {
        int i = (lo + hi) / 2, j = half - i;
        int Al = i ? A[i - 1] : INT_MIN, Ar = i < m ? A[i] : INT_MAX;
        int Bl = j ? B[j - 1] : INT_MIN, Br = j < n ? B[j] : INT_MAX;
        if (Al <= Br && Bl <= Ar) {
            int L = Al > Bl ? Al : Bl;
            if ((m + n) % 2) return L;
            int R = Ar < Br ? Ar : Br;
            return ((double)L + R) / 2;
        }
        if (Al > Br) hi = i - 1; else lo = i + 1;
    }
    return 0;                                          /* unreachable for valid input */
}

int kth(const int *A, int m, const int *B, int n, int k)   /* 1-based k */
{
    for (;;) {
        if (!m) return B[k - 1];
        if (!n) return A[k - 1];
        if (k == 1) return A[0] < B[0] ? A[0] : B[0];
        int i = k / 2 < m ? k / 2 : m, j = k / 2 < n ? k / 2 : n;
        if (A[i - 1] <= B[j - 1]) { A += i; m -= i; k -= i; }   /* A's first i can't be the k-th */
        else { B += j; n -= j; k -= j; }
    }
}

int main(void)
{
    int a[] = {1, 3}, b[] = {2}, c[] = {1, 2}, d[] = {3, 4};
    assert(median(a, 2, b, 1) == 2.0 && median(c, 2, d, 2) == 2.5);
    int A[300], B[300], M[600];
    for (int it = 0; it < 3000; it++) {
        int m = rnd(0, 200), n = rnd(m == 0 ? 1 : 0, 200), x = rnd(-50, 0), y = rnd(-50, 0);
        for (int i = 0; i < m; i++) A[i] = x += rnd(0, 5);
        for (int i = 0; i < n; i++) B[i] = y += rnd(0, 5);
        int i = 0, j = 0, k = 0;
        while (i < m || j < n) M[k++] = (j >= n || (i < m && A[i] <= B[j])) ? A[i++] : B[j++];
        double want = k % 2 ? M[k / 2] : (M[k / 2 - 1] + (double)M[k / 2]) / 2;
        assert(median(A, m, B, n) == want);
        for (int q = 1; q <= k; q += 1 + k / 7) assert(kth(A, m, B, n, q) == M[q - 1]);
    }
    printf("p29 OK\n");
    return 0;
}
