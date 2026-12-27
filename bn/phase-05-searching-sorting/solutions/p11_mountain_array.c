/* সমস্যা 11: Mountain অ্যারে (কঠোরভাবে বাড়ে তারপর কঠোরভাবে কমে)।
 *             key-এর ক্ষুদ্রতম index ফেরত দাও, বা -1।
 *   1. peak-এর জন্য binary search (a[mid] < a[mid+1] -> ডানে যাও)
 *   2. [0, peak]-এ ঊর্ধ্বমুখী binary search
 *   3. না পেলে [peak+1, n-1]-এ নিম্নমুখী binary search
 * তিনটি O(log n) খোঁজ।
 */
#include <stdio.h>
#include <assert.h>
#include "sort_check.h"

int find_in_mountain(const int *a, int n, int key)
{
    int lo = 0, hi = n - 1;
    while (lo < hi) { int m = lo + (hi - lo) / 2; if (a[m] < a[m + 1]) lo = m + 1; else hi = m; }
    int peak = lo;
    lo = 0; hi = peak;
    while (lo <= hi) {                                    /* ঊর্ধ্বমুখী অংশ */
        int m = lo + (hi - lo) / 2;
        if (a[m] == key) return m;
        if (a[m] < key) lo = m + 1; else hi = m - 1;
    }
    lo = peak + 1; hi = n - 1;
    while (lo <= hi) {                                    /* নিম্নমুখী অংশ: তুলনা উল্টানো */
        int m = lo + (hi - lo) / 2;
        if (a[m] == key) return m;
        if (a[m] > key) lo = m + 1; else hi = m - 1;
    }
    return -1;
}

int main(void)
{
    int a[] = {1, 2, 3, 4, 5, 3, 1};
    assert(find_in_mountain(a, 7, 3) == 2 && find_in_mountain(a, 7, 6) == -1);
    int r[100];
    for (int t = 0; t < 400; t++) {
        int up = sc_rand(1, 50), down = sc_rand(1, 49), v = 0, n = 0;
        for (int i = 0; i < up; i++) { v += sc_rand(1, 3); r[n++] = v; }
        for (int i = 0; i < down; i++) { v -= sc_rand(1, 3); r[n++] = v; }
        for (int key = v - 3; key <= r[up - 1] + 1; key++) {
            int want = -1;
            for (int i = 0; i < n; i++) if (r[i] == key) { want = i; break; }
            assert(find_in_mountain(r, n, key) == want);
        }
    }
    printf("p11 OK\n");
    return 0;
}
