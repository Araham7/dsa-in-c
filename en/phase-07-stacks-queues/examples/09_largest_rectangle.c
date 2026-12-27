/*
 * 09_largest_rectangle.c
 * ----------------------
 * Topic : Largest rectangle in a histogram - the showcase of the monotonic stack.
 *
 *   heights [2 1 5 6 2 3] -> 10 (bars 5 and 6, width 2)
 *
 * For each bar, the biggest rectangle using its FULL height extends left and
 * right until a SHORTER bar. Keep a stack of indices with INCREASING heights.
 * When a shorter bar arrives at i, pop bar j: its right limit is i, its left
 * limit is the new top of the stack -> width = i - top - 1.
 * Append a height-0 bar at the end to flush the stack. O(n).
 */

#include <stdio.h>
#include <assert.h>

long long largest_rectangle(const int *h, int n)
{
    int st[2000], top = 0;
    long long best = 0;
    for (int i = 0; i <= n; i++) {
        int cur = (i == n) ? 0 : h[i];                    /* sentinel bar */
        while (top && h[st[top - 1]] >= cur) {
            int j = st[--top];
            int left = top ? st[top - 1] : -1;           /* previous smaller bar */
            long long area = (long long)h[j] * (i - left - 1);
            if (area > best) best = area;
        }
        st[top++] = i;
    }
    return best;
}

int main(void)
{
    int h[] = {2, 1, 5, 6, 2, 3};
    printf("largest rectangle = %lld\n", largest_rectangle(h, 6));
    assert(largest_rectangle(h, 6) == 10);

    int r[300];
    unsigned s = 7;
    for (int t = 0; t < 200; t++) {
        int n = t % 300;
        for (int i = 0; i < n; i++) { s = s * 1103515245u + 12345u; r[i] = (int)(s >> 16) % 20; }
        long long best = 0;
        for (int i = 0; i < n; i++) {                     /* brute force: every (i, j) range */
            int mn = r[i];
            for (int j = i; j < n; j++) { if (r[j] < mn) mn = r[j]; if ((long long)mn * (j - i + 1) > best) best = (long long)mn * (j - i + 1); }
        }
        assert(largest_rectangle(r, n) == best);
    }
    return 0;
}
