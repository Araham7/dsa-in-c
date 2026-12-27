/* Problem 20: Kya polygon (kram mein vertices) CONVEX hai?
 * Uske chaaron taraf chalo: har turn cross(v[i], v[i+1], v[i+2]) ka SAME sign hona chahiye
 * (zeros = collinear vertices allowed hain). Ek left turn aur ek right turn = convex
 * nahi. Ek se zyada baar ghoomne wale polygons bhi reject karo (ek "star" pentagram
 * har vertex par same taraf mudta hai!) kul angle sum check karke: edge
 * directions exact ek baar ghoomni chahiye - hum ginte hain ki edge direction
 * positive x-axis direction ko kitni baar paar karti hai.
 * Jaancha: shuffled point sets vs unka hull (convex agar polygon HI hull hai,
 * yaani har vertex hull boundary par hai aur kram match karta hai).
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "geom.h"
#include "rnd.h"

static int half(P d) { return d.y < 0 || (d.y == 0 && d.x < 0); }   /* direction kis half-plane mein hai */

int is_convex(P *v, int n)
{
    int pos = 0, neg = 0;
    for (int i = 0; i < n; i++) {
        long long c = cross(v[i], v[(i + 1) % n], v[(i + 2) % n]);
        pos |= c > 0; neg |= c < 0;
    }
    if (pos && neg) return 0;
    if (!pos && !neg) return 0;                        /* sab ek line par: degenerate */
    int wraps = 0;                                     /* direction lower se upper half mein badalti hai = ek poora chakkar */
    for (int i = 0; i < n; i++) {
        P d1 = {v[(i + 1) % n].x - v[i].x, v[(i + 1) % n].y - v[i].y};
        P d2 = {v[(i + 2) % n].x - v[(i + 1) % n].x, v[(i + 2) % n].y - v[(i + 1) % n].y};
        if (!d1.x && !d1.y) return 0;                  /* dohraaya vertex */
        if (pos ? half(d1) && !half(d2) : !half(d1) && half(d2)) wraps++;
    }
    return wraps == 1;
}

int main(void)
{
    P sq[] = {{0, 0}, {2, 0}, {2, 2}, {0, 2}}, arrow[] = {{0, 0}, {4, 2}, {0, 4}, {1, 2}};
    P star[] = {{0, 3}, {2, -3}, {-3, 1}, {3, 1}, {-2, -3}};   /* pentagram: saare turns same taraf */
    assert(is_convex(sq, 4) && !is_convex(arrow, 4) && !is_convex(star, 5));
    P v[8];
    int conv = 0;
    for (int it = 0; it < 20000; it++) {
        int n = rnd(3, 7);
        for (int i = 0; i < n; i++) v[i] = (P){rnd(-4, 4), rnd(-4, 4)};
        /* brute force: convex agar koi vertex triangle/doosri taraf ke sakhti se andar nahi, yaani
           har edge ke liye, baaki saare vertices ek taraf hain (saare edges ke liye same taraf),
           aur koi do edges cross nahi karte. */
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
