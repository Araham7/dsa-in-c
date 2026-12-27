/* Problem 01: Integer ke digits gino (0 aur negatives samet)
 *             (a) loop se, (b) log10 se, aur samjhao (b) risky kyun hai.
 * Loop: O(digits ki sankhya) = O(log n).
 * log10: n > 0 ke liye digits = floor(log10(n)) + 1. Floating point 10 ki
 *        powers ke paas ki values par galat ho sakta hai jab n bahut bada ho (> 2^53), isliye loop zyada safe hai.
 */
#include <stdio.h>
#include <math.h>
#include <assert.h>

int digits_loop(long long n)
{
    if (n == 0) return 1;
    int c = 0;
    while (n != 0) { n /= 10; c++; }   /* negatives ke liye bhi chalta hai (0 ki taraf truncate) */
    return c;
}

int digits_log(long long n)
{
    if (n == 0) return 1;
    if (n < 0) n = -n;
    return (int)floor(log10((double)n)) + 1;
}

int main(void)
{
    long long t[] = {0, 7, -45, 1000, 999999, 123456789012LL};
    int e[] = {1, 1, 2, 4, 6, 12};
    for (int i = 0; i < 6; i++) {
        assert(digits_loop(t[i]) == e[i]);
        assert(digits_log(t[i]) == e[i]);
    }
    printf("p01 OK\n");
    return 0;
}
