/* Problem 12: Baarish ka paani rokna. Height h[i], chaudaai 1 ke bars.
 *   bar i ke upar paani = min(uske left ki max height, uske right ki max height) - h[i]
 *   [0,1,0,2,1,0,1,3,2,1,2,1] -> 6
 * (a) prefix max arrays:  O(n) time, O(n) space
 * (b) two pointers:       O(n) time, O(1) space
 *     left_max, right_max rakho. Agar left_max < right_max, to l par paani
 *     left_max tay karta hai (right side mein kam se kam utna lamba kuch hai) -> l process karo.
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
        if (lmax <= rmax) {                    /* left side bottleneck hai */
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
