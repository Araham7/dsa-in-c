/* সমস্যা 07: পুরো অ্যারের GCD ও LCM।
 *   gcd(a1..an) = gcd(gcd(a1, a2), a3) ...   (fold)
 *   lcm(a1..an) = lcm(lcm(a1, a2), a3) ...
 * LCM long long ছাড়ালে ওভারফ্লো জানাও।
 * 1..n-এর LCM দ্রুত বাড়ে: lcm(1..40) = 5342931457063200 ধরে; lcm(1..44) ধরে না
 */
#include <stdio.h>
#include <assert.h>

long long gcd(long long a, long long b) { while (b) { long long t = a % b; a = b; b = t; } return a; }

long long gcd_array(const long long *a, int n)
{
    long long g = 0;                       /* gcd(0, x) = x, তাই 0 অভেদ */
    for (int i = 0; i < n; i++) {
        g = gcd(g, a[i]);
        if (g == 1) break;                 /* এর চেয়ে ছোট হতে পারে না */
    }
    return g;
}

/* ওভারফ্লোতে -1 ফেরত দেয় */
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
