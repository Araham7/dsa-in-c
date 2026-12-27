/* Problem 36: OPTIMAL BINARY SEARCH TREE. Sorted keys k1 < ... < kn frequencies f[i]
 *             ke saath search hoti hain. f[i] * depth(ki) ka sum minimise karne wala BST banao
 *             (root depth = 1).
 * Interval DP: cost[i][j] = keys i..j ke liye best tree
 *   cost[i][j] = (f[i] + ... + f[j]) + root r par cost[i][r-1] + cost[r+1][j] ka min
 *   (root r chunna i..j ki har key ko ek level gehra kar deta hai -> unki kul frequency jodo)
 * O(n^3). (Knuth ka optimisation roots seemit karke ise O(n^2) bana deta hai - ek achha extension.)
 * Asli zindagi: dictionary / symbol table jahan kuch words bahut zyada baar dekhe jaate hain.
 * Saare BST shapes (Catalan jitne) par brute force se jaancha gaya.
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

static long long brute(const int *f, int i, int j, int depth)   /* is depth par keys i..j (0-based) */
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
