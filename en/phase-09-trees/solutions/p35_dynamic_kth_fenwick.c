/* Problem 35: A multiset of values in 1..N with insert, erase and "k-th smallest",
 *             all O(log N) using a Fenwick tree of COUNTS.
 * k-th smallest by BINARY LIFTING on the tree (no binary search over prefix()):
 *   pos = 0; for step = highest power of two down to 1:
 *       if pos + step <= N and bit[pos + step] < k: pos += step; k -= bit[pos]
 *   answer = pos + 1
 * Each bit[pos + step] covers exactly the next 'step' values, so we skip whole
 * blocks that hold fewer than k elements.  Checked against a sorted reference.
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
