/* সমস্যা 19: Happy number: n-কে বারবার তার অঙ্কের বর্গের যোগফল দিয়ে
 *             বদলাও। 1-এ পৌঁছালে সংখ্যাটি happy; নইলে চিরকাল একটি cycle-এ
 *             loop করো (যাতে 1 কখনো নেই)।  19 -> 82 -> 68 -> 100 -> 1
 * Sequence একটি implicit linked list (n -> next(n)); O(1) মেমরিতে cycle
 * শনাক্তে Floyd ব্যবহার করো। Visited অ্যারে দিয়ে মিলিয়ে দেখা।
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
