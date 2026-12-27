/* সমস্যা 20: Polygon (ক্রমে vertex) কি CONVEX?
 * চারপাশে চলো: প্রতিটি turn cross(v[i], v[i+1], v[i+2])-এর একই চিহ্ন হতে হবে
 * (শূন্য = collinear vertex চলবে)। একটি left turn আর একটি right turn = convex
 * নয়। একবারের বেশি ঘোরা polygon-ও বাতিল করো (একটি "star" pentagram
 * প্রতিটি vertex-এ একই দিকে ঘোরে!) মোট কোণ যোগফল যাচাই করে: edge-এর
 * দিক ঠিক একবার ঘুরতে হবে - আমরা গুনি edge-এর দিক
 * positive x-axis দিক কতবার পেরোয়।
 * যাচাই: এলোমেলো বিন্দু set বনাম তাদের hull (convex যদি polygon-ই hull হয়,
 * অর্থাৎ প্রতিটি vertex hull সীমানায় আর ক্রম মেলে)।
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "geom.h"
#include "rnd.h"

static int half(P d) { return d.y < 0 || (d.y == 0 && d.x < 0); }   /* দিক কোন half-plane-এ */

int is_convex(P *v, int n)
{
    int pos = 0, neg = 0;
    for (int i = 0; i < n; i++) {
        long long c = cross(v[i], v[(i + 1) % n], v[(i + 2) % n]);
        pos |= c > 0; neg |= c < 0;
    }
    if (pos && neg) return 0;
    if (!pos && !neg) return 0;                        /* সব এক রেখায়: degenerate */
    int wraps = 0;                                     /* দিক lower থেকে upper half-এ বদলায় = একটি পূর্ণ ঘূর্ণন */
    for (int i = 0; i < n; i++) {
        P d1 = {v[(i + 1) % n].x - v[i].x, v[(i + 1) % n].y - v[i].y};
        P d2 = {v[(i + 2) % n].x - v[(i + 1) % n].x, v[(i + 2) % n].y - v[(i + 1) % n].y};
        if (!d1.x && !d1.y) return 0;                  /* পুনরাবৃত্ত vertex */
        if (pos ? half(d1) && !half(d2) : !half(d1) && half(d2)) wraps++;
    }
    return wraps == 1;
}

int main(void)
{
    P sq[] = {{0, 0}, {2, 0}, {2, 2}, {0, 2}}, arrow[] = {{0, 0}, {4, 2}, {0, 4}, {1, 2}};
    P star[] = {{0, 3}, {2, -3}, {-3, 1}, {3, 1}, {-2, -3}};   /* pentagram: সব turn একই দিকে */
    assert(is_convex(sq, 4) && !is_convex(arrow, 4) && !is_convex(star, 5));
    P v[8];
    int conv = 0;
    for (int it = 0; it < 20000; it++) {
        int n = rnd(3, 7);
        for (int i = 0; i < n; i++) v[i] = (P){rnd(-4, 4), rnd(-4, 4)};
        /* brute force: convex যদি কোনো vertex triangle/অন্য দিকের কঠোরভাবে ভেতরে না থাকে, অর্থাৎ
           প্রতিটি edge-এর জন্য বাকি সব vertex এক দিকে (সব edge-এর জন্য একই দিকে),
           আর কোনো দুটি edge ছেদ করে না। */
        int ok = 1, dir = 0;
        for (int i = 0; i < n && ok; i++) {
            if (v[i].x == v[(i + 1) % n].x && v[i].y == v[(i + 1) % n].y) ok = 0;
            for (int j = 0; j < n && ok; j++) {
                int s = sgn(cross(v[i], v[(i + 1) % n], v[j]));
                if (s && dir && s != dir) ok = 0;
                if (s) dir = s;
            }
        }
        if (!dir) ok = 0;
        assert(is_convex(v, n) == ok);
        conv += ok;
    }
    assert(conv > 100);
    printf("p20 OK\n");
    return 0;
}
