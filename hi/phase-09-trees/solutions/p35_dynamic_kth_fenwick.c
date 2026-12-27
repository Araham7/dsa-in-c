/* प्रश्न 35: 1..N में मानों का multiset insert, erase और "k-वाँ सबसे छोटा" के साथ,
 *             सब O(log N) में COUNTS के Fenwick tree से।
 * Tree पर BINARY LIFTING से k-वाँ सबसे छोटा (prefix() पर binary search नहीं):
 *   pos = 0; step = सबसे बड़ी power of two से 1 तक:
 *       if pos + step <= N and bit[pos + step] < k: pos += step; k -= bit[pos]
 *   उत्तर = pos + 1
 * हर bit[pos + step] ठीक अगले 'step' मान cover करता है, इसलिए हम ऐसे पूरे
 * blocks छोड़ देते हैं जिनमें k से कम तत्व हैं।  Sorted reference से जाँचा गया।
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
