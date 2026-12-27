/* Problem 23: Merge k sorted arrays into one sorted array.
 *   (a) naive: append everything and sort            O(N log N)
 *   (b) divide and conquer: merge pairs of arrays, like merge sort's upper
 *       levels: arrays 0..k-1 -> merge halves recursively.    O(N log k)
 * (Phase 9 does it with a min-heap, also O(N log k).)
 */
#include <stdio.h>
#include <assert.h>
#include "sort_check.h"

typedef struct { int *data; int n; } Arr;

static Arr merge2(Arr x, Arr y)
{
    Arr r = { malloc((x.n + y.n + 1) * sizeof(int)), x.n + y.n };
    if (!r.data) exit(1);
    int i = 0, j = 0, k = 0;
    while (i < x.n && j < y.n) r.data[k++] = x.data[i] <= y.data[j] ? x.data[i++] : y.data[j++];
    while (i < x.n) r.data[k++] = x.data[i++];
    while (j < y.n) r.data[k++] = y.data[j++];
    return r;
}

/* merges lists[lo..hi]; returns a NEW array (caller frees) */
Arr merge_k(Arr *lists, int lo, int hi)
{
    if (lo == hi) {                                   /* copy so the caller can always free the result */
        Arr c = { malloc((lists[lo].n + 1) * sizeof(int)), lists[lo].n };
        if (!c.data) exit(1);
        memcpy(c.data, lists[lo].data, lists[lo].n * sizeof(int));
        return c;
    }
    int mid = lo + (hi - lo) / 2;
    Arr L = merge_k(lists, lo, mid), R = merge_k(lists, mid + 1, hi);
    Arr M = merge2(L, R);
    free(L.data); free(R.data);
    return M;
}

int main(void)
{
    for (int t = 0; t < 100; t++) {
        int k = sc_rand(1, 20), total = 0;
        Arr lists[20];
        int all[20 * 50];
        for (int i = 0; i < k; i++) {
            lists[i].n = sc_rand(0, 50);
            lists[i].data = malloc((lists[i].n + 1) * sizeof(int));
            if (!lists[i].data) return 1;
            for (int j = 0; j < lists[i].n; j++) all[total++] = lists[i].data[j] = sc_rand(-100, 100);
            qsort(lists[i].data, lists[i].n, sizeof(int), sc_cmp);
        }
        Arr m = merge_k(lists, 0, k - 1);
        assert(m.n == total && sc_same_as_qsort(all, m.data, total));
        free(m.data);
        for (int i = 0; i < k; i++) free(lists[i].data);
    }
    printf("p23 OK\n");
    return 0;
}
