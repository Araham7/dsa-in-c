/* Problem 02: Recursively (a) digits gino, (b) digits jodo, (c) number ulto,
 *             (d) check karo ki number ke digits non-decreasing kram mein hain.
 *   reverse ek ACCUMULATOR wala helper use karta hai: rev(n, acc) = rev(n/10, acc*10 + n%10)
 *   (accumulator "call ke baad ka kaam" ko tail recursion mein badal deta hai)
 */
#include <stdio.h>
#include <assert.h>

int count_digits(long long n) { return n < 10 ? 1 : 1 + count_digits(n / 10); }
int sum_digits(long long n)   { return n == 0 ? 0 : (int)(n % 10) + sum_digits(n / 10); }
long long rev_acc(long long n, long long acc) { return n == 0 ? acc : rev_acc(n / 10, acc * 10 + n % 10); }
long long reverse_num(long long n) { return rev_acc(n, 0); }
int non_decreasing(long long n)        /* aakhri do digits compare karo, phir recurse */
{
    if (n < 10) return 1;
    return (n / 10) % 10 <= n % 10 && non_decreasing(n / 10);
}

int main(void)
{
    assert(count_digits(0) == 1 && count_digits(98765) == 5);
    assert(sum_digits(98765) == 35);
    assert(reverse_num(1200) == 21 && reverse_num(12345) == 54321);
    assert(non_decreasing(112359) && !non_decreasing(1243));
    for (long long n = 0; n < 100000; n += 37) {
        long long r = 0, t = n; int s = 0, c = 0;
        do { r = r * 10 + t % 10; s += t % 10; c++; t /= 10; } while (t);
        assert(reverse_num(n) == r && sum_digits(n) == s && count_digits(n) == c);
    }
    printf("p02 OK\n");
    return 0;
}
