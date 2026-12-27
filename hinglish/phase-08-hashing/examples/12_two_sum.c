/* Example 12: Two Sum - classic "complement lookup" pattern.
 *
 * i < j dhoondho jahan a[i] + a[j] == target.
 *   brute force:   do loops, O(n^2)
 *   sort + 2 ptrs: O(n log n), par original indices kho jaate hain jab tak jodiyan sort na karo
 *   hash map:      EK pass. Har x ke liye, poocho "kya maine target - x pehle dekha hai?"
 *                  phir x -> index rakho.  Average O(n).
 * Asli zindagi: party mein tum aise logon ki jodi banana chahte ho jinki umar milkar 50 ho; jaise
 * har insaan aata hai woh apni likhne se pehle board par "50 - meri umar" dekhta hai.
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <assert.h>
#include "../solutions/rnd.h"

typedef struct { long long *key; int *val; unsigned char *used; int cap; } Map;

static uint64_t mix64(uint64_t x) { x ^= x >> 33; x *= 0xff51afd7ed558ccdULL; x ^= x >> 33; return x; }

int two_sum(const int *a, int n, int target, int *i_out, int *j_out)
{
    Map m; m.cap = 16; while (m.cap < 2 * n) m.cap *= 2;
    m.key = malloc(m.cap * sizeof(long long)); m.val = malloc(m.cap * sizeof(int)); m.used = calloc(m.cap, 1);
    int found = 0;
    for (int j = 0; j < n && !found; j++) {
        long long need = (long long)target - a[j];  /* long long: koi overflow nahi */
        for (uint64_t h = mix64((uint64_t)need) & (m.cap - 1); m.used[h]; h = (h + 1) & (m.cap - 1))
            if (m.key[h] == need) { *i_out = m.val[h]; *j_out = j; found = 1; break; }
        if (found) break;
        uint64_t h = mix64((uint64_t)(long long)a[j]) & (m.cap - 1);
        while (m.used[h] && m.key[h] != a[j]) h = (h + 1) & (m.cap - 1);
        if (!m.used[h]) { m.used[h] = 1; m.key[h] = a[j]; m.val[h] = j; }   /* value ka PEHLA index rakho */
    }
    free(m.key); free(m.val); free(m.used);
    return found;
}

int main(void)
{
    int a[] = {2, 7, 11, 15}, i, j;
    assert(two_sum(a, 4, 9, &i, &j) && i == 0 && j == 1);
    int b[] = {3, 3};
    assert(two_sum(b, 2, 6, &i, &j) && i == 0 && j == 1);
    int c[3000];
    for (int t = 0; t < 300; t++) {
        int n = rnd(0, 3000), target = rnd(-100, 100);
        for (int k = 0; k < n; k++) c[k] = rnd(-1000, 1000);
        int exists = 0;
        for (int x = 0; x < n && !exists; x++) for (int y = x + 1; y < n; y++) if (c[x] + c[y] == target) { exists = 1; break; }
        int got = two_sum(c, n, target, &i, &j);
        assert(got == exists);
        if (got) assert(i < j && c[i] + c[j] == target);
    }
    printf("two sum OK\n");
    return 0;
}
