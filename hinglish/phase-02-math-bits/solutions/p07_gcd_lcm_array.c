/* Problem 07: Poore array ka GCD aur LCM.
 *   gcd(a1..an) = gcd(gcd(a1, a2), a3) ...   (fold)
 *   lcm(a1..an) = lcm(lcm(a1, a2), a3) ...
 * Agar LCM long long se zyada ho to overflow batao.
 * 1..n ka LCM tezi se badhta hai: lcm(1..40) = 5342931457063200 fit hota hai; lcm(1..44) nahi
 */
#include <stdio.h>
#include <assert.h>

long long gcd(long long a, long long b) { while (b) { long long t = a % b; a = b; b = t; } return a; }

long long gcd_array(const long long *a, int n)
{
    long long g = 0;                       /* gcd(0, x) = x, isliye 0 identity hai */
    for (int i = 0; i < n; i++) {
        g = gcd(g, a[i]);
        if (g == 1) break;                 /* isse chhota nahi ho sakta */
    }
    return g;
}

/* overflow par -1 return karta hai */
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
