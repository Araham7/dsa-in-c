/* Example 17: EGG DROP - aur STATE BADALNA DP ko kaise bahut tez banata hai.
 *
 * k ande, n floors wali building. Sabse ooncha safe floor dhoondho; WORST case mein
 * drops ki sankhya minimise karo.
 * (a) seedha DP: E[k][n] = 1 + floor x par max(E[k-1][x-1], E[k][n-x]) ka min
 *     (anda toot-ta hai: ek kam ande ke saath neeche khojo; bachta hai: upar khojo)
 *     O(k n^2).
 * (b) SAWAAL PALTO: f[m][k] = m drops aur k ande ke saath tum SABSE ZYADA kitne floors
 *     sambhaal sakte ho.  f[m][k] = f[m-1][k-1] + 1 + f[m-1][k]
 *     (sahi floor se giraao: neeche tum f[m-1][k-1] floors check kar sakte ho, upar f[m-1][k])
 *     Jawab = sabse chhota m jahan f[m][k] >= n.  O(k * answer) - bahut chhota.
 * 2 ande aur 100 floors ke saath jawab 14 hai.
 * Asli zindagi: seemit prototypes ke saath phone model ki drop height test karna;
 * seemit test runs ke saath pehla kharaab commit dhoondhna.
 */
#include <stdio.h>
#include <assert.h>

#define MAXK 6
#define MAXN 400
static int E[MAXK + 1][MAXN + 1];

int egg_direct(int k, int n)
{
    for (int f = 0; f <= n; f++) E[1][f] = f;          /* ek anda: neeche se har floor try karo */
    for (int e = 2; e <= k; e++) {
        E[e][0] = 0;
        for (int f = 1; f <= n; f++) {
            E[e][f] = 1 << 30;
            for (int x = 1; x <= f; x++) {
                int worst = E[e - 1][x - 1] > E[e][f - x] ? E[e - 1][x - 1] : E[e][f - x];
                if (1 + worst < E[e][f]) E[e][f] = 1 + worst;
            }
        }
    }
    return E[k][n];
}

int egg_floors(int k, long long n)                     /* bahut bade n ke liye chalta hai */
{
    long long f[MAXK + 1] = {0};                       /* current m ke liye f[e] */
    int m = 0;
    while (f[k] < n) {
        m++;
        for (int e = k; e >= 1; e--) f[e] = f[e - 1] + 1 + f[e];   /* e neeche ki taraf: f[e-1] ab bhi purani value */
    }
    return m;
}

int main(void)
{
    printf("2 eggs, 100 floors: %d drops in the worst case\n", egg_floors(2, 100));
    assert(egg_floors(2, 100) == 14 && egg_direct(2, 100) == 14);
    for (int k = 1; k <= MAXK; k++) for (int n = 0; n <= MAXN; n += 7) assert(egg_direct(k, n) == egg_floors(k, n));
    printf("3 eggs, 10^9 floors: %d drops\n", egg_floors(3, 1000000000LL));
    printf("egg drop OK\n");
    return 0;
}
