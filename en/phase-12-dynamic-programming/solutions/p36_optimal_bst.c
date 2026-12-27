/* Problem 36: OPTIMAL BINARY SEARCH TREE. Sorted keys k1 < ... < kn are searched with
 *             frequencies f[i]. Build the BST minimising sum of f[i] * depth(ki)
 *             (root depth = 1).
 * Interval DP: cost[i][j] = best tree for keys i..j
 *   cost[i][j] = (f[i] + ... + f[j]) + min over root r of cost[i][r-1] + cost[r+1][j]
 *   (choosing root r pushes every key in i..j one level deeper -> add their total frequency)
 * O(n^3). (Knuth's optimisation makes it O(n^2) by limiting the roots - a nice extension.)
 * Real life: a dictionary / symbol table where some words are looked up far more often.
 * Checked against brute force over all BST shapes (Catalan many).
 */
#include <stdio.h>
#include <assert.h>
#include "rnd.h"

#define MAXN 30
long long optimal_bst(const int *f, int n)
{
    long long cost[MAXN + 2][MAXN + 2] = {{0}}, pre[MAXN + 1] = {0};
    for (int i = 0; i < n; i++) pre[i + 1] = pre[i] + f[i];
    for (int len = 1; len <= n; len++)
        for (int i = 1; i + len - 1 <= n; i++) {
            int j = i + len - 1;
            long long best = -1;
            for (int r = i; r <= j; r++) {
                long long c = (r > i ? cost[i][r - 1] : 0) + (r < j ? cost[r + 1][j] : 0);
                if (best < 0 || c < best) best = c;
            }
            cost[i][j] = best + pre[j] - pre[i - 1];
        }
    return n ? cost[1][n] : 0;
}

static long long brute(const int *f, int i, int j, int depth)   /* keys i..j (0-based) at this depth */
{
    if (i > j) return 0;
    long long best = -1;
    for (int r = i; r <= j; r++) {
        long long c = (long long)f[r] * depth + brute(f, i, r - 1, depth + 1) + brute(f, r + 1, j, depth + 1);
        if (best < 0 || c < best) best = c;
    }
    return best;
}

int main(void)
{
    int a[] = {34, 8, 50};
    assert(optimal_bst(a, 3) == 142);
    int f[MAXN];
    for (int it = 0; it < 500; it++) {
        int n = rnd(0, 8);
        for (int i = 0; i < n; i++) f[i] = rnd(1, 50);
        assert(optimal_bst(f, n) == brute(f, 0, n - 1, 1));
    }
    printf("p36 OK\n");
    return 0;
}
