/* Problem 27: Minimum number of meeting rooms. Meetings are [start, end)
 *             (a meeting ending at 10 frees the room for one starting at 10).
 *   [[0,30],[5,10],[15,20]] -> 2
 * Sort starts and ends SEPARATELY. Sweep: two pointers over the sorted arrays.
 *   next event is a start (start < end) -> rooms++
 *   otherwise an end comes first        -> rooms--
 * Peak value of 'rooms' is the answer. O(n log n)
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "common_rand.h"

static int cmp(const void *x, const void *y) { int a = *(const int *)x, b = *(const int *)y; return (a > b) - (a < b); }

int min_rooms(const int (*m)[2], int n)
{
    int *st = malloc(n * sizeof *st), *en = malloc(n * sizeof *en);
    if (!st || !en) { free(st); free(en); return -1; }
    for (int i = 0; i < n; i++) { st[i] = m[i][0]; en[i] = m[i][1]; }
    qsort(st, n, sizeof *st, cmp);
    qsort(en, n, sizeof *en, cmp);
    int i = 0, j = 0, rooms = 0, best = 0;
    while (i < n) {
        if (st[i] < en[j]) { rooms++; i++; if (rooms > best) best = rooms; }
        else { rooms--; j++; }
    }
    free(st); free(en);
    return best;
}

int main(void)
{
    int a[][2] = { {0, 30}, {5, 10}, {15, 20} };
    assert(min_rooms(a, 3) == 2);
    int b[][2] = { {7, 10}, {2, 4} };
    assert(min_rooms(b, 2) == 1);
    int c[][2] = { {1, 5}, {5, 10} };
    assert(min_rooms(c, 2) == 1);               /* back to back: one room */

    static int r[200][2];
    for (int t = 0; t < 300; t++) {
        int n = rnd_range(1, 200);
        for (int i = 0; i < n; i++) { r[i][0] = rnd_range(0, 99); r[i][1] = rnd_range(r[i][0] + 1, 100); }
        int best = 0;
        for (int time = 0; time <= 100; time++) {          /* brute force: count at each instant */
            int c2 = 0;
            for (int i = 0; i < n; i++) c2 += (r[i][0] <= time && time < r[i][1]);
            if (c2 > best) best = c2;
        }
        assert(min_rooms((const int (*)[2])r, n) == best);
    }
    printf("p27 OK\n");
    return 0;
}
