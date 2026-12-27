/*
 * 02_overflow.c
 * -------------
 * विषय : पूर्णांक ओवरफ़्लो - गणित कोड का छिपा बग।
 *
 *   C में SIGNED ओवरफ़्लो (int, long long) अपरिभाषित व्यवहार है: कुछ भी
 *   हो सकता है, और कंपाइलर मान सकता है कि यह कभी नहीं होता।
 *   UNSIGNED ओवरफ़्लो परिभाषित है: यह modulo 2^bits में लपेटता है।
 *
 * मोटे नियम:
 *   - जब मान ~2*10^9 से ज़्यादा हो सकते हैं तो long long (64-bit) इस्तेमाल करें।
 *   - गुणा करने से पहले बदलें: (long long)a * b।
 *   - जोड़ने/गुणा करने से पहले जाँचें, या gcc का __builtin_*_overflow इस्तेमाल करें।
 */

#include <stdio.h>
#include <stdint.h>
#include <limits.h>

/* ओवरफ़्लो न हो तो 1 लौटाता है और a+b को *out में रखता है, वरना 0 */
int safe_add(int a, int b, int *out)
{
    if ((b > 0 && a > INT_MAX - b) ||        /* INT_MAX से ऊपर चला जाता */
        (b < 0 && a < INT_MIN - b))          /* INT_MIN से नीचे चला जाता */
        return 0;
    *out = a + b;
    return 1;
}

int safe_mul_ll(long long a, long long b, long long *out)
{
    /* gcc / clang builtin: गुणा करता है और ओवरफ़्लो बताता है */
    return !__builtin_mul_overflow(a, b, out);
}

int main(void)
{
    /* Unsigned wrap-around अच्छी तरह परिभाषित है */
    unsigned int u = UINT_MAX;
    u = u + 1;
    printf("UINT_MAX + 1 = %u (wraps to 0)\n", u);
    unsigned int z = 0;
    z = z - 1;
    printf("0u - 1 = %u (wraps to UINT_MAX)\n", z);

    /* एक प्रसिद्ध बग: ऋणात्मक int की unsigned मान से तुलना करना।
       (-1 < 1u) में -1 पहले unsigned में बदलता है, UINT_MAX बन जाता है,
       इसलिए तुलना FALSE है। (gcc -Wextra ऐसी तुलनाओं पर चेतावनी देता है।) */
    int neg = -1;
    printf("-1 converted to unsigned = %u, so (-1 < 1u) is false!\n", (unsigned)neg);

    /* दो int का गुणा */
    int a = 100000, b = 100000;
    long long good = (long long)a * b;       /* पहले बदलें */
    printf("\n(long long)100000 * 100000 = %lld\n", good);

    int r = 0;        /* इनिशियलाइज़ करें: ओवरफ़्लो पर safe_add r में नहीं लिखता */
    printf("safe_add(INT_MAX, 1) -> %s\n", safe_add(INT_MAX, 1, &r) ? "ok" : "OVERFLOW detected");
    printf("safe_add(10, 20)     -> %s (%d)\n", safe_add(10, 20, &r) ? "ok" : "overflow", r);

    long long p = 0;
    printf("safe_mul_ll(3e9, 4e9) -> %s\n", safe_mul_ll(3000000000LL, 4000000000LL, &p) ? "ok" : "OVERFLOW detected");
    printf("safe_mul_ll(3e9, 3)   -> %s (%lld)\n", safe_mul_ll(3000000000LL, 3, &p) ? "ok" : "overflow", p);

    /* abs(INT_MIN) भी ओवरफ़्लो करता है: -(-2147483648) int में नहीं समाता */
    printf("\nINT_MIN = %d; its absolute value needs long long: %lld\n",
           INT_MIN, -(long long)INT_MIN);

    /* बिना ओवरफ़्लो के मध्य बिंदु (binary search में इस्तेमाल) */
    int lo = 2000000000, hi = 2100000000;
    int mid = lo + (hi - lo) / 2;            /* (lo + hi) / 2 ओवरफ़्लो कर देता */
    printf("safe midpoint of %d and %d = %d\n", lo, hi, mid);
    return 0;
}
