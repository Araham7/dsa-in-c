/* उदाहरण 09: Andrew's MONOTONE CHAIN से O(n log n) में CONVEX HULL।
 *
 * Convex hull सभी बिंदुओं को समाने वाला सबसे छोटा convex polygon है - सोचें
 * कीलों के चारों ओर खींचा rubber band।
 * 1. बिंदुओं को (x, y) से sort करें
 * 2. LOWER hull बाएँ से दाएँ बनाएँ: जब तक आख़िरी दो बिंदु और नया बिंदु
 *    left turn नहीं बनाते (cross <= 0), pop करें
 * 3. UPPER hull दाएँ से बाएँ उसी तरह बनाएँ
 * परिणाम: counter-clockwise, edges पर कोई collinear बिंदु नहीं।
 * असल ज़िंदगी: games में collision shapes, GPS points के set की outline, robot
 * motion planning, finance में "frontier" चुनना (efficient portfolios)।
 * जाँचा: हर बिंदु hull के अंदर या उस पर है, hull सख़्ती से convex और CCW है,
 * और hull edges की संख्या O(n^3) brute force से मेल खाती है: directed pair (a, b)
 * hull edge है अगर हर बिंदु ab के बाएँ हो या segment ab पर हो।
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "../solutions/rnd.h"

typedef struct { long long x, y; } P;
static long long cross(P o, P a, P b) { return (a.x - o.x) * (b.y - o.y) - (a.y - o.y) * (b.x - o.x); }
static int cmp(const void *a, const void *b) { const P *p = a, *q = b; return p->x != q->x ? (p->x > q->x) - (p->x < q->x) : (p->y > q->y) - (p->y < q->y); }

int convex_hull(P *p, int n, P *h)                     /* hull size लौटाता है; p sort हो जाता है */
{
    qsort(p, n, sizeof(P), cmp);
    int m = 0;
    for (int i = 0; i < n; i++) {                      /* exact duplicates छोड़ें */
        if (m && p[i].x == p[m - 1].x && p[i].y == p[m - 1].y) continue;
        p[m++] = p[i];
    }
    n = m;
    if (n < 3) { for (int i = 0; i < n; i++) h[i] = p[i]; return n; }
    int k = 0;
    for (int i = 0; i < n; i++) {                      /* lower hull */
        while (k >= 2 && cross(h[k - 2], h[k - 1], p[i]) <= 0) k--;
        h[k++] = p[i];
    }
    for (int i = n - 2, lower = k + 1; i >= 0; i--) {  /* upper hull */
        while (k >= lower && cross(h[k - 2], h[k - 1], p[i]) <= 0) k--;
        h[k++] = p[i];
    }
    return k - 1;                                      /* पहला बिंदु आख़िर में फिर से जुड़ गया */
}

int main(void)
{
    P pts[200], hull[400], orig[200];
    for (int it = 0; it < 2000; it++) {
        int n = rnd(1, 60);
        for (int i = 0; i < n; i++) { pts[i].x = rnd(-10, 10); pts[i].y = rnd(-10, 10); orig[i] = pts[i]; }
        int k = convex_hull(pts, n, hull);
        if (k >= 3) {
            for (int i = 0; i < k; i++) assert(cross(hull[i], hull[(i + 1) % k], hull[(i + 2) % k]) > 0);   /* सख़्ती से convex, CCW */
            for (int j = 0; j < n; j++) for (int i = 0; i < k; i++) assert(cross(hull[i], hull[(i + 1) % k], orig[j]) >= 0);   /* सब अंदर */
            /* brute force: वे directed pairs (a, b) गिनें जहाँ हर दूसरा अलग बिंदु सख़्ती से बाएँ हो, या segment ab पर */
            int edges = 0;
            for (int a = 0; a < n; a++) for (int b = 0; b < n; b++) {
                if (orig[a].x == orig[b].x && orig[a].y == orig[b].y) continue;
                int ok = 1, dup_a = 0, dup_b = 0;
                for (int c = 0; c < a; c++) if (orig[c].x == orig[a].x && orig[c].y == orig[a].y) dup_a = 1;
                for (int c = 0; c < b; c++) if (orig[c].x == orig[b].x && orig[c].y == orig[b].y) dup_b = 1;
                if (dup_a || dup_b) continue;          /* हर अलग बिंदु एक बार गिनें */
                for (int c = 0; c < n && ok; c++) {
                    long long cr = cross(orig[a], orig[b], orig[c]);
                    if (cr < 0) ok = 0;
                    if (cr == 0) {                     /* collinear बिंदु a और b के बीच होने चाहिए */
                        long long dot = (orig[c].x - orig[a].x) * (orig[b].x - orig[a].x) + (orig[c].y - orig[a].y) * (orig[b].y - orig[a].y);
                        long long len2 = (orig[b].x - orig[a].x) * (orig[b].x - orig[a].x) + (orig[b].y - orig[a].y) * (orig[b].y - orig[a].y);
                        if (dot < 0 || dot > len2) ok = 0;
                    }
                }
                edges += ok;
            }
            assert(edges == k);                        /* hull edges (बिना collinear stops के) */
        }
    }
    printf("convex hull OK\n");
    return 0;
}
