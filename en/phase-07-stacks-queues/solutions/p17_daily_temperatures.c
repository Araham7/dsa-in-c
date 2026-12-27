/* Problem 17: Daily temperatures. For each day, how many days until a WARMER day?
 *             0 if never.  [73,74,75,71,69,72,76,73] -> [1,1,4,2,1,1,0,0]
 * Next greater element, but store INDICES so we can compute the distance.
 */
#include <stdio.h>
#include <assert.h>
#include "rnd.h"

void daily(const int *t, int n, int *wait)
{
    int st[2000], top = 0;
    for (int i = 0; i < n; i++) {
        wait[i] = 0;
        while (top && t[st[top - 1]] < t[i]) { int j = st[--top]; wait[j] = i - j; }
        st[top++] = i;
    }
}

int main(void)
{
    int t[] = {73, 74, 75, 71, 69, 72, 76, 73}, w[8], e[] = {1, 1, 4, 2, 1, 1, 0, 0};
    daily(t, 8, w);
    for (int i = 0; i < 8; i++) assert(w[i] == e[i]);
    int a[1000], r[1000];
    for (int k = 0; k < 200; k++) {
        int n = rnd(0, 1000);
        for (int i = 0; i < n; i++) a[i] = rnd(30, 100);
        daily(a, n, r);
        for (int i = 0; i < n; i++) {
            int want = 0;
            for (int j = i + 1; j < n; j++) if (a[j] > a[i]) { want = j - i; break; }
            assert(r[i] == want);
        }
    }
    printf("p17 OK\n");
    return 0;
}
