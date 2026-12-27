/* সমস্যা 20: একটি "k-sorted" অ্যারে: প্রতিটি উপাদান তার sorted অবস্থান থেকে সর্বোচ্চ k
 *             ঘর দূরে। এটি sort করো।
 * Insertion sort প্রতিটি উপাদান সর্বোচ্চ k ধাপ সরায় -> O(n k), যা
 * k ছোট হলে O(n log n)-কে হারায়। (আকার k+1-এর heap দেয় O(n log k) - Phase 9।)
 * আমরা window-এর ভেতরে shuffle করে k-sorted অ্যারে বানাই আর shift গণনা যাচাই করি।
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
        for (int start = 0; start < N; start += k + 1)          /* k+1-এর ব্লকের ভেতরে shuffle */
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
