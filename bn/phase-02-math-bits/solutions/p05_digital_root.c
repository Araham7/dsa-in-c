/* সমস্যা 05: অঙ্কমূল - একটি অঙ্ক থাকা পর্যন্ত অঙ্ক যোগ করো।
 *             38 -> 3+8 = 11 -> 1+1 = 2
 * (a) লুপ  (b) O(1) সূত্র: n > 0-এ, মূল = 1 + (n - 1) % 9
 * কেন: 10 = 1 (mod 9), তাই সংখ্যাটি তার অঙ্ক-যোগফলের সাথে mod 9-এ সমশেষ।
 *      অঙ্কমূল হলো সেই ভাগশেষ, তবে 0..8-এর বদলে 1..9-এ।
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
