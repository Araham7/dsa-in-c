/*
 * 12_combinations.c
 * -----------------
 * Topic : Choose k numbers out of 1..n (order doesn't matter): C(n, k) ways.
 *
 * To avoid generating {1,2} AND {2,1}, only pick numbers in INCREASING order:
 * after picking x, the next pick starts from x + 1.
 *
 * PRUNING: if there are not enough numbers left to fill the remaining slots,
 * stop exploring that branch:   need = k - size,  available = n - start + 1
 */

#include <stdio.h>
#include <assert.h>

static long long count, nodes;

void combine(int n, int k, int start, int *cur, int size, int print)
{
    nodes++;
    if (size == k) {
        if (print) { printf("{"); for (int i = 0; i < k; i++) printf(i ? ",%d" : "%d", cur[i]); printf("} "); }
        count++;
        return;
    }
    for (int x = start; x <= n - (k - size) + 1; x++) {   /* pruned upper limit */
        cur[size] = x;
        combine(n, k, x + 1, cur, size + 1, print);
    }
}

int main(void)
{
    int cur[20];
    combine(5, 3, 1, cur, 0, 1);
    printf("\nC(5,3) = %lld\n", count);
    assert(count == 10);

    count = nodes = 0;
    combine(20, 10, 1, cur, 0, 0);
    printf("C(20,10) = %lld, explored %lld nodes\n", count, nodes);
    assert(count == 184756);
    return 0;
}
