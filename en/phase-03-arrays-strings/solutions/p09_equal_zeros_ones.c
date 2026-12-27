/* Problem 09: Longest contiguous subarray with an equal number of 0s and 1s.
 *   [0,1,0,0,1,1,0] -> 6  ([1,0,0,1,1,0] or [0,1,0,0,1,1])
 * Approach: treat 0 as -1. Equal counts <=> subarray sum 0 <=> two EQUAL prefix sums.
 *   The prefix sum is always in [-n, n], so instead of a hash map use an array
 *   first[sum + n] = first index where that prefix sum appeared.
 *   Length = i - first[sum]. O(n) time, O(n) space.
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "common_rand.h"

int longest_balanced(const int *a, int n)
{
    int *first = malloc((2 * n + 1) * sizeof *first);
    if (!first) return -1;
    for (int i = 0; i <= 2 * n; i++) first[i] = -2;     /* -2 = not seen */
    first[n] = -1;                                       /* prefix sum 0 "at index -1" */
    int sum = 0, best = 0;
    for (int i = 0; i < n; i++) {
        sum += a[i] ? 1 : -1;
        if (first[sum + n] == -2) first[sum + n] = i;    /* keep the EARLIEST */
        else if (i - first[sum + n] > best) best = i - first[sum + n];
    }
    free(first);
    return best;
}

int main(void)
{
    int a[] = {0, 1, 0, 0, 1, 1, 0};
    assert(longest_balanced(a, 7) == 6);
    int r[200];
    for (int t = 0; t < 400; t++) {
        int n = rnd_range(1, 200), best = 0;
        for (int i = 0; i < n; i++) r[i] = rnd_range(0, 1);
        for (int l = 0; l < n; l++) { int s = 0; for (int k = l; k < n; k++) { s += r[k] ? 1 : -1; if (!s && k - l + 1 > best) best = k - l + 1; } }
        assert(longest_balanced(r, n) == best);
    }
    printf("p09 OK\n");
    return 0;
}
