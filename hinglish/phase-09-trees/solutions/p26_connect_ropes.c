/* Problem 26: n ropes ko ek mein jodo. Lambai a aur b ki ropes jodne ki keemat a + b.
 *             Minimum kul keemat?   [4, 3, 2, 6] -> 29   (2+3=5, 4+5=9, 6+9=15; 5+9+15)
 * GREEDY: hamesha do SABSE CHHOTI ropes jodo (min-heap). Chhoti ropes har baad ke
 * join mein dobara chukaayi jaati hain, isliye unhe pehle jodna chahiye. (Yeh theek Huffman
 * coding ka merge step hai - Phase 11.)  Har pairing kram try karke jaancha gaya.
 */
#include <stdio.h>
#include <assert.h>
#include "heap.h"
#include "rnd.h"

long long min_cost(const int *a, int n)
{
    Heap h = {0};
    for (int i = 0; i < n; i++) heap_push(&h, a[i]);
    long long cost = 0;
    while (h.n > 1) {
        long long x = heap_pop(&h), y = heap_pop(&h);
        cost += x + y;
        heap_push(&h, x + y);
    }
    heap_free(&h);
    return cost;
}

static long long brute(long long *a, int n)            /* pehle jodne ke liye har jodi try karo */
{
    if (n <= 1) return 0;
    long long best = -1;
    for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) {
        long long b[8]; int m = 0;
        for (int t = 0; t < n; t++) if (t != i && t != j) b[m++] = a[t];
        b[m++] = a[i] + a[j];
        long long c = a[i] + a[j] + brute(b, m);
        if (best < 0 || c < best) best = c;
    }
    return best;
}

int main(void)
{
    int a[] = {4, 3, 2, 6};
    assert(min_cost(a, 4) == 29);
    int x[7]; long long y[7];
    for (int it = 0; it < 300; it++) {
        int n = rnd(1, 6);
        for (int i = 0; i < n; i++) y[i] = x[i] = rnd(1, 30);
        assert(min_cost(x, n) == brute(y, n));
    }
    printf("p26 OK\n");
    return 0;
}
