/* সমস্যা 11: দৈর্ঘ্য n-এর চারটি অ্যারে A, B, C, D। এমন tuple (i,j,k,l) গোনো যেখানে
 *             A[i] + B[j] + C[k] + D[l] == 0.
 * Meet in the middle: প্রতিটি A+B sum -> count map করো (n^2 entry), তারপর প্রতিটি
 * C+D-এর জন্য -(C+D) lookup করো।  O(n^4)-এর বদলে O(n^2)।
 */
#include <stdio.h>
#include <assert.h>
#include "hmap.h"
#include "rnd.h"

long long four_sum_count(const int *A, const int *B, const int *C, const int *D, int n)
{
    HMap *m = hm_new(n * n);
    for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) (*hm_ref(m, (long long)A[i] + B[j], 0))++;
    long long ans = 0;
    for (int k = 0; k < n; k++) for (int l = 0; l < n; l++) ans += hm_get_or(m, -((long long)C[k] + D[l]), 0);
    hm_free(m);
    return ans;
}

int main(void)
{
    int A[] = {1, 2}, B[] = {-2, -1}, C[] = {-1, 2}, D[] = {0, 2};
    assert(four_sum_count(A, B, C, D, 2) == 2);
    int a[20], b[20], c[20], d[20];
    for (int t = 0; t < 100; t++) {
        int n = rnd(0, 20);
        for (int i = 0; i < n; i++) { a[i] = rnd(-5, 5); b[i] = rnd(-5, 5); c[i] = rnd(-5, 5); d[i] = rnd(-5, 5); }
        long long want = 0;
        for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) for (int k = 0; k < n; k++) for (int l = 0; l < n; l++)
            want += a[i] + b[j] + c[k] + d[l] == 0;
        assert(four_sum_count(a, b, c, d, n) == want);
    }
    printf("p11 OK\n");
    return 0;
}
