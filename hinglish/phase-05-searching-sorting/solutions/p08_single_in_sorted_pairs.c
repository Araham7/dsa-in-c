/* Problem 08: Sorted array jismein har value theek DO baar aati hai ek ko chhodkar.
 *             Akela wala O(log n) mein dhoondho (XOR O(n) hoga).
 *   [1,1,2,3,3,4,4,8,8] -> 2
 * Akele element se pehle, jodiyan EVEN indices par shuru hoti hain (a[2k] == a[2k+1]).
 * Uske baad, jodiyan odd indices par shuru hoti hain. Jahan ye toot-ta hai uske liye binary search:
 *   mid even banao; agar a[mid] == a[mid+1], akela right mein hai (lo = mid + 2)
 *   warna woh mid par ya left mein hai (hi = mid).
 */
#include <stdio.h>
#include <assert.h>
#include "sort_check.h"

int single(const int *a, int n)
{
    int lo = 0, hi = n - 1;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (mid % 2 == 1) mid--;                 /* jodi even index par shuru honi chahiye */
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
