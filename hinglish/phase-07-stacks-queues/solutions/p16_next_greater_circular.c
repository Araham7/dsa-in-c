/* Problem 16: CIRCULAR array mein next greater element (aakhri element ke baad
 *             pehla aata hai).  [1,2,1] -> [2,-1,2]
 * i ko 2n-1 se 0 tak a[i % n] use karke chalo: doosra chakkar "aakhir ke baad" ke
 * elements deta hai. Jawab sirf pehle chakkar mein darj karo (i < n).
 */
#include <stdio.h>
#include <assert.h>
#include "rnd.h"

void ng_circular(const int *a, int n, int *res)
{
    int st[4000], top = 0;
    for (int i = 2 * n - 1; i >= 0; i--) {
        int x = a[i % n];
        while (top && st[top - 1] <= x) top--;
        if (i < n) res[i] = top ? st[top - 1] : -1;
        st[top++] = x;
    }
}

int main(void)
{
    int a[] = {1, 2, 1}, r[3];
    ng_circular(a, 3, r);
    assert(r[0] == 2 && r[1] == -1 && r[2] == 2);
    int b[500], g[500];
    for (int t = 0; t < 300; t++) {
        int n = rnd(1, 500);
        for (int i = 0; i < n; i++) b[i] = rnd(0, 40);
        ng_circular(b, n, g);
        for (int i = 0; i < n; i++) {
            int w = -1;
            for (int k = 1; k < n; k++) if (b[(i + k) % n] > b[i]) { w = b[(i + k) % n]; break; }
            assert(g[i] == w);
        }
    }
    printf("p16 OK\n");
    return 0;
}
