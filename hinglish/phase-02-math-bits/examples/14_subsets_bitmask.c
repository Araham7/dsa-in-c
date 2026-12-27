/*
 * 14_subsets_bitmask.c
 * --------------------
 * Topic : Integer ke bits se SUBSET darshana.
 *
 *   items = {a, b, c}      mask 101 (=5) matlab {a, c}   (bit i set -> item i liya)
 *   n items ke saare subsets = saare masks 0 .. 2^n - 1     -> O(2^n * n)
 *
 * Masks par set operations:
 *   union A | B,  intersection A & B,  difference A & ~B,  size popcount(A)
 *   kya item i A mein hai?  (A >> i) & 1
 *
 * Mask m ke saare SUBMASKS enumerate karna:   for (s = m; s; s = (s - 1) & m)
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

    /* Brute force se subset sum: {3,34,4,12,5,2} ke kaunse subsets ka jod 9 hai? */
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
    assert(found == 2);   /* {4,5} aur {3,4,2} */

    /* 1011 (=11) ke submasks */
    printf("submasks of 1011: ");
    for (int s = 11; s; s = (s - 1) & 11) printf("%d ", s);
    printf("0\n");

    int A = 0x0B, B = 0x06;                   /* {0,1,3} aur {1,2} */
    printf("A|B=%d A&B=%d A&~B=%d |A|=%d\n", A | B, A & B, A & ~B, __builtin_popcount(A));
    return 0;
}
