/*
 * 07_max_subarray_three_ways.c
 * ----------------------------
 * Topic : SAME problem, TEEN algorithms: O(n^3), O(n^2), O(n).
 *         Problem: lagatar subarray ka maximum jod.
 *         [-2, 1, -3, 4, -1, 2, 1, -5, 4] -> 6  (subarray 4, -1, 2, 1)
 *
 * Ye sabse saaf saboot hai ki machine se zyada algorithm maayne rakhta hai.
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <assert.h>

/* O(n^3): har (i, j) try karo aur a[i..j] ka jod shuru se nikaalo */
long long max_sub_cubic(const int *a, int n)
{
    long long best = a[0];
    for (int i = 0; i < n; i++)
        for (int j = i; j < n; j++) {
            long long s = 0;
            for (int k = i; k <= j; k++) s += a[k];   /* jod dobara nikaalta hai */
            if (s > best) best = s;
        }
    return best;
}

/* O(n^2): j badhne par jod aage badhao, teesra loop nahi */
long long max_sub_quadratic(const int *a, int n)
{
    long long best = a[0];
    for (int i = 0; i < n; i++) {
        long long s = 0;
        for (int j = i; j < n; j++) {
            s += a[j];                                /* pichhla jod dobara use karo */
            if (s > best) best = s;
        }
    }
    return best;
}

/* O(n): Kadane ka algorithm. 'cur' = i par KHATAM hone wale subarray ka sabse achha jod.
   Ya to pichhle ko aage badhao, ya a[i] se naya shuru karo. */
long long max_sub_linear(const int *a, int n)
{
    long long best = a[0], cur = a[0];
    for (int i = 1; i < n; i++) {
        cur = (cur + a[i] > a[i]) ? cur + a[i] : a[i];
        if (cur > best) best = cur;
    }
    return best;
}

double seconds(long long (*f)(const int *, int), const int *a, int n, long long *out)
{
    clock_t s = clock();
    *out = f(a, n);
    return (double)(clock() - s) / CLOCKS_PER_SEC;
}

int main(void)
{
    int demo[] = {-2, 1, -3, 4, -1, 2, 1, -5, 4};
    assert(max_sub_cubic(demo, 9) == 6);
    assert(max_sub_quadratic(demo, 9) == 6);
    assert(max_sub_linear(demo, 9) == 6);
    printf("all three agree on the demo: 6\n");

    int n = getenv("QUICK") ? 300 : 1500;
    int *a = malloc(n * sizeof *a);
    if (!a) return 1;
    srand(42);                                     /* fixed seed: har run mein same data */
    for (int i = 0; i < n; i++) a[i] = rand() % 201 - 100;   /* -100..100 */

    long long r1, r2, r3;
    double t1 = seconds(max_sub_cubic, a, n, &r1);
    double t2 = seconds(max_sub_quadratic, a, n, &r2);
    double t3 = seconds(max_sub_linear, a, n, &r3);
    assert(r1 == r2 && r2 == r3);
    printf("n = %d, answer = %lld\n", n, r1);
    printf("O(n^3) : %.4f s\nO(n^2) : %.4f s\nO(n)   : %.6f s\n", t1, t2, t3);
    free(a);
    return 0;
}
