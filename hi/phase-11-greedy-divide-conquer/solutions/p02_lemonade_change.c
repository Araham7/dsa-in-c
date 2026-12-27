/* प्रश्न 02: Lemonade 5 की है। Customers एक-एक करके क्रम में 5, 10 या 20 से pay करते हैं;
 *             आप बिना पैसों के शुरू करते हैं। क्या आप सबको सटीक छुट्टा दे सकते हैं?
 * Greedy: 20 के लिए, 5 + 5 + 5 की जगह 10 + 5 देना पसंद करें - fives ज़्यादा काम के हैं
 * (10 का छुट्टा देने का यही एक तरीका हैं)।
 * ऐसे brute force से जाँचा जो हर 20 का छुट्टा देने के दोनों तरीके खोजता है।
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
            if (ten && five) { ten--; five--; }        /* fives रखें */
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
