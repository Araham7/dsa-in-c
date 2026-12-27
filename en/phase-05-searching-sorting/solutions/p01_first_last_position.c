/* Problem 01: First and last position of key in a sorted array ([-1,-1] if absent).
 *   [5,7,7,8,8,10], 8 -> [3,4]
 * Two boundary searches: first index with a[i] >= key, and first with a[i] > key.
 * O(log n). Verified against a linear scan on random sorted arrays.
 */
#include <stdio.h>
#include <assert.h>
#include "sort_check.h"

static int bound(const int *a, int n, int key, int strict)   /* strict=0: >= key, strict=1: > key */
{
    int lo = 0, hi = n;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (strict ? a[mid] <= key : a[mid] < key) lo = mid + 1;
        else hi = mid;
    }
    return lo;
}

void search_range(const int *a, int n, int key, int *first, int *last)
{
    int l = bound(a, n, key, 0);
    if (l == n || a[l] != key) { *first = *last = -1; return; }
    *first = l;
    *last = bound(a, n, key, 1) - 1;
}

int main(void)
{
    int a[] = {5, 7, 7, 8, 8, 10}, f, l;
    search_range(a, 6, 8, &f, &l); assert(f == 3 && l == 4);
    search_range(a, 6, 6, &f, &l); assert(f == -1 && l == -1);
    int r[300];
    for (int t = 0; t < 500; t++) {
        int n = sc_rand(0, 300);
        for (int i = 0; i < n; i++) r[i] = sc_rand(0, 40);
        qsort(r, n, sizeof(int), sc_cmp);
        int key = sc_rand(-1, 41), wf = -1, wl = -1;
        for (int i = 0; i < n; i++) if (r[i] == key) { if (wf < 0) wf = i; wl = i; }
        search_range(r, n, key, &f, &l);
        assert(f == wf && l == wl);
    }
    printf("p01 OK\n");
    return 0;
}
