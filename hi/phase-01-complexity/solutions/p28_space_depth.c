/* प्रश्न 28: हर फ़ंक्शन की समय और स्पेस जटिलता बताएँ, फिर
 *             अधिकतम रिकर्शन गहराई मापें।
 *   (a) print_down(n): n प्रिंट करता है, print_down(n-1) बुलाता है   समय O(n),   जगह O(n)
 *   (b) halve(n):     halve(n/2) बुलाता है                समय O(log n), जगह O(log n)
 *   (c) fib(n):       fib(n-1) + fib(n-2) बुलाता है       समय O(phi^n), जगह O(n)
 *       -> किसी भी समय कॉल ट्री का सिर्फ़ एक रास्ता स्टैक पर होता है,
 *          इसलिए सबसे गहरा स्टैक n फ़्रेम का है भले ही ~phi^n कॉल हों।
 */
#include <stdio.h>
#include <assert.h>

static int depth, maxd;
#define ENTER() do { if (++depth > maxd) maxd = depth; } while (0)
#define LEAVE() (depth--)

void down(int n)  { ENTER(); if (n > 0) down(n - 1); LEAVE(); }
void halve(int n) { ENTER(); if (n > 1) halve(n / 2); LEAVE(); }
long long fib(int n) { ENTER(); long long r = n < 2 ? n : fib(n - 1) + fib(n - 2); LEAVE(); return r; }

int main(void)
{
    depth = maxd = 0; down(5000);     assert(maxd == 5001);
    printf("down(5000)   max depth %d\n", maxd);
    depth = maxd = 0; halve(1 << 20); assert(maxd == 21);
    printf("halve(2^20)  max depth %d\n", maxd);
    depth = maxd = 0; fib(25);        assert(maxd == 25);
    printf("fib(25)      max depth %d (but ~250,000 calls)\n", maxd);
    printf("p28 OK\n");
    return 0;
}
