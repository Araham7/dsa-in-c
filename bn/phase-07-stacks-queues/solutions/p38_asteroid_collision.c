/* সমস্যা 38: Asteroid collision। ধনাত্মক = ডানে চলছে, ঋণাত্মক = বাঁয়ে
 *             চলছে, |value| = আকার। ডানে-চলা বাঁয়ে-চলার সাথে মিললে
 *             ছোটটি ফেটে যায় (সমান হলে দুটোই)। টিকে থাকাদের ফেরত দাও।
 *   [5,10,-5] -> [5,10];  [8,-8] -> [];  [10,2,-5] -> [10];  [-2,-1,1,2] -> [-2,-1,1,2]
 * টিকে থাকাদের stack: নতুন বাঁয়ে-চলা stack-এর ওপরের ডানে-চলাদের সাথে লড়ে।
 * ধাপে ধাপে "যেকোনো সংঘর্ষী জোড়া খোঁজো" simulation দিয়ে যাচাই।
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
            if (st[top - 1] < -x) top--;                 /* top ফাটে, x চলতে থাকে */
            else { if (st[top - 1] == -x) top--; alive = 0; }   /* x ফাটে (হয়তো দুটোই) */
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
        for (int i = 0; i + 1 < m; i++) if (a[i] > 0 && a[i + 1] < 0) {   /* পাশাপাশি সংঘর্ষ */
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
