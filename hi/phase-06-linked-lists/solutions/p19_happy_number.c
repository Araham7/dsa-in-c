/* प्रश्न 19: Happy number: n को बार-बार उसके अंकों के वर्गों के योग से
 *             बदलें। 1 तक पहुँचे तो संख्या happy है; वरना आप हमेशा एक cycle में
 *             loop करते रहें (जिसमें 1 कभी नहीं होता)।  19 -> 82 -> 68 -> 100 -> 1
 * Sequence एक implicit linked list है (n -> next(n)); O(1) मेमोरी से cycle
 * detect करने के लिए Floyd इस्तेमाल करें। Visited ऐरे से मिलान किया।
 */
#include <assert.h>
#include <string.h>
#include "list_util.h"

static int next(int n) { int s = 0; while (n) { int d = n % 10; s += d * d; n /= 10; } return s; }

int is_happy(int n)
{
    int slow = n, fast = next(n);
    while (fast != 1 && slow != fast) { slow = next(slow); fast = next(next(fast)); }
    return fast == 1;
}

int happy_visited(int n)
{
    static char seen[1000];
    memset(seen, 0, sizeof seen);
    while (n != 1) {
        if (n < 1000) { if (seen[n]) return 0; seen[n] = 1; }
        n = next(n);
    }
    return 1;
}

int main(void)
{
    assert(is_happy(19) && !is_happy(2) && is_happy(1) && is_happy(7));
    int count = 0;
    for (int n = 1; n <= 100000; n++) { assert(is_happy(n) == happy_visited(n)); count += is_happy(n); }
    printf("happy numbers up to 100000: %d\np19 OK\n", count);
    return 0;
}
