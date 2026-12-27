/*
 * 13_xor_tricks.c
 * ---------------
 * Topic : XOR ke gun aur unse hal hone wali mashhoor problems.
 *
 *   x ^ 0 = x          x ^ x = 0
 *   commutative aur associative: kram maayne nahi rakhta
 *   => list ka XOR har us value ko cancel karta hai jo EVEN baar aati hai.
 *
 * Upyog:
 *   1. single number: har value do baar aati hai ek ko chhodkar -> sab XOR karo
 *   2. 0..n mein gayab number -> saare indices aur values XOR karo
 *   3. bina temp ke swap (jigyasa, tez nahi)
 *   4. 1..n ke XOR mein period-4 pattern hai: n, 1, n+1, 0
 */

#include <stdio.h>
#include <assert.h>

int single_number(const int *a, int n)
{
    int x = 0;
    for (int i = 0; i < n; i++) x ^= a[i];   /* jodiyan cancel ho jaati hain */
    return x;
}

int missing_number(const int *a, int n)      /* a mein 0..n se n alag values hain */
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

    int b[] = {3, 0, 1};                     /* 0..3 jismein 2 gayab */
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
