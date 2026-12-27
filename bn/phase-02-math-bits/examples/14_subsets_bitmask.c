/*
 * 14_subsets_bitmask.c
 * --------------------
 * বিষয় : পূর্ণসংখ্যার বিট দিয়ে উপসেট বোঝানো।
 *
 *   items = {a, b, c}      mask 101 (=5) মানে {a, c}   (বিট i সেট -> বস্তু i নেওয়া)
 *   n বস্তুর সব উপসেট = সব মাস্ক 0 .. 2^n - 1           -> O(2^n * n)
 *
 * মাস্কে সেট অপারেশন:
 *   union A | B,  intersection A & B,  difference A & ~B,  size popcount(A)
 *   বস্তু i কি A-তে?  (A >> i) & 1
 *
 * মাস্ক m-এর সব সাবমাস্ক গণনা:   for (s = m; s; s = (s - 1) & m)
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

    /* Brute force দিয়ে উপসেট যোগফল: {3,34,4,12,5,2}-এর কোন উপসেটের যোগফল 9? */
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
    assert(found == 2);   /* {4,5} আর {3,4,2} */

    /* 1011 (=11)-এর সাবমাস্ক */
    printf("submasks of 1011: ");
    for (int s = 11; s; s = (s - 1) & 11) printf("%d ", s);
    printf("0\n");

    int A = 0x0B, B = 0x06;                   /* {0,1,3} আর {1,2} */
    printf("A|B=%d A&B=%d A&~B=%d |A|=%d\n", A | B, A & B, A & ~B, __builtin_popcount(A));
    return 0;
}
