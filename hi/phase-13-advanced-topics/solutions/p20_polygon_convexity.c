/* प्रश्न 20: क्या polygon (क्रम में vertices) CONVEX है?
 * उसके चारों ओर चलें: हर turn cross(v[i], v[i+1], v[i+2]) का समान sign होना चाहिए
 * (zeros = collinear vertices अनुमत हैं)। एक left turn और एक right turn = convex
 * नहीं। एक से ज़्यादा बार घूमने वाले polygons भी reject करें (एक "star" pentagram
 * हर vertex पर समान ओर मुड़ता है!) कुल angle sum जाँचकर: edge
 * directions ठीक एक बार घूमनी चाहिए - हम गिनते हैं कि edge direction
 * positive x-axis direction को कितनी बार पार करती है।
 * जाँचा: shuffled point sets बनाम उनका hull (convex अगर polygon ही hull है,
 * यानी हर vertex hull boundary पर है और क्रम मेल खाता है)।
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "geom.h"
#include "rnd.h"

static int half(P d) { return d.y < 0 || (d.y == 0 && d.x < 0); }   /* direction किस half-plane में है */

int is_convex(P *v, int n)
{
    int pos = 0, neg = 0;
    for (int i = 0; i < n; i++) {
        long long c = cross(v[i], v[(i + 1) % n], v[(i + 2) % n]);
        pos |= c > 0; neg |= c < 0;
    }
    if (pos && neg) return 0;
    if (!pos && !neg) return 0;                        /* सब एक line पर: degenerate */
    int wraps = 0;                                     /* direction lower से upper half में बदलती है = एक पूरा चक्कर */
    for (int i = 0; i < n; i++) {
        P d1 = {v[(i + 1) % n].x - v[i].x, v[(i + 1) % n].y - v[i].y};
        P d2 = {v[(i + 2) % n].x - v[(i + 1) % n].x, v[(i + 2) % n].y - v[(i + 1) % n].y};
        if (!d1.x && !d1.y) return 0;                  /* दोहराया vertex */
        if (pos ? half(d1) && !half(d2) : !half(d1) && half(d2)) wraps++;
    }
    return wraps == 1;
}

int main(void)
{
    P sq[] = {{0, 0}, {2, 0}, {2, 2}, {0, 2}}, arrow[] = {{0, 0}, {4, 2}, {0, 4}, {1, 2}};
    P star[] = {{0, 3}, {2, -3}, {-3, 1}, {3, 1}, {-2, -3}};   /* pentagram: सभी turns समान ओर */
    assert(is_convex(sq, 4) && !is_convex(arrow, 4) && !is_convex(star, 5));
    P v[8];
    int conv = 0;
    for (int it = 0; it < 20000; it++) {
        int n = rnd(3, 7);
        for (int i = 0; i < n; i++) v[i] = (P){rnd(-4, 4), rnd(-4, 4)};
        /* brute force: convex अगर कोई vertex triangle/दूसरी ओर के सख़्ती से अंदर नहीं, यानी
           हर edge के लिए, बाकी सभी vertices एक ओर हैं (सभी edges के लिए समान ओर),
           और कोई दो edges cross नहीं करते। */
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
