/*
 * 04_math_recursive.c
 * -------------------
 * Topic : Classic ganitiya recursions.
 *
 *   power(x, n)  : x^n = (x^(n/2))^2 * (n odd ho to x)      O(log n)
 *   gcd(a, b)    : gcd(b, a % b), gcd(a, 0) = a            O(log n)
 *   digit_sum(n) : n % 10 + digit_sum(n / 10)              O(digits)
 *   to_binary(n) : to_binary(n / 2) phir n % 2 print karo  (sahi kram mein print karta hai!)
 */

#include <stdio.h>
#include <assert.h>

double power(double x, long long n)
{
    if (n < 0) return 1.0 / power(x, -n);    /* x^-n = 1 / x^n */
    if (n == 0) return 1.0;
    double half = power(x, n / 2);           /* EK BAAR nikaalo aur dobara use karo */
    return (n % 2 == 0) ? half * half : half * half * x;
}

long long gcd(long long a, long long b) { return b == 0 ? a : gcd(b, a % b); }

int digit_sum(long long n) { return n == 0 ? 0 : (int)(n % 10) + digit_sum(n / 10); }

void print_binary(unsigned n)
{
    if (n > 1) print_binary(n / 2);          /* oonche bits pehle */
    putchar('0' + n % 2);
}

int main(void)
{
    printf("2^10 = %.0f, 2^-2 = %.2f, 1.5^3 = %.3f\n", power(2, 10), power(2, -2), power(1.5, 3));
    assert(power(2, 10) == 1024 && power(2, -2) == 0.25);
    printf("gcd(84, 36) = %lld\n", gcd(84, 36));
    assert(gcd(84, 36) == 12);
    printf("digit_sum(98765) = %d\n", digit_sum(98765));
    printf("37 in binary = ");
    print_binary(37);
    printf("\n");
    return 0;
}
