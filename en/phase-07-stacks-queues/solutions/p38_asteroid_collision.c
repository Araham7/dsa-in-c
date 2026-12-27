/* Problem 38: Asteroid collision. Positive = moving right, negative = moving
 *             left, |value| = size. When a right-mover meets a left-mover the
 *             smaller explodes (both if equal). Return the survivors.
 *   [5,10,-5] -> [5,10];  [8,-8] -> [];  [10,2,-5] -> [10];  [-2,-1,1,2] -> [-2,-1,1,2]
 * Stack of survivors: a new left-mover fights the right-movers on top of the stack.
 * Checked against a step-by-step "find any colliding pair" simulation.
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "rnd.h"

int collide(const int *a, int n, int *st)
{
    int top = 0;
    for (int i = 0; i < n; i++) {
        int x = a[i], alive = 1;
        while (alive && x < 0 && top && st[top - 1] > 0) {
            if (st[top - 1] < -x) top--;                 /* top explodes, x keeps going */
            else { if (st[top - 1] == -x) top--; alive = 0; }   /* x explodes (maybe both) */
        }
        if (alive) st[top++] = x;
    }
    return top;
}

static int slow(const int *a0, int n, int *out)
{
    int a[512], m = n;
    for (int i = 0; i < n; i++) a[i] = a0[i];
    for (int again = 1; again; ) {
        again = 0;
        for (int i = 0; i + 1 < m; i++) if (a[i] > 0 && a[i + 1] < 0) {   /* adjacent collision */
            int L = a[i], R = -a[i + 1], k = 0, b[512];
            for (int j = 0; j < m; j++) {
                if (j == i && L <= R) continue;
                if (j == i + 1 && R <= L) continue;
                b[k++] = a[j];
            }
            for (int j = 0; j < k; j++) a[j] = b[j];
            m = k; again = 1; break;
        }
    }
    for (int i = 0; i < m; i++) out[i] = a[i];
    return m;
}

int main(void)
{
    int s[512], r[512], a[512];
    int t1[] = {5, 10, -5};  assert(collide(t1, 3, s) == 2 && s[0] == 5 && s[1] == 10);
    int t2[] = {8, -8};      assert(collide(t2, 2, s) == 0);
    int t3[] = {10, 2, -5};  assert(collide(t3, 3, s) == 1 && s[0] == 10);
    for (int t = 0; t < 1000; t++) {
        int n = rnd(0, 60);
        for (int i = 0; i < n; i++) { a[i] = rnd(1, 10); if (rnd(0, 1)) a[i] = -a[i]; }
        int k1 = collide(a, n, s), k2 = slow(a, n, r);
        assert(k1 == k2);
        for (int i = 0; i < k1; i++) assert(s[i] == r[i]);
    }
    printf("p38 OK\n");
    return 0;
}
