/* Problem 02: Lemonade costs 5. Customers pay with 5, 10 or 20 one at a time, in
 *             order; you start with no money. Can you give everyone exact change?
 * Greedy: for a 20, prefer giving 10 + 5 over 5 + 5 + 5 - fives are more useful
 * (they're the only way to change a 10).
 * Checked against brute force that explores BOTH ways of changing every 20.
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
            if (ten && five) { ten--; five--; }        /* keep the fives */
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
