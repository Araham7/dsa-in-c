/* Problem 07: Aisa matrix jismein har row sorted hai aur har row ki pehli value
 *             pichhli row ki aakhri value se badi hai. O(log(R*C)) mein search.
 * Row dar row padhne par matrix R*C values ka EK sorted array hai:
 *   flat index k  <->  cell (k / C, k % C)
 */
#include <stdio.h>
#include <assert.h>
#include "sort_check.h"

int search(int R, int C, int m[R][C], int key)
{
    int lo = 0, hi = R * C - 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        int v = m[mid / C][mid % C];
        if (v == key) return 1;
        if (v < key) lo = mid + 1; else hi = mid - 1;
    }
    return 0;
}

int main(void)
{
    int m[3][4] = { {1, 3, 5, 7}, {10, 11, 16, 20}, {23, 30, 34, 60} };
    assert(search(3, 4, m, 3) && !search(3, 4, m, 13) && search(3, 4, m, 60) && !search(3, 4, m, 0));
    for (int t = 0; t < 200; t++) {
        int R = sc_rand(1, 10), C = sc_rand(1, 10), v = 0;
        int g[R][C];
        for (int i = 0; i < R; i++) for (int j = 0; j < C; j++) { v += sc_rand(1, 3); g[i][j] = v; }
        for (int key = 0; key <= v + 1; key++) {
            int present = 0;
            for (int i = 0; i < R; i++) for (int j = 0; j < C; j++) present |= g[i][j] == key;
            assert(search(R, C, g, key) == present);
        }
    }
    printf("p07 OK\n");
    return 0;
}
