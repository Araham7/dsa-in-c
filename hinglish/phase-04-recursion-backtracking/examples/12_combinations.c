/*
 * 12_combinations.c
 * -----------------
 * Topic : 1..n mein se k numbers chuno (kram maayne nahi): C(n, k) tareeke.
 *
 * {1,2} AUR {2,1} dono banane se bachne ke liye, numbers sirf BADHTE kram mein chuno:
 * x chunne ke baad, agla chunav x + 1 se shuru hota hai.
 *
 * PRUNING: agar bachi jagahein bharne ke liye kaafi numbers nahi bache,
 * us branch ko explore karna band karo:   need = k - size,  available = n - start + 1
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
    for (int x = start; x <= n - (k - size) + 1; x++) {   /* prune ki gayi upari seema */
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
