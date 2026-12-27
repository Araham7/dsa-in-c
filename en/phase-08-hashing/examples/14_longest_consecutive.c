/* Example 14: Longest consecutive sequence in an UNSORTED array, in O(n).
 *   [100, 4, 200, 1, 3, 2] -> 4   (1, 2, 3, 4)
 * Sorting gives O(n log n). With a hash set:
 *   put all numbers in the set; a number x STARTS a run only if x-1 is NOT in the
 *   set. From each start, walk x+1, x+2, ... while present.
 * Each number is visited at most twice (once in the outer loop, once in a walk) -> O(n).
 * Real life: finding the longest streak of consecutive roll numbers present in class.
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <assert.h>
#include "../solutions/rnd.h"

typedef struct { int *key; unsigned char *used; int cap; } Set;
static uint32_t mix(uint32_t x) { x ^= x >> 16; x *= 0x7feb352du; x ^= x >> 15; x *= 0x846ca68bu; x ^= x >> 16; return x; }
static int has(const Set *s, int x) { for (uint32_t h = mix((uint32_t)x) & (s->cap - 1); s->used[h]; h = (h + 1) & (s->cap - 1)) if (s->key[h] == x) return 1; return 0; }
static void add(Set *s, int x) { uint32_t h = mix((uint32_t)x) & (s->cap - 1); while (s->used[h]) { if (s->key[h] == x) return; h = (h + 1) & (s->cap - 1); } s->used[h] = 1; s->key[h] = x; }

int longest_consecutive(const int *a, int n)
{
    Set s; s.cap = 16; while (s.cap < 2 * n) s.cap *= 2;
    s.key = malloc(s.cap * sizeof(int)); s.used = calloc(s.cap, 1);
    for (int i = 0; i < n; i++) add(&s, a[i]);
    int best = 0;
    for (int i = 0; i < n; i++) {
        if (a[i] != INT32_MIN && has(&s, a[i] - 1)) continue;   /* not the start of a run */
        int len = 1;
        while (a[i] + len != INT32_MIN && (long long)a[i] + len <= INT32_MAX && has(&s, a[i] + len)) len++;
        if (len > best) best = len;
    }
    free(s.key); free(s.used);
    return best;
}

static int cmp(const void *x, const void *y) { int a = *(const int *)x, b = *(const int *)y; return (a > b) - (a < b); }

int main(void)
{
    int a[] = {100, 4, 200, 1, 3, 2};
    assert(longest_consecutive(a, 6) == 4);
    int b[2000], c[2000];
    for (int t = 0; t < 300; t++) {
        int n = rnd(0, 2000);
        for (int i = 0; i < n; i++) c[i] = b[i] = rnd(-1500, 1500);
        qsort(c, n, sizeof(int), cmp);              /* reference: sort, then scan */
        int best = n ? 1 : 0, run = 1;
        for (int i = 1; i < n; i++) { if (c[i] == c[i - 1]) continue; run = c[i] == c[i - 1] + 1 ? run + 1 : 1; if (run > best) best = run; }
        assert(longest_consecutive(b, n) == best);
    }
    printf("longest consecutive OK\n");
    return 0;
}
