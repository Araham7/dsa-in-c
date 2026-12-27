/*
 * 01_counting_operations.c
 * ------------------------
 * Topic : Measuring an algorithm by COUNTING basic operations instead of seconds.
 *
 * Seconds depend on the machine, the compiler and what else is running.
 * The NUMBER of basic steps depends only on the algorithm and the input size n.
 * We add a global counter 'ops' and increase it once per basic step.
 */

#include <stdio.h>

static long long ops = 0;   /* global step counter */

/* Sum of an array: one addition per element -> n steps -> O(n) */
long long sum_array(const int *a, int n)
{
    long long s = 0;
    for (int i = 0; i < n; i++) {
        s += a[i];
        ops++;              /* count the basic operation */
    }
    return s;
}

/* Count pairs (i, j), i < j, with a[i] + a[j] == target.
   Inner loop runs (n-1) + (n-2) + ... + 1 = n(n-1)/2 times -> O(n^2) */
int count_pairs(const int *a, int n, int target)
{
    int c = 0;
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++) {
            ops++;
            if (a[i] + a[j] == target) c++;
        }
    return c;
}

/* Constant work regardless of n -> O(1) */
int first_plus_last(const int *a, int n)
{
    ops++;
    return a[0] + a[n - 1];
}

int main(void)
{
    static int a[4000];
    for (int i = 0; i < 4000; i++) a[i] = i % 10;

    printf("%8s %14s %14s %14s\n", "n", "O(1) ops", "O(n) ops", "O(n^2) ops");
    for (int n = 500; n <= 4000; n *= 2) {
        long long o1, on, on2;
        ops = 0; first_plus_last(a, n); o1 = ops;
        ops = 0; sum_array(a, n);       on = ops;
        ops = 0; count_pairs(a, n, 9);  on2 = ops;
        printf("%8d %14lld %14lld %14lld\n", n, o1, on, on2);
    }
    printf("\nObserve: doubling n -> O(1) same, O(n) doubles, O(n^2) becomes 4x.\n");
    return 0;
}
