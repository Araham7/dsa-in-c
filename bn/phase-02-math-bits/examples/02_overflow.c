/*
 * 02_overflow.c
 * -------------
 * বিষয় : পূর্ণসংখ্যা ওভারফ্লো - গণিত কোডের নীরব বাগ।
 *
 *   C-তে SIGNED ওভারফ্লো (int, long long) অসংজ্ঞায়িত আচরণ: যা খুশি
 *   হতে পারে, আর কম্পাইলার ধরে নিতে পারে এটা কখনো হয় না।
 *   UNSIGNED ওভারফ্লো সংজ্ঞায়িত: এটা modulo 2^bits-এ ঘুরে যায়।
 *
 * মোটামুটি নিয়ম:
 *   - মান ~2*10^9 ছাড়াতে পারলে long long (64-bit) ব্যবহার করো।
 *   - গুণের আগে রূপান্তর করো: (long long)a * b।
 *   - যোগ/গুণের আগে যাচাই করো, বা gcc-র __builtin_*_overflow ব্যবহার করো।
 */

#include <stdio.h>
#include <stdint.h>
#include <limits.h>

/* ওভারফ্লো না হলে 1 ফেরত দিয়ে a+b *out-এ রাখে, নইলে 0 */
int safe_add(int a, int b, int *out)
{
    if ((b > 0 && a > INT_MAX - b) ||        /* INT_MAX ছাড়িয়ে যেত */
        (b < 0 && a < INT_MIN - b))          /* INT_MIN-এর নিচে যেত */
        return 0;
    *out = a + b;
    return 1;
}

int safe_mul_ll(long long a, long long b, long long *out)
{
    /* gcc / clang builtin: গুণ করে ওভারফ্লো জানায় */
    return !__builtin_mul_overflow(a, b, out);
}

int main(void)
{
    /* Unsigned wrap-around সুসংজ্ঞায়িত */
    unsigned int u = UINT_MAX;
    u = u + 1;
    printf("UINT_MAX + 1 = %u (wraps to 0)\n", u);
    unsigned int z = 0;
    z = z - 1;
    printf("0u - 1 = %u (wraps to UINT_MAX)\n", z);

    /* একটি চিরাচরিত বাগ: ঋণাত্মক int-কে unsigned মানের সাথে তুলনা।
       (-1 < 1u)-তে -1 আগে unsigned-এ রূপান্তরিত হয়ে UINT_MAX হয়,
       তাই তুলনা FALSE। (gcc -Wextra এমন তুলনায় সতর্ক করে।) */
    int neg = -1;
    printf("-1 converted to unsigned = %u, so (-1 < 1u) is false!\n", (unsigned)neg);

    /* দুটি int-এর গুণ */
    int a = 100000, b = 100000;
    long long good = (long long)a * b;       /* আগে রূপান্তর */
    printf("\n(long long)100000 * 100000 = %lld\n", good);

    int r = 0;        /* ইনিশিয়ালাইজ করো: ওভারফ্লোতে safe_add r-এ লেখে না */
    printf("safe_add(INT_MAX, 1) -> %s\n", safe_add(INT_MAX, 1, &r) ? "ok" : "OVERFLOW detected");
    printf("safe_add(10, 20)     -> %s (%d)\n", safe_add(10, 20, &r) ? "ok" : "overflow", r);

    long long p = 0;
    printf("safe_mul_ll(3e9, 4e9) -> %s\n", safe_mul_ll(3000000000LL, 4000000000LL, &p) ? "ok" : "OVERFLOW detected");
    printf("safe_mul_ll(3e9, 3)   -> %s (%lld)\n", safe_mul_ll(3000000000LL, 3, &p) ? "ok" : "overflow", p);

    /* abs(INT_MIN)-ও ওভারফ্লো করে: -(-2147483648) int-এ ধরে না */
    printf("\nINT_MIN = %d; its absolute value needs long long: %lld\n",
           INT_MIN, -(long long)INT_MIN);

    /* ওভারফ্লো ছাড়া মধ্যবিন্দু (binary search-এ ব্যবহৃত) */
    int lo = 2000000000, hi = 2100000000;
    int mid = lo + (hi - lo) / 2;            /* (lo + hi) / 2 ওভারফ্লো করত */
    printf("safe midpoint of %d and %d = %d\n", lo, hi, mid);
    return 0;
}
