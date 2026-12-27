/*
 * 02_overflow.c
 * -------------
 * Topic : Integer overflow - the silent bug in math code.
 *
 *   SIGNED overflow (int, long long) is UNDEFINED BEHAVIOUR in C: anything may
 *   happen, and the compiler may assume it never happens.
 *   UNSIGNED overflow is defined: it wraps around modulo 2^bits.
 *
 * Rules of thumb:
 *   - Use long long (64-bit) when values can exceed ~2*10^9.
 *   - Convert BEFORE multiplying: (long long)a * b.
 *   - Check before you add/multiply, or use gcc's __builtin_*_overflow.
 */

#include <stdio.h>
#include <stdint.h>
#include <limits.h>

/* Returns 1 and stores a+b in *out if no overflow, else returns 0 */
int safe_add(int a, int b, int *out)
{
    if ((b > 0 && a > INT_MAX - b) ||        /* would go above INT_MAX */
        (b < 0 && a < INT_MIN - b))          /* would go below INT_MIN */
        return 0;
    *out = a + b;
    return 1;
}

int safe_mul_ll(long long a, long long b, long long *out)
{
    /* gcc / clang builtin: does the multiply and reports overflow */
    return !__builtin_mul_overflow(a, b, out);
}

int main(void)
{
    /* Unsigned wrap-around is well defined */
    unsigned int u = UINT_MAX;
    u = u + 1;
    printf("UINT_MAX + 1 = %u (wraps to 0)\n", u);
    unsigned int z = 0;
    z = z - 1;
    printf("0u - 1 = %u (wraps to UINT_MAX)\n", z);

    /* A classic bug: comparing a negative int with an unsigned value.
       In  (-1 < 1u)  the -1 is converted to unsigned first, becoming UINT_MAX,
       so the comparison is FALSE. (gcc -Wextra warns about such comparisons.) */
    int neg = -1;
    printf("-1 converted to unsigned = %u, so (-1 < 1u) is false!\n", (unsigned)neg);

    /* Multiplying two ints */
    int a = 100000, b = 100000;
    long long good = (long long)a * b;       /* convert first */
    printf("\n(long long)100000 * 100000 = %lld\n", good);

    int r = 0;        /* initialise: on overflow safe_add does NOT write r */
    printf("safe_add(INT_MAX, 1) -> %s\n", safe_add(INT_MAX, 1, &r) ? "ok" : "OVERFLOW detected");
    printf("safe_add(10, 20)     -> %s (%d)\n", safe_add(10, 20, &r) ? "ok" : "overflow", r);

    long long p = 0;
    printf("safe_mul_ll(3e9, 4e9) -> %s\n", safe_mul_ll(3000000000LL, 4000000000LL, &p) ? "ok" : "OVERFLOW detected");
    printf("safe_mul_ll(3e9, 3)   -> %s (%lld)\n", safe_mul_ll(3000000000LL, 3, &p) ? "ok" : "overflow", p);

    /* abs(INT_MIN) also overflows: -(-2147483648) does not fit in int */
    printf("\nINT_MIN = %d; its absolute value needs long long: %lld\n",
           INT_MIN, -(long long)INT_MIN);

    /* Midpoint without overflow (used in binary search) */
    int lo = 2000000000, hi = 2100000000;
    int mid = lo + (hi - lo) / 2;            /* (lo + hi) / 2 would overflow */
    printf("safe midpoint of %d and %d = %d\n", lo, hi, mid);
    return 0;
}
