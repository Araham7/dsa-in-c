/*
 * 14_subsets_bitmask.c
 * --------------------
 * Topic : Using the bits of an integer to represent a SUBSET.
 *
 *   items = {a, b, c}      mask 101 (=5) means {a, c}   (bit i set -> item i taken)
 *   all subsets of n items = all masks 0 .. 2^n - 1     -> O(2^n * n)
 *
 * Set operations on masks:
 *   union A | B,  intersection A & B,  difference A & ~B,  size popcount(A)
 *   is item i in A?  (A >> i) & 1
 *
 * Enumerating all SUBMASKS of a mask m:   for (s = m; s; s = (s - 1) & m)
 */

#include <stdio.h>
#include <assert.h>

int main(void)
{
    const char items[] = {'a', 'b', 'c'};
    int n = 3;

    printf("All subsets of {a,b,c}:\n");
    for (int mask = 0; mask < (1 << n); mask++) {
        printf("  mask %d = %d%d%d -> { ", mask, (mask >> 2) & 1, (mask >> 1) & 1, mask & 1);
        for (int i = 0; i < n; i++)
            if ((mask >> i) & 1) printf("%c ", items[i]);
        printf("}\n");
    }

    /* Subset sum by brute force: which subsets of {3,34,4,12,5,2} sum to 9? */
    int v[] = {3, 34, 4, 12, 5, 2};
    int m = 6, target = 9, found = 0;
    for (int mask = 0; mask < (1 << m); mask++) {
        int s = 0;
        for (int i = 0; i < m; i++) if (mask & (1 << i)) s += v[i];
        if (s == target) {
            found++;
            printf("sum 9: { ");
            for (int i = 0; i < m; i++) if (mask & (1 << i)) printf("%d ", v[i]);
            printf("}\n");
        }
    }
    assert(found == 2);   /* {4,5} and {3,4,2} */

    /* Submasks of 1011 (=11) */
    printf("submasks of 1011: ");
    for (int s = 11; s; s = (s - 1) & 11) printf("%d ", s);
    printf("0\n");

    int A = 0x0B, B = 0x06;                   /* {0,1,3} and {1,2} */
    printf("A|B=%d A&B=%d A&~B=%d |A|=%d\n", A | B, A & B, A & ~B, __builtin_popcount(A));
    return 0;
}
