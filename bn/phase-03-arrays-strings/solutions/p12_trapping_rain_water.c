/* সমস্যা 12: বৃষ্টির জল আটকানো। উচ্চতা h[i], প্রস্থ 1-এর বার।
 *   বার i-এর ওপর জল = min(বাঁয়ের সর্বোচ্চ উচ্চতা, ডানের সর্বোচ্চ উচ্চতা) - h[i]
 *   [0,1,0,2,1,0,1,3,2,1,2,1] -> 6
 * (a) prefix max অ্যারে:  O(n) সময়, O(n) জায়গা
 * (b) two pointers:       O(n) সময়, O(1) জায়গা
 *     left_max, right_max রাখো। left_max < right_max হলে l-এ জল
 *     left_max ঠিক করে (ডান দিকে অন্তত সমান উঁচু কিছু আছে) -> l process করো।
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "common_rand.h"

long long trap_arrays(const int *h, int n)
{
    int *L = malloc(n * sizeof *L), *R = malloc(n * sizeof *R);
    if (!L || !R) { free(L); free(R); return -1; }
    for (int i = 0; i < n; i++) L[i] = (i ? (L[i - 1] > h[i] ? L[i - 1] : h[i]) : h[i]);
    for (int i = n - 1; i >= 0; i--) R[i] = (i < n - 1 ? (R[i + 1] > h[i] ? R[i + 1] : h[i]) : h[i]);
    long long w = 0;
    for (int i = 0; i < n; i++) w += (L[i] < R[i] ? L[i] : R[i]) - h[i];
    free(L); free(R);
    return w;
}

long long trap_two_pointers(const int *h, int n)
{
    int l = 0, r = n - 1, lmax = 0, rmax = 0;
    long long w = 0;
    while (l <= r) {
        if (lmax <= rmax) {                    /* বাম দিক bottleneck */
            if (h[l] > lmax) lmax = h[l]; else w += lmax - h[l];
            l++;
        } else {
            if (h[r] > rmax) rmax = h[r]; else w += rmax - h[r];
            r--;
        }
    }
    return w;
}

int main(void)
{
    int h[] = {0, 1, 0, 2, 1, 0, 1, 3, 2, 1, 2, 1};
    assert(trap_arrays(h, 12) == 6 && trap_two_pointers(h, 12) == 6);
    int g[] = {4, 2, 0, 3, 2, 5};
    assert(trap_two_pointers(g, 6) == 9);
    int r[300];
    for (int t = 0; t < 500; t++) {
        int n = rnd_range(1, 300);
        for (int i = 0; i < n; i++) r[i] = rnd_range(0, 20);
        assert(trap_arrays(r, n) == trap_two_pointers(r, n));
    }
    printf("p12 OK\n");
    return 0;
}
