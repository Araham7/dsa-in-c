/*
 * 06_timing_clock.c
 * -----------------
 * Topic : Measuring real running time with clock(), and the DOUBLING EXPERIMENT.
 *
 * Doubling experiment: run with n, 2n, 4n ... and look at the ratio
 *   time(2n) / time(n):
 *     ~1  -> O(1) or O(log n)
 *     ~2  -> O(n)          (slightly more than 2 -> O(n log n))
 *     ~4  -> O(n^2)
 *     ~8  -> O(n^3)
 * This lets you GUESS the complexity of code you didn't write.
 *
 * Run QUICK=1 ./prog for smaller sizes.
 * Tip: compile with -O2 for realistic timings.
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

static volatile long long sink;   /* volatile: stops the compiler deleting our loops */

void linear_work(int n)    { long long s = 0; for (int i = 0; i < n; i++) s += i; sink = s; }
void quadratic_work(int n) { long long s = 0; for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) s += i ^ j; sink = s; }

double time_it(void (*f)(int), int n)
{
    clock_t start = clock();                    /* processor time used so far */
    f(n);
    clock_t end = clock();
    return (double)(end - start) / CLOCKS_PER_SEC;   /* seconds */
}

void experiment(const char *name, void (*f)(int), int n0, int rounds)
{
    printf("\n%s\n%10s %12s %8s\n", name, "n", "seconds", "ratio");
    double prev = 0;
    for (int r = 0, n = n0; r < rounds; r++, n *= 2) {
        double t = time_it(f, n);
        if (prev > 0.0005) printf("%10d %12.5f %8.2f\n", n, t, t / prev);
        else               printf("%10d %12.5f %8s\n", n, t, "-");
        prev = t;
    }
}

int main(void)
{
    int quick = getenv("QUICK") != NULL;
    experiment("O(n) loop:",   linear_work,    quick ? 1000000 : 8000000, quick ? 3 : 5);
    experiment("O(n^2) loop:", quadratic_work, quick ? 250 : 1000,        quick ? 3 : 5);
    printf("\nRatios near 2 for O(n) and near 4 for O(n^2) (timings are noisy for tiny n).\n");
    return 0;
}
