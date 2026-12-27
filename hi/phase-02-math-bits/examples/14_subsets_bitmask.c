/*
 * 14_subsets_bitmask.c
 * --------------------
 * विषय : पूर्णांक के बिट से उपसमुच्चय दर्शाना।
 *
 *   items = {a, b, c}      mask 101 (=5) यानी {a, c}   (बिट i सेट -> वस्तु i ली)
 *   n वस्तुओं के सभी उपसमुच्चय = सभी मास्क 0 .. 2^n - 1   -> O(2^n * n)
 *
 * मास्क पर समुच्चय ऑपरेशन:
 *   union A | B,  intersection A & B,  difference A & ~B,  size popcount(A)
 *   क्या वस्तु i A में है?  (A >> i) & 1
 *
 * मास्क m के सभी सबमास्क गिनाना:   for (s = m; s; s = (s - 1) & m)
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

    /* Brute force से उपसमुच्चय योग: {3,34,4,12,5,2} के कौन-से उपसमुच्चय का योग 9 है? */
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
    assert(found == 2);   /* {4,5} और {3,4,2} */

    /* 1011 (=11) के सबमास्क */
    printf("submasks of 1011: ");
    for (int s = 11; s; s = (s - 1) & 11) printf("%d ", s);
    printf("0\n");

    int A = 0x0B, B = 0x06;                   /* {0,1,3} और {1,2} */
    printf("A|B=%d A&B=%d A&~B=%d |A|=%d\n", A | B, A & B, A & ~B, __builtin_popcount(A));
    return 0;
}
