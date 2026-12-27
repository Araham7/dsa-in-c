/* Problem 32: LINEAR RECURRENCES aur path counting ke liye matrix exponentiation.
 *   (a) tribonacci T(n) = T(n-1) + T(n-2) + T(n-3) (T0=0, T1=1, T2=1) mod 1e9+7
 *       n 10^18 tak:  [T(n+2) T(n+1) T(n)]^T = M^n [T2 T1 T0]^T jahan
 *       M = [[1 1 1] [1 0 0] [0 1 0]].
 *   (b) graph mein u se v tak exact lambai k ke WALKS ki sankhya = (A^k)[u][v],
 *       A = adjacency matrix. (k 10^18 tak, mod 1e9+7.)
 * Dono integers jaisa hi square-and-multiply use karte hain, matrices ke saath. O(s^3 log n).
 * Chhote n aur k ke liye saade loops / DP se jaancha gaya.
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "rnd.h"

#define MOD 1000000007ULL
#define S 6
typedef unsigned long long u64;
typedef struct { int n; u64 a[S][S]; } Mat;

static Mat mul(const Mat *x, const Mat *y)
{
    Mat r; r.n = x->n;
    for (int i = 0; i < r.n; i++) for (int j = 0; j < r.n; j++) {
        u64 s = 0;
        for (int k = 0; k < r.n; k++) s = (s + x->a[i][k] * y->a[k][j]) % MOD;
        r.a[i][j] = s;
    }
    return r;
}
static Mat mpow(Mat b, u64 e)
{
    Mat r; r.n = b.n;
    memset(r.a, 0, sizeof r.a);
    for (int i = 0; i < r.n; i++) r.a[i][i] = 1;
    while (e) { if (e & 1) r = mul(&r, &b); b = mul(&b, &b); e >>= 1; }
    return r;
}

u64 tribonacci(u64 n)
{
    if (n == 0) return 0;
    if (n <= 2) return 1;
    Mat M = {3, {{1, 1, 1}, {1, 0, 0}, {0, 1, 0}}};
    Mat P = mpow(M, n - 2);
    return (P.a[0][0] * 1 + P.a[0][1] * 1 + P.a[0][2] * 0) % MOD;   /* guna [T2 T1 T0] = [1 1 0] */
}

u64 walks(const int adj[S][S], int n, int u, int v, u64 k)
{
    Mat A; A.n = n;
    for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) A.a[i][j] = adj[i][j];
    Mat P = mpow(A, k);
    return P.a[u][v];
}

int main(void)
{
    u64 t0 = 0, t1 = 1, t2 = 1;
    for (u64 n = 0; n < 500; n++) {
        assert(tribonacci(n) == t0);
        u64 t3 = (t0 + t1 + t2) % MOD; t0 = t1; t1 = t2; t2 = t3;
    }
    printf("T(10^18) mod 1e9+7 = %llu\n", tribonacci(1000000000000000000ULL));
    int adj[S][S];
    for (int it = 0; it < 300; it++) {
        int n = rnd(1, S);
        for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) adj[i][j] = rnd(0, 1);
        int u = rnd(0, n - 1), v = rnd(0, n - 1), k = rnd(0, 20);
        u64 dp[S], nd[S];                              /* dp[x] = u se x tak current lambai ke walks */
        for (int x = 0; x < n; x++) dp[x] = x == u;
        for (int step = 0; step < k; step++) {
            for (int y = 0; y < n; y++) { nd[y] = 0; for (int x = 0; x < n; x++) if (adj[x][y]) nd[y] = (nd[y] + dp[x]) % MOD; }
            memcpy(dp, nd, sizeof dp);
        }
        assert(walks(adj, n, u, v, (u64)k) == dp[v]);
    }
    printf("p32 OK\n");
    return 0;
}
