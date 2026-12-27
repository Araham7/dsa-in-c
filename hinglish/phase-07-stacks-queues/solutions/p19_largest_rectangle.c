/* Problem 19: Histogram mein sabse bada rectangle - tulna ke liye DOOSRA tareeka:
 *   do monotonic-stack passes se left[i] (pichhle chhote bar ka index) aur right[i] (agla
 *   chhota bar) nikaalo; area = h[i] * (right - left - 1).
 * Brute force se jaancha gaya.
 */
#include <stdio.h>
#include <assert.h>
#include "rnd.h"

long long largest(const int *h, int n)
{
    int left[3000], right[3000], st[3000], top = 0;
    for (int i = 0; i < n; i++) {
        while (top && h[st[top - 1]] >= h[i]) top--;
        left[i] = top ? st[top - 1] : -1;
        st[top++] = i;
    }
    top = 0;
    for (int i = n - 1; i >= 0; i--) {
        while (top && h[st[top - 1]] >= h[i]) top--;
        right[i] = top ? st[top - 1] : n;
        st[top++] = i;
    }
    long long best = 0;
    for (int i = 0; i < n; i++) { long long a = (long long)h[i] * (right[i] - left[i] - 1); if (a > best) best = a; }
    return best;
}

int main(void)
{
    int h[] = {2, 1, 5, 6, 2, 3};
    assert(largest(h, 6) == 10);
    int a[300];
    for (int t = 0; t < 300; t++) {
        int n = rnd(0, 300);
        for (int i = 0; i < n; i++) a[i] = rnd(0, 30);
        long long best = 0;
        for (int i = 0; i < n; i++) { int mn = a[i]; for (int j = i; j < n; j++) { if (a[j] < mn) mn = a[j]; if ((long long)mn * (j - i + 1) > best) best = (long long)mn * (j - i + 1); } }
        assert(largest(a, n) == best);
    }
    printf("p19 OK\n");
    return 0;
}
