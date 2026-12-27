/* प्रश्न 36: OPTIMAL BINARY SEARCH TREE। Sorted keys k1 < ... < kn frequencies f[i]
 *             के साथ search होती हैं। f[i] * depth(ki) का sum minimise करने वाला BST बनाएँ
 *             (root depth = 1)।
 * Interval DP: cost[i][j] = keys i..j के लिए best tree
 *   cost[i][j] = (f[i] + ... + f[j]) + root r पर cost[i][r-1] + cost[r+1][j] का min
 *   (root r चुनना i..j की हर key को एक level गहरा कर देता है -> उनकी कुल frequency जोड़ें)
 * O(n^3)। (Knuth का optimisation roots सीमित करके इसे O(n^2) बना देता है - एक अच्छा extension।)
 * असल ज़िंदगी: dictionary / symbol table जहाँ कुछ words बहुत ज़्यादा बार देखे जाते हैं।
 * सभी BST shapes (Catalan जितने) पर brute force से जाँचा गया।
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

static long long brute(const int *f, int i, int j, int depth)   /* इस depth पर keys i..j (0-based) */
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
