/*
 * 13_xor_tricks.c
 * ---------------
 * Topic : XOR properties and the famous problems they solve.
 *
 *   x ^ 0 = x          x ^ x = 0
 *   commutative and associative: order doesn't matter
 *   => XOR of a list cancels every value that appears an EVEN number of times.
 *
 * Applications:
 *   1. single number: every value appears twice except one -> XOR all
 *   2. missing number from 0..n -> XOR all indices and values
 *   3. swap without temp (curiosity, not faster)
 *   4. XOR of 1..n has a period-4 pattern: n, 1, n+1, 0
 */

#include <stdio.h>
#include <assert.h>

int single_number(const int *a, int n)
{
    int x = 0;
    for (int i = 0; i < n; i++) x ^= a[i];   /* pairs cancel out */
    return x;
}

int missing_number(const int *a, int n)      /* a holds n distinct values from 0..n */
{
    int x = n;
    for (int i = 0; i < n; i++) x ^= i ^ a[i];
    return x;
}

unsigned xor_1_to_n(unsigned n)
{
    switch (n % 4) {
    case 0: return n;
    case 1: return 1;
    case 2: return n + 1;
    default: return 0;
    }
}

int main(void)
{
    int a[] = {4, 1, 2, 1, 2};
    printf("single number in {4,1,2,1,2} = %d\n", single_number(a, 5));

    int b[] = {3, 0, 1};                     /* 0..3 with 2 missing */
    printf("missing number in {3,0,1} = %d\n", missing_number(b, 3));

    int x = 7, y = 9;
    x ^= y; y ^= x; x ^= y;
    printf("XOR swap: x=%d y=%d\n", x, y);

    unsigned acc = 0;
    for (unsigned n = 1; n <= 1000; n++) {
        acc ^= n;
        assert(acc == xor_1_to_n(n));
    }
    printf("xor(1..1000) = %u by formula\n", xor_1_to_n(1000));
    return 0;
}
