/* Example 13: Prefix sums + hash map = theek k sum wale subarrays gino.
 *
 * Maan lo P[i] = a[0] + ... + a[i-1]  (P[0] = 0). Subarray a[l..r] ka sum P[r+1] - P[l] hai.
 * Hamein P[r+1] - P[l] == k chahiye, yaani P[l] == P[r+1] - k.
 * r ko left se right chalao, ek map rakho  prefix value -> kitni baar dekha,
 * aur jawab mein map[P - k] jodo.  NEGATIVE numbers ke saath bhi chalta hai (sliding
 * window nahi chalta).  Average O(n).
 * Asli zindagi: bank passbook. Do taareekhon ke beech kharch paisa = tab ka balance
 * minus ab ka balance. "Kya maine kabhi do entries ke beech theek 500 kharch kiye?" matlab
 * "kya maine (current + 500) ka balance pehle dekha hai?".
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <assert.h>
#include "../solutions/rnd.h"

typedef struct { long long *key; int *cnt; unsigned char *used; int cap; } CountMap;

static uint64_t mix64(uint64_t x) { x ^= x >> 33; x *= 0xff51afd7ed558ccdULL; x ^= x >> 33; return x; }
static int *slot(CountMap *m, long long k)          /* k ka counter dhoondho ya banao */
{
    uint64_t h = mix64((uint64_t)k) & (m->cap - 1);
    while (m->used[h] && m->key[h] != k) h = (h + 1) & (m->cap - 1);
    if (!m->used[h]) { m->used[h] = 1; m->key[h] = k; m->cnt[h] = 0; }
    return &m->cnt[h];
}
static int peek(const CountMap *m, long long k)
{
    for (uint64_t h = mix64((uint64_t)k) & (m->cap - 1); m->used[h]; h = (h + 1) & (m->cap - 1))
        if (m->key[h] == k) return m->cnt[h];
    return 0;
}

long long count_subarrays(const int *a, int n, long long k)
{
    CountMap m; m.cap = 16; while (m.cap < 2 * (n + 1)) m.cap *= 2;
    m.key = malloc(m.cap * sizeof(long long)); m.cnt = malloc(m.cap * sizeof(int)); m.used = calloc(m.cap, 1);
    long long P = 0, ans = 0;
    (*slot(&m, 0))++;                               /* khaali prefix */
    for (int r = 0; r < n; r++) {
        P += a[r];
        ans += peek(&m, P - k);
        (*slot(&m, P))++;
    }
    free(m.key); free(m.cnt); free(m.used);
    return ans;
}

int main(void)
{
    int a[] = {1, 1, 1};       assert(count_subarrays(a, 3, 2) == 2);
    int b[] = {1, -1, 0};      assert(count_subarrays(b, 3, 0) == 3);
    int c[800];
    for (int t = 0; t < 200; t++) {
        int n = rnd(0, 800), k = rnd(-5, 5);
        for (int i = 0; i < n; i++) c[i] = rnd(-3, 3);
        long long want = 0;
        for (int l = 0; l < n; l++) { long long s = 0; for (int r = l; r < n; r++) { s += c[r]; want += s == k; } }
        assert(count_subarrays(c, n, k) == want);
    }
    printf("prefix sum + hash OK\n");
    return 0;
}
