/* সমস্যা 36: OPTIMAL BINARY SEARCH TREE। Sorted key k1 < ... < kn frequency f[i]
 *             নিয়ে খোঁজা হয়। f[i] * depth(ki)-এর যোগফল minimise করা BST বানাও
 *             (root depth = 1)।
 * Interval DP: cost[i][j] = key i..j-এর জন্য সেরা tree
 *   cost[i][j] = (f[i] + ... + f[j]) + root r-এর ওপর cost[i][r-1] + cost[r+1][j]-এর min
 *   (root r বাছলে i..j-এর প্রতিটি key এক level গভীরে যায় -> তাদের মোট frequency যোগ করো)
 * O(n^3)। (Knuth-এর optimisation root সীমিত করে এটি O(n^2) করে - একটি ভালো সম্প্রসারণ।)
 * বাস্তব জীবন: dictionary / symbol table যেখানে কিছু শব্দ অনেক বেশি খোঁজা হয়।
 * সব BST আকারে (Catalan সংখ্যক) brute force দিয়ে যাচাই।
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

static long long brute(const int *f, int i, int j, int depth)   /* এই depth-এ key i..j (0-based) */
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
