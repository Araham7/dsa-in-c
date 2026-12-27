/* प्रश्न 38: Asteroid collision। धनात्मक = दाएँ जा रहा, ऋणात्मक = बाएँ
 *             जा रहा, |value| = आकार। जब दाएँ जाने वाला बाएँ जाने वाले से मिलता है तो
 *             छोटा फट जाता है (बराबर हो तो दोनों)। बचने वाले लौटाएँ।
 *   [5,10,-5] -> [5,10];  [8,-8] -> [];  [10,2,-5] -> [10];  [-2,-1,1,2] -> [-2,-1,1,2]
 * बचने वालों का stack: नया बाएँ जाने वाला stack के ऊपर के दाएँ जाने वालों से लड़ता है।
 * कदम-दर-कदम "कोई भी टकराती जोड़ी खोजें" simulation से जाँचा गया।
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
            if (st[top - 1] < -x) top--;                 /* top फटता है, x चलता रहता है */
            else { if (st[top - 1] == -x) top--; alive = 0; }   /* x फटता है (शायद दोनों) */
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
        for (int i = 0; i + 1 < m; i++) if (a[i] > 0 && a[i + 1] < 0) {   /* पास की टक्कर */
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
