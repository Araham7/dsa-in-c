/* Problem 20: n <= 10^6 ke saath bahut queries C(n, r) mod 1e9+7 ka jawab do.
 *   fact[], inv_fact[] ko O(N) mein pehle se nikaalo, har query O(1).
 * Chhote n ke liye Pascal's triangle se verify karo.
 * Bonus: a x b grid mein lattice paths ki sankhya = C(a+b, a).
 */
#include <stdio.h>
#include <assert.h>

#define P 1000000007LL
#define N 1000000

static long long fact[N + 1], ifact[N + 1];
long long pw(long long a, long long e) { long long r = 1; a %= P; while (e) { if (e & 1) r = r * a % P; a = a * a % P; e >>= 1; } return r; }

void build(void)
{
    fact[0] = 1;
    for (int i = 1; i <= N; i++) fact[i] = fact[i - 1] * i % P;
    ifact[N] = pw(fact[N], P - 2);
    for (int i = N; i >= 1; i--) ifact[i - 1] = ifact[i] * i % P;
}

long long C(int n, int r)
{
    if (r < 0 || r > n) return 0;
    return fact[n] * ifact[r] % P * ifact[n - r] % P;
}

int main(void)
{
    build();
    static long long pas[501][501];
    for (int n = 0; n <= 500; n++) {
        pas[n][0] = pas[n][n] = 1;
        for (int r = 1; r < n; r++) pas[n][r] = (pas[n - 1][r - 1] + pas[n - 1][r]) % P;
        for (int r = 0; r <= n; r++) assert(pas[n][r] == C(n, r));
    }
    assert(C(5, 7) == 0);
    printf("paths in a 3x3 grid (right/down) = %lld\n", C(6, 3));
    assert(C(6, 3) == 20);
    printf("C(10^6, 3) mod p = %lld\n", C(1000000, 3));
    printf("p20 OK\n");
    return 0;
}
