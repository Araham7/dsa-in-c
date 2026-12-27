/* Problem 02: Leaders - woh elements jo apne right ke har element se sakhti se bade hain.
 *   [16,17,4,3,5,2] -> 17 5 2   (aakhri element hamesha leader hota hai)
 * Approach: RIGHT se scan karo, ab tak dekha max rakho. O(n)
 *           Right-to-left ikattha kiya, isliye asli kram mein print karne ke liye ulto.
 */
#include <stdio.h>
#include <assert.h>
#include "common_rand.h"

int leaders(const int *a, int n, int *out)
{
    int k = 0, mx = 0;
    for (int i = n - 1; i >= 0; i--)
        if (i == n - 1 || a[i] > mx) { out[k++] = a[i]; mx = a[i]; }
    for (int l = 0, r = k - 1; l < r; l++, r--) { int t = out[l]; out[l] = out[r]; out[r] = t; }
    return k;
}

int main(void)
{
    int a[] = {16, 17, 4, 3, 5, 2}, out[200];
    int k = leaders(a, 6, out);
    assert(k == 3 && out[0] == 17 && out[1] == 5 && out[2] == 2);
    int r[200], e[200];
    for (int t = 0; t < 300; t++) {
        int n = rnd_range(1, 150), m = 0;
        for (int i = 0; i < n; i++) r[i] = rnd_range(0, 50);
        for (int i = 0; i < n; i++) {             /* brute force O(n^2) */
            int ok = 1;
            for (int j = i + 1; j < n; j++) if (r[j] >= r[i]) { ok = 0; break; }
            if (ok) e[m++] = r[i];
        }
        k = leaders(r, n, out);
        assert(k == m);
        for (int i = 0; i < k; i++) assert(out[i] == e[i]);
    }
    printf("p02 OK\n");
    return 0;
}
