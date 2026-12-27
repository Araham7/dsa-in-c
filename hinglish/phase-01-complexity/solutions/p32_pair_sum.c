/* Problem 32: Sorted array, kya koi pair target tak jodta hai?
 *   Brute force: saare pairs check karo        O(n^2)
 *   Two pointers: l left se, r right se        O(n)
 *     sum < target -> l++ (bada chahiye),  sum > target -> r--,  barabar -> mil gaya
 * Hum dono ke steps ginte hain aur check karte hain ki wo hamesha ek jaisa jawab dein.
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

static long long steps;

int pair_brute(const int *a, int n, int t)
{
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++) {
            steps++;
            if (a[i] + a[j] == t) return 1;
        }
    return 0;
}

int pair_two_pointers(const int *a, int n, int t)
{
    int l = 0, r = n - 1;
    while (l < r) {
        steps++;
        int s = a[l] + a[r];
        if (s == t) return 1;
        if (s < t) l++;
        else r--;
    }
    return 0;
}

static int cmp(const void *x, const void *y) { int a = *(const int *)x, b = *(const int *)y; return (a > b) - (a < b); }

int main(void)
{
    enum { N = 3000 };
    static int a[N];
    srand(3);
    for (int i = 0; i < N; i++) a[i] = rand() % 100000;
    qsort(a, N, sizeof a[0], cmp);

    for (int t = 0; t < 200001; t += 9973) {
        long long sb, st;
        steps = 0; int r1 = pair_brute(a, N, t);        sb = steps;
        steps = 0; int r2 = pair_two_pointers(a, N, t); st = steps;
        assert(r1 == r2);
        assert(st <= N - 1);
        if (t < 50000) printf("target %6d: found=%d brute steps=%8lld two-pointer steps=%4lld\n", t, r1, sb, st);
    }
    printf("p32 OK\n");
    return 0;
}
