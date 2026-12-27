/* Problem 04: ALAG values ke rotated sorted array mein O(log n) mein search.
 * mid par, ek aadha sorted hai; test karo key us aadhe ki range mein hai ya nahi.
 * Random arrays ke har rotation par verify kiya.
 */
#include <stdio.h>
#include <assert.h>
#include "sort_check.h"

int search(const int *a, int n, int key)
{
    int lo = 0, hi = n - 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (a[mid] == key) return mid;
        if (a[lo] <= a[mid]) {
            if (a[lo] <= key && key < a[mid]) hi = mid - 1; else lo = mid + 1;
        } else {
            if (a[mid] < key && key <= a[hi]) lo = mid + 1; else hi = mid - 1;
        }
    }
    return -1;
}

int main(void)
{
    int base[60], r[60];
    for (int t = 0; t < 60; t++) {
        int n = sc_rand(1, 60), v = sc_rand(-50, 0);
        for (int i = 0; i < n; i++) { v += sc_rand(1, 4); base[i] = v; }   /* sakhti se badhta */
        for (int rot = 0; rot < n; rot++) {
            for (int i = 0; i < n; i++) r[i] = base[(i + rot) % n];
            for (int key = base[0] - 2; key <= base[n - 1] + 2; key++) {
                int want = -1;
                for (int i = 0; i < n; i++) if (r[i] == key) want = i;
                assert(search(r, n, key) == want);
            }
        }
    }
    printf("p04 OK\n");
    return 0;
}
