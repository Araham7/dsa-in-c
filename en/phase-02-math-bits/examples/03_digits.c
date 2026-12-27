/*
 * 03_digits.c
 * -----------
 * Topic : Working with the digits of a number using % 10 and / 10.
 *
 *   n % 10  -> last digit           1234 % 10 = 4
 *   n / 10  -> remove last digit    1234 / 10 = 123
 * A loop "while (n > 0) { d = n % 10; n /= 10; }" visits every digit
 * from right to left. It runs (number of digits) = floor(log10 n) + 1 times
 * -> O(log n).
 */

#include <stdio.h>
#include <assert.h>

int count_digits(long long n)
{
    if (n == 0) return 1;
    if (n < 0) n = -n;
    int c = 0;
    while (n > 0) { c++; n /= 10; }
    return c;
}

int digit_sum(long long n)
{
    if (n < 0) n = -n;
    int s = 0;
    while (n > 0) { s += n % 10; n /= 10; }
    return s;
}

long long reverse_number(long long n)        /* 1200 -> 21 */
{
    long long r = 0;
    while (n > 0) {
        r = r * 10 + n % 10;                 /* append last digit of n to r */
        n /= 10;
    }
    return r;
}

int is_palindrome_number(long long n)        /* 12321 -> yes */
{
    return n >= 0 && reverse_number(n) == n;
}

/* Armstrong number: sum of (digit ^ number_of_digits) equals the number.
   153 = 1^3 + 5^3 + 3^3 */
int is_armstrong(int n)
{
    int k = count_digits(n), sum = 0, t = n;
    while (t > 0) {
        int d = t % 10, p = 1;
        for (int i = 0; i < k; i++) p *= d;  /* d^k */
        sum += p;
        t /= 10;
    }
    return sum == n;
}

int main(void)
{
    printf("count_digits(98765) = %d\n", count_digits(98765));
    printf("digit_sum(98765)    = %d\n", digit_sum(98765));
    printf("reverse(1200)       = %lld\n", reverse_number(1200));
    printf("12321 palindrome?   = %d\n", is_palindrome_number(12321));
    printf("Armstrong numbers below 1000: ");
    for (int i = 1; i < 1000; i++)
        if (is_armstrong(i)) printf("%d ", i);
    printf("\n");

    /* Dry run of reverse_number(123):
         r = 0*10 + 3 = 3,   n = 12
         r = 3*10 + 2 = 32,  n = 1
         r = 32*10 + 1 = 321, n = 0  -> stop */
    assert(reverse_number(123) == 321);
    assert(count_digits(0) == 1 && count_digits(-450) == 3);
    return 0;
}
