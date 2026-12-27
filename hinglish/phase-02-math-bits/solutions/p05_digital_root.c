/* Problem 05: Digital root - ek digit bachne tak digits jodte raho.
 *             38 -> 3+8 = 11 -> 1+1 = 2
 * (a) loop  (b) O(1) formula: n > 0 ke liye, root = 1 + (n - 1) % 9
 * Kyun: 10 = 1 (mod 9), isliye number apne digits ke jod ke mod 9 congruent hai.
 *      Digital root wahi remainder hai, par 0..8 ki jagah 1..9 mein.
 */
#include <stdio.h>
#include <assert.h>

int root_loop(long long n)
{
    while (n >= 10) {
        long long s = 0;
        while (n > 0) { s += n % 10; n /= 10; }
        n = s;
    }
    return (int)n;
}

int root_formula(long long n) { return n == 0 ? 0 : (int)(1 + (n - 1) % 9); }

int main(void)
{
    for (long long n = 0; n <= 200000; n++) assert(root_loop(n) == root_formula(n));
    assert(root_formula(38) == 2);
    assert(root_formula(999999999999LL) == 9);
    printf("p05 OK\n");
    return 0;
}
