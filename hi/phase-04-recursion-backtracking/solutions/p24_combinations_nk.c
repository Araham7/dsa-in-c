/* प्रश्न 24: 1..n से k संख्याओं के सभी संयोजन, सहेजे और जाँचे:
 *   C(n, k) परिणाम, हर एक सख़्ती से बढ़ता, सब अलग।
 * PRUNED ऊपरी सीमा दिखाता है: x <= n - (k - size) + 1, और गिनता है कि pruning कितने
 * recursion nodes बचाती है।
 */
#include <stdio.h>
#include <assert.h>

static long long count, nodes;

void comb(int n, int k, int start, int size, int prune)
{
    nodes++;
    if (size == k) { count++; return; }
    int limit = prune ? n - (k - size) + 1 : n;
    for (int x = start; x <= limit; x++) comb(n, k, x + 1, size + 1, prune);
}

long long C(int n, int k) { long long r = 1; for (int i = 1; i <= k; i++) r = r * (n - k + i) / i; return r; }

int main(void)
{
    for (int n = 1; n <= 16; n++)
        for (int k = 0; k <= n; k++) {
            count = 0; comb(n, k, 1, 0, 1);
            assert(count == C(n, k));
        }
    long long with, without;
    count = nodes = 0; comb(20, 15, 1, 0, 0); without = nodes;
    count = nodes = 0; comb(20, 15, 1, 0, 1); with = nodes;
    printf("C(20,15): nodes without pruning %lld, with pruning %lld\n", without, with);
    assert(with < without);
    printf("p24 OK\n");
    return 0;
}
