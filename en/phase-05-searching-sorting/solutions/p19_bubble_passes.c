/* Problem 19: Bubble sort with early exit. Return the number of PASSES used.
 *   Facts to verify:
 *   - sorted input   -> 1 pass (no swaps, stop)
 *   - reversed input -> n - 1 passes needed, + 0 extra because the loop ends
 *   - number of swaps == number of inversions (each adjacent swap fixes exactly one)
 */
#include <stdio.h>
#include <assert.h>
#include "sort_check.h"

int bubble(int *a, int n, long long *swaps)
{
    int passes = 0;
    *swaps = 0;
    for (int end = n - 1; end > 0; end--) {
        int swapped = 0;
        passes++;
        for (int j = 0; j < end; j++)
            if (a[j] > a[j + 1]) { int t = a[j]; a[j] = a[j + 1]; a[j + 1] = t; swapped = 1; (*swaps)++; }
        if (!swapped) break;
    }
    return passes;
}

int main(void)
{
    int s[50], r[50];
    long long sw;
    for (int i = 0; i < 50; i++) { s[i] = i; r[i] = 50 - i; }
    assert(bubble(s, 50, &sw) == 1 && sw == 0);
    assert(bubble(r, 50, &sw) == 49 && sw == 49 * 50 / 2);
    int a[300], b[300];
    for (int t = 0; t < 300; t++) {
        int n = sc_rand(0, 300);
        long long inv = 0;
        for (int i = 0; i < n; i++) a[i] = b[i] = sc_rand(0, 30);
        for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) inv += a[i] > a[j];
        bubble(b, n, &sw);
        assert(sw == inv && sc_same_as_qsort(a, b, n));
    }
    printf("p19 OK\n");
    return 0;
}
