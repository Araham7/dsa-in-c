/* Problem 25: T(n) = T(n/3) + T(2n/3) + n, n < 3 ke liye T(n) = 1.
 * Recursion tree: har poora level n jodta hai; sabse lambe raaste mein
 * log_{3/2} n levels hain  ->  Theta(n log n).  (Master Theorem ise nahi sambhal sakta.)
 * Jaanch: T(n) / (n log2 n) lagbhag constant rehna chahiye.
 */
#include <stdio.h>
#include <math.h>
#include <assert.h>

#define MAXN 3000000
static double memo[MAXN + 1];

double T(int n)
{
    if (n < 3) return 1;
    if (memo[n] != 0) return memo[n];
    return memo[n] = T(n / 3) + T(2 * n / 3) + n;
}

int main(void)
{
    double prev = 0;
    for (int n = 1000; n <= MAXN; n *= 3) {
        double r = T(n) / (n * log2(n));
        printf("n=%8d  T(n)/(n log2 n) = %.4f\n", n, r);
        if (prev) assert(fabs(r - prev) < 0.15);   /* ek constant par tik jaata hai */
        prev = r;
    }
    printf("p25 OK\n");
    return 0;
}
