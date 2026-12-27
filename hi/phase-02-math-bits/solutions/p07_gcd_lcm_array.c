/* प्रश्न 07: पूरे ऐरे का GCD और LCM।
 *   gcd(a1..an) = gcd(gcd(a1, a2), a3) ...   (fold)
 *   lcm(a1..an) = lcm(lcm(a1, a2), a3) ...
 * अगर LCM long long से ज़्यादा हो तो ओवरफ़्लो बताएँ।
 * 1..n का LCM तेज़ी से बढ़ता है: lcm(1..40) = 5342931457063200 समाता है; lcm(1..44) नहीं
 */
#include <stdio.h>
#include <assert.h>

long long gcd(long long a, long long b) { while (b) { long long t = a % b; a = b; b = t; } return a; }

long long gcd_array(const long long *a, int n)
{
    long long g = 0;                       /* gcd(0, x) = x, इसलिए 0 तत्समक है */
    for (int i = 0; i < n; i++) {
        g = gcd(g, a[i]);
        if (g == 1) break;                 /* इससे छोटा नहीं हो सकता */
    }
    return g;
}

/* ओवरफ़्लो पर -1 लौटाता है */
long long lcm_array(const long long *a, int n)
{
    long long l = 1;
    for (int i = 0; i < n; i++) {
        long long q = l / gcd(l, a[i]), r;
        if (__builtin_mul_overflow(q, a[i], &r)) return -1;
        l = r;
    }
    return l;
}

int main(void)
{
    long long a[] = {12, 18, 30};
    assert(gcd_array(a, 3) == 6 && lcm_array(a, 3) == 180);

    long long b[50];
    for (int i = 0; i < 50; i++) b[i] = i + 1;
    assert(lcm_array(b, 40) == 5342931457063200LL);
    assert(lcm_array(b, 50) == -1);
    assert(gcd_array(b, 50) == 1);
    printf("lcm(1..40) = %lld\np07 OK\n", lcm_array(b, 40));
    return 0;
}
