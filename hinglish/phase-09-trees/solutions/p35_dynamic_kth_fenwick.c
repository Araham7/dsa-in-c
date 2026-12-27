/* Problem 35: 1..N mein values ka multiset insert, erase aur "k-th smallest" ke saath,
 *             sab O(log N) mein COUNTS ke Fenwick tree se.
 * Tree par BINARY LIFTING se k-th smallest (prefix() par binary search nahi):
 *   pos = 0; step = sabse badi power of two se 1 tak:
 *       if pos + step <= N and bit[pos + step] < k: pos += step; k -= bit[pos]
 *   jawab = pos + 1
 * Har bit[pos + step] theek agle 'step' values cover karta hai, isliye hum aise poore
 * blocks chhod dete hain jinmein k se kam elements hain.  Sorted reference se jaancha gaya.
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "rnd.h"

#define N 4096
static int bit[N + 1], LOGN;

void ins(int v, int c) { for (; v <= N; v += v & -v) bit[v] += c; }   /* c = +1 insert, -1 erase */
int kth(int k)
{
    int pos = 0;
    for (int step = 1 << LOGN; step; step >>= 1)
        if (pos + step <= N && bit[pos + step] < k) { pos += step; k -= bit[pos]; }
    return pos + 1;
}

int main(void)
{
    LOGN = 0;
    while ((1 << (LOGN + 1)) <= N) LOGN++;
    static int cnt[N + 1];
    int total = 0;
    for (int it = 0; it < 100000; it++) {
        int v = rnd(1, N);
        if (rnd(0, 2) || cnt[v] == 0) { ins(v, 1); cnt[v]++; total++; }
        else { ins(v, -1); cnt[v]--; total--; }
        if (total && it % 7 == 0) {
            int k = rnd(1, total), want = 0, acc = 0;
            for (int x = 1; x <= N; x++) { acc += cnt[x]; if (acc >= k) { want = x; break; } }
            assert(kth(k) == want);
        }
    }
    printf("p35 OK\n");
    return 0;
}
