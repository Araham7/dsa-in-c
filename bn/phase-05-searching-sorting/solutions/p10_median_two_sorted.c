/* সমস্যা 10: O(log(min(n, m)))-এ দুটি sorted অ্যারের median।
 * Binary search করো বাম অর্ধেকের জন্য ছোট অ্যারে A থেকে কতগুলো উপাদান (i) নেবে;
 * তারপর j = half - i আসে B থেকে। Split সঠিক যখন
 *     A[i-1] <= B[j]  and  B[j-1] <= A[i]
 * (বাঁয়ের সব <= ডানের সব)। অনুপস্থিত প্রতিবেশী
 * -infinity / +infinity ধরা হয়।
 * Median = max(left) যদি মোট বিজোড়, নইলে (max(left) + min(right)) / 2।
 */
#include <stdio.h>
#include <limits.h>
#include <math.h>
#include <assert.h>
#include "sort_check.h"

double median(const int *A, int n, const int *B, int m)
{
    if (n > m) return median(B, m, A, n);          /* ছোটটার ওপর binary search */
    int half = (n + m + 1) / 2, lo = 0, hi = n;
    while (lo <= hi) {
        int i = lo + (hi - lo) / 2, j = half - i;
        int Al = i ? A[i - 1] : INT_MIN, Ar = i < n ? A[i] : INT_MAX;
        int Bl = j ? B[j - 1] : INT_MIN, Br = j < m ? B[j] : INT_MAX;
        if (Al > Br) hi = i - 1;                   /* A থেকে বেশি নেওয়া হয়েছে */
        else if (Bl > Ar) lo = i + 1;              /* A থেকে কম নেওয়া হয়েছে */
        else {
            int left = Al > Bl ? Al : Bl;
            if ((n + m) % 2) return left;
            int right = Ar < Br ? Ar : Br;
            return ((double)left + right) / 2.0;
        }
    }
    return 0;                                      /* বৈধ ইনপুটে কখনো পৌঁছায় না */
}

int main(void)
{
    int a[] = {1, 3}, b[] = {2};
    assert(median(a, 2, b, 1) == 2.0);
    int c[] = {1, 2}, d[] = {3, 4};
    assert(median(c, 2, d, 2) == 2.5);
    int x[60], y[60], z[120];
    for (int t = 0; t < 1000; t++) {
        int n = sc_rand(0, 60), m = sc_rand(0, 60);
        if (n + m == 0) continue;
        for (int i = 0; i < n; i++) z[i] = x[i] = sc_rand(-100, 100);
        for (int i = 0; i < m; i++) z[n + i] = y[i] = sc_rand(-100, 100);
        qsort(x, n, sizeof(int), sc_cmp); qsort(y, m, sizeof(int), sc_cmp); qsort(z, n + m, sizeof(int), sc_cmp);
        int L = n + m;
        double want = L % 2 ? z[L / 2] : (z[L / 2 - 1] + z[L / 2]) / 2.0;
        assert(fabs(median(x, n, y, m) - want) < 1e-9);
    }
    printf("p10 OK\n");
    return 0;
}
