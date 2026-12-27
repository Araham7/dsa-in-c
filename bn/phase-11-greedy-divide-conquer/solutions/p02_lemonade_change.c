/* সমস্যা 02: Lemonade-এর দাম 5। Customer একে একে ক্রমে 5, 10 বা 20 দিয়ে দেয়;
 *             তুমি টাকা ছাড়া শুরু করো। সবাইকে ঠিক খুচরো দিতে পারবে?
 * Greedy: 20-এর জন্য 5 + 5 + 5-এর বদলে 10 + 5 দেওয়া পছন্দ করো - পাঁচ বেশি কাজের
 * (10-এর খুচরো দেওয়ার এটাই একমাত্র উপায়)।
 * এমন brute force দিয়ে যাচাই যা প্রতিটি 20-এর খুচরোর দুটি উপায়ই খোঁজে।
 */
#include <stdio.h>
#include <assert.h>
#include "rnd.h"

int lemonade(const int *bills, int n)
{
    int five = 0, ten = 0;
    for (int i = 0; i < n; i++) {
        if (bills[i] == 5) five++;
        else if (bills[i] == 10) { if (!five) return 0; five--; ten++; }
        else {
            if (ten && five) { ten--; five--; }        /* পাঁচ রাখো */
            else if (five >= 3) five -= 3;
            else return 0;
        }
    }
    return 1;
}

static int brute(const int *b, int n, int i, int five, int ten)
{
    if (i == n) return 1;
    if (b[i] == 5) return brute(b, n, i + 1, five + 1, ten);
    if (b[i] == 10) return five && brute(b, n, i + 1, five - 1, ten + 1);
    return (ten && five && brute(b, n, i + 1, five - 1, ten - 1)) || (five >= 3 && brute(b, n, i + 1, five - 3, ten));
}

int main(void)
{
    int a[] = {5, 5, 5, 10, 20}, b[] = {5, 5, 10, 10, 20};
    assert(lemonade(a, 5) && !lemonade(b, 5));
    int x[20];
    for (int it = 0; it < 20000; it++) {
        int n = rnd(0, 18);
        for (int i = 0; i < n; i++) { int r = rnd(0, 9); x[i] = r < 5 ? 5 : r < 8 ? 10 : 20; }
        assert(lemonade(x, n) == brute(x, n, 0, 0, 0));
    }
    printf("p02 OK\n");
    return 0;
}
