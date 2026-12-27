/* Problem 05: Digital root - repeatedly sum digits until one digit remains.
 *             38 -> 3+8 = 11 -> 1+1 = 2
 * (a) loop  (b) O(1) formula: for n > 0, root = 1 + (n - 1) % 9
 * Why: 10 = 1 (mod 9), so a number is congruent to its digit sum mod 9.
 *      The digital root is that remainder, but in 1..9 instead of 0..8.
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
