/*
 * 03_lower_upper_bound.c
 * ----------------------
 * বিষয় : দুটি সবচেয়ে কাজের binary search। এগুলো কখনো "আগে থামে না";
 *         এরা একটি সীমানা খোঁজে।
 *
 *   lower_bound(key) = a[i] >= key এমন প্রথম index i   (না থাকলে n)
 *   upper_bound(key) = a[i] >  key এমন প্রথম index i   (না থাকলে n)
 *
 *   a = [1 2 2 2 5 7], key = 2
 *        0 1 2 3 4 5
 *   lower_bound = 1, upper_bound = 4
 *   প্রথম উপস্থিতি = 1, শেষ উপস্থিতি = upper - 1 = 3, গণনা = upper - lower = 3
 *
 * Half-open পরিসর [lo, hi): উত্তর সবসময় এর ভেতরে; lo < hi পর্যন্ত লুপ।
 */

#include <stdio.h>
#include <assert.h>
#include <stdlib.h>

int lower_bound(const int *a, int n, int key)
{
    int lo = 0, hi = n;                  /* উত্তর [lo, hi]-এ ... hi = n মানে "কোনোটিই নয়" */
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (a[mid] < key) lo = mid + 1;  /* mid খুব ছোট: উত্তর তার পরে */
        else              hi = mid;      /* mid উত্তর হতে পারে: রেখে দাও */
    }
    return lo;
}

int upper_bound(const int *a, int n, int key)
{
    int lo = 0, hi = n;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (a[mid] <= key) lo = mid + 1; /* একমাত্র পার্থক্য: <-এর বদলে <= */
        else               hi = mid;
    }
    return lo;
}

int main(void)
{
    int a[] = {1, 2, 2, 2, 5, 7};
    int lb = lower_bound(a, 6, 2), ub = upper_bound(a, 6, 2);
    printf("key 2: lower=%d upper=%d first=%d last=%d count=%d\n", lb, ub, lb, ub - 1, ub - lb);
    assert(lb == 1 && ub == 4);
    assert(lower_bound(a, 6, 3) == 4 && upper_bound(a, 6, 3) == 4);   /* নেই: গণনা 0 */
    assert(lower_bound(a, 6, 0) == 0 && lower_bound(a, 6, 9) == 6);   /* যেকোনো প্রান্তের বাইরে */

    /* brute force যাচাই */
    int b[200];
    unsigned s = 7;
    for (int i = 0; i < 200; i++) { s = s * 1103515245u + 12345u; b[i] = (int)(s >> 20) % 30; }
    for (int i = 1; i < 200; i++) for (int j = i; j > 0 && b[j - 1] > b[j]; j--) { int t = b[j]; b[j] = b[j - 1]; b[j - 1] = t; }
    for (int key = -2; key < 33; key++) {
        int l = 0; while (l < 200 && b[l] < key) l++;
        int u = 0; while (u < 200 && b[u] <= key) u++;
        assert(lower_bound(b, 200, key) == l && upper_bound(b, 200, key) == u);
    }
    return 0;
}
