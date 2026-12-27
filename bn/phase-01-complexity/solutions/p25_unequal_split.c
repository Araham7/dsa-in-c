/* সমস্যা 25: T(n) = T(n/3) + T(2n/3) + n, n < 3-এ T(n) = 1।
 * রিকার্শন ট্রি: প্রতিটি পূর্ণ স্তরের যোগফল n; সবচেয়ে লম্বা পথে
 * log_{3/2} n স্তর  ->  Theta(n log n)।  (মাস্টার থিওরেম এটা সামলাতে পারে না।)
 * যাচাই: T(n) / (n log2 n) মোটামুটি ধ্রুবক থাকা উচিত।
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
        if (prev) assert(fabs(r - prev) < 0.15);   /* একটা ধ্রুবকে স্থির হয় */
        prev = r;
    }
    printf("p25 OK\n");
    return 0;
}
