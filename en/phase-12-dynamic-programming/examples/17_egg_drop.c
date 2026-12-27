/* Example 17: EGG DROP - and how CHANGING THE STATE makes a DP much faster.
 *
 * k eggs, a building with n floors. Find the highest safe floor; minimise the number
 * of drops in the WORST case.
 * (a) direct DP: E[k][n] = 1 + min over floor x of max(E[k-1][x-1], E[k][n-x])
 *     (egg breaks: search below with one egg fewer; survives: search above)
 *     O(k n^2).
 * (b) FLIP THE QUESTION: f[m][k] = the MOST floors you can handle with m drops and
 *     k eggs.  f[m][k] = f[m-1][k-1] + 1 + f[m-1][k]
 *     (drop from the right floor: below you can check f[m-1][k-1] floors, above f[m-1][k])
 *     Answer = smallest m with f[m][k] >= n.  O(k * answer) - tiny.
 * With 2 eggs and 100 floors the answer is 14.
 * Real life: testing the drop height of a phone model with a limited number of
 * prototypes; finding the first bad commit with limited test runs.
 */
#include <stdio.h>
#include <assert.h>

#define MAXK 6
#define MAXN 400
static int E[MAXK + 1][MAXN + 1];

int egg_direct(int k, int n)
{
    for (int f = 0; f <= n; f++) E[1][f] = f;          /* one egg: try every floor from the bottom */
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

int egg_floors(int k, long long n)                     /* works for huge n */
{
    long long f[MAXK + 1] = {0};                       /* f[e] for the current m */
    int m = 0;
    while (f[k] < n) {
        m++;
        for (int e = k; e >= 1; e--) f[e] = f[e - 1] + 1 + f[e];   /* e downwards: f[e-1] still the old value */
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
