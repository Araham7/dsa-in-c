/* Problem 33: Generate all subsets of an array of n distinct ints (n <= 20)
 *             using bitmasks. Also: count subsets whose sum is divisible by k.
 *   [1,2,3] -> [] [1] [2] [1,2] [3] [1,3] [2,3] [1,2,3]
 * O(2^n * n)
 */
#include <stdio.h>
#include <assert.h>

int main(void)
{
    int a[] = {1, 2, 3};
    int n = 3;
    printf("subsets: ");
    for (int mask = 0; mask < (1 << n); mask++) {
        printf("[");
        int first = 1;
        for (int i = 0; i < n; i++)
            if (mask & (1 << i)) { printf(first ? "%d" : ",%d", a[i]); first = 0; }
        printf("] ");
    }
    printf("\n");

    /* subsets of {1..15} with sum divisible by 5 */
    int v[15], m = 15, k = 5, good = 0;
    for (int i = 0; i < m; i++) v[i] = i + 1;
    for (int mask = 0; mask < (1 << m); mask++) {
        int s = 0;
        for (int i = 0; i < m; i++) if (mask >> i & 1) s += v[i];
        if (s % k == 0) good++;
    }
    printf("subsets of 1..15 with sum %% 5 == 0: %d\n", good);
    assert(good == 6560);
    printf("p33 OK\n");
    return 0;
}
