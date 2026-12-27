/* Problem 04: Children stand in a line with ratings. Each gets at least 1 candy,
 *             and a child with a HIGHER rating than a NEIGHBOUR gets MORE candy
 *             than that neighbour. Minimum total candies?
 *   [1, 0, 2] -> 5 (2, 1, 2);   [1, 2, 2] -> 4 (1, 2, 1)
 * Two greedy passes:
 *   left to right:  if r[i] > r[i-1], c[i] = c[i-1] + 1   (satisfies left neighbours)
 *   right to left:  if r[i] > r[i+1], c[i] = max(c[i], c[i+1] + 1)
 * Checked against the "longest decreasing run on each side" definition:
 *   c[i] = 1 + max(increasing run ending at i from the left, from the right).
 */
#include <stdio.h>
#include <assert.h>
#include "rnd.h"

long long candy(const int *r, int n, int *c)
{
    for (int i = 0; i < n; i++) c[i] = 1;
    for (int i = 1; i < n; i++) if (r[i] > r[i - 1]) c[i] = c[i - 1] + 1;
    for (int i = n - 2; i >= 0; i--) if (r[i] > r[i + 1] && c[i] < c[i + 1] + 1) c[i] = c[i + 1] + 1;
    long long s = 0;
    for (int i = 0; i < n; i++) s += c[i];
    return s;
}

int main(void)
{
    int a[] = {1, 0, 2}, b[] = {1, 2, 2}, c[200];
    assert(candy(a, 3, c) == 5 && candy(b, 3, c) == 4);
    int r[200];
    for (int it = 0; it < 3000; it++) {
        int n = rnd(1, 150);
        for (int i = 0; i < n; i++) r[i] = rnd(0, 8);
        long long want = 0;
        for (int i = 0; i < n; i++) {
            int left = 0, right = 0;
            for (int j = i; j > 0 && r[j] > r[j - 1]; j--) left++;
            for (int j = i; j + 1 < n && r[j] > r[j + 1]; j++) right++;
            want += 1 + (left > right ? left : right);
        }
        assert(candy(r, n, c) == want);
        for (int i = 0; i < n; i++) {                  /* and the rules hold */
            assert(c[i] >= 1);
            if (i && r[i] > r[i - 1]) assert(c[i] > c[i - 1]);
            if (i + 1 < n && r[i] > r[i + 1]) assert(c[i] > c[i + 1]);
        }
    }
    printf("p04 OK\n");
    return 0;
}
