/* Problem 28: n x n matrix ko IN PLACE 90 degree clockwise ghumao, layer dar
 *             layer 4-way swaps se (transpose nahi).
 *   Har layer aur har offset ke liye, chaar cells ek chakra mein ghoomte hain:
 *     top -> right -> bottom -> left -> top
 *     tmp = top; top = left; left = bottom; bottom = right; right = tmp
 * "out[j][n-1-i] = in[i][j]" se check kiya.
 */
#include <stdio.h>
#include <assert.h>
#include "common_rand.h"

void rotate(int n, int m[n][n])
{
    for (int layer = 0; layer < n / 2; layer++) {
        int first = layer, last = n - 1 - layer;
        for (int i = first; i < last; i++) {
            int off = i - first;
            int top = m[first][i];
            m[first][i]          = m[last - off][first];   /* left   -> top    */
            m[last - off][first] = m[last][last - off];    /* bottom -> left   */
            m[last][last - off]  = m[i][last];             /* right  -> bottom */
            m[i][last]           = top;                    /* top    -> right  */
        }
    }
}

int main(void)
{
    for (int n = 1; n <= 9; n++) {
        int copy[9][9], want[9][9];
        int a[n][n];
        for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) a[i][j] = copy[i][j] = rnd_range(0, 99);
        for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) want[j][n - 1 - i] = copy[i][j];
        rotate(n, a);
        for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) assert(a[i][j] == want[i][j]);
    }
    printf("p28 OK\n");
    return 0;
}
