/* Problem 11: Container with most water. Lines of height h[i] at x = i.
 *   Pick two lines; water = min(h[l], h[r]) * (r - l). Maximise.
 *   [1,8,6,2,5,4,8,3,7] -> 49 (lines at 1 and 8: min(8,7) * 7)
 * Two pointers from the ends. Always move the SHORTER line inward:
 *   the area with the shorter line as one side can only get worse if we keep it
 *   (width shrinks and the height is capped by that short line), so drop it.
 */
#include <stdio.h>
#include <assert.h>
#include "common_rand.h"

long long max_area(const int *h, int n)
{
    int l = 0, r = n - 1;
    long long best = 0;
    while (l < r) {
        int hh = h[l] < h[r] ? h[l] : h[r];
        long long area = (long long)hh * (r - l);
        if (area > best) best = area;
        if (h[l] < h[r]) l++; else r--;
    }
    return best;
}

int main(void)
{
    int h[] = {1, 8, 6, 2, 5, 4, 8, 3, 7};
    assert(max_area(h, 9) == 49);
    int r[300];
    for (int t = 0; t < 300; t++) {
        int n = rnd_range(2, 300);
        for (int i = 0; i < n; i++) r[i] = rnd_range(0, 1000);
        long long b = 0;
        for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) {
            long long a = (long long)(r[i] < r[j] ? r[i] : r[j]) * (j - i);
            if (a > b) b = a;
        }
        assert(max_area(r, n) == b);
    }
    printf("p11 OK\n");
    return 0;
}
