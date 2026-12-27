/*
 * 02_overflow.c
 * -------------
 * Topic : Integer overflow - math code ka chupa bug.
 *
 *   C mein SIGNED overflow (int, long long) UNDEFINED BEHAVIOUR hai: kuch bhi
 *   ho sakta hai, aur compiler maan sakta hai ki ye kabhi nahi hota.
 *   UNSIGNED overflow defined hai: ye modulo 2^bits mein wrap hota hai.
 *
 * Andaaze ke niyam:
 *   - Jab values ~2*10^9 se zyada ho sakti hain to long long (64-bit) use karo.
 *   - Guna karne se PEHLE convert karo: (long long)a * b.
 *   - Jodne/guna karne se pehle check karo, ya gcc ka __builtin_*_overflow use karo.
 */

#include <stdio.h>
#include <stdint.h>
#include <limits.h>

/* Overflow na ho to 1 return karta hai aur a+b ko *out mein rakhta hai, warna 0 */
int safe_add(int a, int b, int *out)
{
    if ((b > 0 && a > INT_MAX - b) ||        /* INT_MAX se upar chala jaata */
        (b < 0 && a < INT_MIN - b))          /* INT_MIN se neeche chala jaata */
        return 0;
    *out = a + b;
    return 1;
}

int safe_mul_ll(long long a, long long b, long long *out)
{
    /* gcc / clang builtin: guna karta hai aur overflow batata hai */
    return !__builtin_mul_overflow(a, b, out);
}

int main(void)
{
    /* Unsigned wrap-around achhe se defined hai */
    unsigned int u = UINT_MAX;
    u = u + 1;
    printf("UINT_MAX + 1 = %u (wraps to 0)\n", u);
    unsigned int z = 0;
    z = z - 1;
    printf("0u - 1 = %u (wraps to UINT_MAX)\n", z);

    /* Ek classic bug: negative int ko unsigned value se compare karna.
       (-1 < 1u) mein -1 pehle unsigned mein badalta hai, UINT_MAX ban jaata hai,
       isliye comparison FALSE hai. (gcc -Wextra aise comparisons par warning deta hai.) */
    int neg = -1;
    printf("-1 converted to unsigned = %u, so (-1 < 1u) is false!\n", (unsigned)neg);

    /* Do ints ka guna */
    int a = 100000, b = 100000;
    long long good = (long long)a * b;       /* pehle convert karo */
    printf("\n(long long)100000 * 100000 = %lld\n", good);

    int r = 0;        /* initialise karo: overflow par safe_add r mein NAHI likhta */
    printf("safe_add(INT_MAX, 1) -> %s\n", safe_add(INT_MAX, 1, &r) ? "ok" : "OVERFLOW detected");
    printf("safe_add(10, 20)     -> %s (%d)\n", safe_add(10, 20, &r) ? "ok" : "overflow", r);

    long long p = 0;
    printf("safe_mul_ll(3e9, 4e9) -> %s\n", safe_mul_ll(3000000000LL, 4000000000LL, &p) ? "ok" : "OVERFLOW detected");
    printf("safe_mul_ll(3e9, 3)   -> %s (%lld)\n", safe_mul_ll(3000000000LL, 3, &p) ? "ok" : "overflow", p);

    /* abs(INT_MIN) bhi overflow karta hai: -(-2147483648) int mein nahi aata */
    printf("\nINT_MIN = %d; its absolute value needs long long: %lld\n",
           INT_MIN, -(long long)INT_MIN);

    /* Bina overflow ke midpoint (binary search mein use hota hai) */
    int lo = 2000000000, hi = 2100000000;
    int mid = lo + (hi - lo) / 2;            /* (lo + hi) / 2 overflow kar deta */
    printf("safe midpoint of %d and %d = %d\n", lo, hi, mid);
    return 0;
}
