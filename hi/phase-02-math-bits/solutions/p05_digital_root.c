/* प्रश्न 05: अंकीय मूल - एक अंक बचने तक अंक जोड़ते रहें।
 *             38 -> 3+8 = 11 -> 1+1 = 2
 * (a) लूप  (b) O(1) सूत्र: n > 0 के लिए, मूल = 1 + (n - 1) % 9
 * क्यों: 10 = 1 (mod 9), इसलिए संख्या अपने अंकों के योग के mod 9 सर्वांगसम है।
 *      अंकीय मूल वही शेषफल है, पर 0..8 की जगह 1..9 में।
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
