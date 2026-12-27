/* प्रश्न 38: Lazy RANGE ASSIGN ("set a[l..r] = x") और range MIN वाला
 *             segment tree। Assignment addition से अलग है: नया assignment
 *             किसी भी pending को बदल देता है (उसमें जोड़ता नहीं), और हमें
 *             "कुछ pending नहीं" के लिए flag चाहिए (x ख़ुद कोई भी मान हो सकता है)।
 * असल ज़िंदगी: road markers के एक हिस्से को दोबारा रंगना - बाद का रंग
 * पहले वाले को पूरी तरह ढक देता है।
 */
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <assert.h>
#include "rnd.h"

static int *mn, *lz; static char *has;                 /* has[v]: क्या v पर कोई assignment pending है? */

static void assign_node(int v, int x) { mn[v] = x; lz[v] = x; has[v] = 1; }
static void push(int v) { if (has[v]) { assign_node(2 * v, lz[v]); assign_node(2 * v + 1, lz[v]); has[v] = 0; } }

static void build(const int *a, int v, int lo, int hi)
{
    has[v] = 0;
    if (lo == hi) { mn[v] = a[lo]; return; }
    int mid = (lo + hi) / 2;
    build(a, 2 * v, lo, mid); build(a, 2 * v + 1, mid + 1, hi);
    mn[v] = mn[2 * v] < mn[2 * v + 1] ? mn[2 * v] : mn[2 * v + 1];
}
static void assign(int v, int lo, int hi, int l, int r, int x)
{
    if (r < lo || hi < l) return;
    if (l <= lo && hi <= r) { assign_node(v, x); return; }
    push(v);
    int mid = (lo + hi) / 2;
    assign(2 * v, lo, mid, l, r, x); assign(2 * v + 1, mid + 1, hi, l, r, x);
    mn[v] = mn[2 * v] < mn[2 * v + 1] ? mn[2 * v] : mn[2 * v + 1];
}
static int query(int v, int lo, int hi, int l, int r)
{
    if (r < lo || hi < l) return INT_MAX;
    if (l <= lo && hi <= r) return mn[v];
    push(v);
    int mid = (lo + hi) / 2, a = query(2 * v, lo, mid, l, r), b = query(2 * v + 1, mid + 1, hi, l, r);
    return a < b ? a : b;
}

int main(void)
{
    int a[1000];
    for (int it = 0; it < 30; it++) {
        int n = rnd(1, 1000);
        for (int i = 0; i < n; i++) a[i] = rnd(-1000, 1000);
        mn = malloc(4 * n * sizeof(int)); lz = malloc(4 * n * sizeof(int)); has = calloc(4 * n, 1);
        build(a, 1, 0, n - 1);
        for (int q = 0; q < 3000; q++) {
            int l = rnd(0, n - 1), r = rnd(l, n - 1);
            if (rnd(0, 1)) { int x = rnd(-1000, 1000); assign(1, 0, n - 1, l, r, x); for (int i = l; i <= r; i++) a[i] = x; }
            else { int m = INT_MAX; for (int i = l; i <= r; i++) if (a[i] < m) m = a[i]; assert(query(1, 0, n - 1, l, r) == m); }
        }
        free(mn); free(lz); free(has);
    }
    printf("p38 OK\n");
    return 0;
}
