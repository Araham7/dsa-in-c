/* সমস্যা 08: Sorted অ্যারে যেখানে প্রতিটি মান ঠিক দুবার আসে একটি বাদে।
 *             একটিকে O(log n)-এ খোঁজো (XOR হবে O(n))।
 *   [1,1,2,3,3,4,4,8,8] -> 2
 * একক উপাদানের আগে জোড়া জোড় index-এ শুরু হয় (a[2k] == a[2k+1])।
 * তার পরে জোড়া বিজোড় index-এ শুরু হয়। যেখানে তা ভাঙে তার জন্য binary search:
 *   mid জোড় করো; a[mid] == a[mid+1] হলে একক ডানে (lo = mid + 2)
 *   নইলে mid-এ বা বাঁয়ে (hi = mid)।
 */
#include <stdio.h>
#include <assert.h>
#include "sort_check.h"

int single(const int *a, int n)
{
    int lo = 0, hi = n - 1;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (mid % 2 == 1) mid--;                 /* জোড়া জোড় index-এ শুরু হওয়া উচিত */
        if (a[mid] == a[mid + 1]) lo = mid + 2;
        else hi = mid;
    }
    return a[lo];
}

int main(void)
{
    int a[] = {1, 1, 2, 3, 3, 4, 4, 8, 8};
    assert(single(a, 9) == 2);
    for (int t = 0; t < 500; t++) {
        int pairs = sc_rand(0, 40), r[81], n = 0, v = 0;
        int pos = sc_rand(0, pairs), s = 0;
        for (int p = 0; p <= pairs; p++) {
            v += sc_rand(1, 3);
            if (p == pos) { r[n++] = v; s = v; }
            else { r[n++] = v; r[n++] = v; }
        }
        assert(single(r, n) == s);
    }
    printf("p08 OK\n");
    return 0;
}
