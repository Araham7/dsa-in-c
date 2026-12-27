/* Problem 36: "Important reverse pairs" gino: i < j aur a[i] > 2 * a[j].
 *   [1,3,2,3,1] -> 2,   [2,4,3,5,1] -> 3
 * Phir se merge sort. Do SORTED aadhe merge karne se pehle, two pointers se gino:
 *   left aadhe mein har i ke liye, right aadhe mein j badhao jab tak
 *   a[i] > 2 * a[j]; phir (j - mid) right elements a[i] ke saath jodi banate hain.
 *   Kyunki dono aadhe sorted hain, j kabhi peeche nahi jaata -> har level par O(n).
 * 2 * a[j] ke liye long long use karo (overflow!).  Kul O(n log n).
 */
#include <stdio.h>
#include <assert.h>
#include "sort_check.h"

static long long sort_count(int *a, int *t, int lo, int hi)
{
    if (hi - lo < 2) return 0;
    int mid = lo + (hi - lo) / 2;
    long long c = sort_count(a, t, lo, mid) + sort_count(a, t, mid, hi);
    for (int i = lo, j = mid; i < mid; i++) {
        while (j < hi && (long long)a[i] > 2LL * a[j]) j++;
        c += j - mid;
    }
    int i = lo, j = mid, k = lo;                       /* saadhaaran merge */
    while (i < mid && j < hi) t[k++] = a[i] <= a[j] ? a[i++] : a[j++];
    while (i < mid) t[k++] = a[i++];
    while (j < hi) t[k++] = a[j++];
    memcpy(a + lo, t + lo, (hi - lo) * sizeof *a);
    return c;
}

long long reverse_pairs(int *a, int n)
{
    int *t = malloc((n + 1) * sizeof *t);
    if (!t) return -1;
    long long c = sort_count(a, t, 0, n);
    free(t);
    return c;
}

int main(void)
{
    int a[] = {1, 3, 2, 3, 1}, b[] = {2, 4, 3, 5, 1};
    assert(reverse_pairs(a, 5) == 2 && reverse_pairs(b, 5) == 3);
    int big[] = {2147483647, 2147483647, -2147483647 - 1, -2147483647 - 1};
    /* jodiyan: har MAX har MIN ke saath (4), aur MIN > 2*MIN bhi kyunki 2*MIN aur bhi negative hai (1) */
    assert(reverse_pairs(big, 4) == 5);               /* long long arithmetic chahiye */
    int r[300];
    for (int t = 0; t < 300; t++) {
        int n = sc_rand(0, 300);
        long long want = 0;
        for (int i = 0; i < n; i++) r[i] = sc_rand(-50, 50);
        for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) want += (long long)r[i] > 2LL * r[j];
        assert(reverse_pairs(r, n) == want);
    }
    printf("p36 OK\n");
    return 0;
}
