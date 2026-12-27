/* प्रश्न 16: क्या दो segments AB और CD intersect करते हैं (छूना भी गिनता है)?  k random segments में
 *             intersect करने वाली जोड़ियों की संख्या गिनें।
 * Orientation test: वे properly cross करते हैं अगर C, D AB के उल्टी ओर हों और
 * A, B CD के उल्टी ओर हों। अगर कोई orientation 0 है (collinear), जाँचें
 * कि वह endpoint दूसरे segment पर है या नहीं (bounding-box test)।
 * Independent जाँच: 2x2 system को Cramer's rule से हल करके सटीक rational intersection
 * (fractions integers की तरह रखे), साथ में एक collinear-overlap branch।
 */
#include <stdio.h>
#include <assert.h>
#include "geom.h"
#include "rnd.h"

static int on_seg(P a, P b, P p) { return cross(a, b, p) == 0 && dot(p, a, b) <= 0; }   /* p a और b के बीच */

int seg_intersect(P a, P b, P c, P d)
{
    int d1 = sgn(cross(a, b, c)), d2 = sgn(cross(a, b, d)), d3 = sgn(cross(c, d, a)), d4 = sgn(cross(c, d, b));
    if (d1 * d2 < 0 && d3 * d4 < 0) return 1;          /* proper crossing */
    return on_seg(a, b, c) || on_seg(a, b, d) || on_seg(c, d, a) || on_seg(c, d, b);
}

/* independent: A + t(B-A) = C + u(D-C), 0 <= t, u <= 1 */
static int check(P a, P b, P c, P d)
{
    long long rx = b.x - a.x, ry = b.y - a.y, sx = d.x - c.x, sy = d.y - c.y;
    long long den = rx * sy - ry * sx, tn = (c.x - a.x) * sy - (c.y - a.y) * sx, un = (c.x - a.x) * ry - (c.y - a.y) * rx;
    if (den != 0) {
        if (den < 0) { den = -den; tn = -tn; un = -un; }
        return tn >= 0 && tn <= den && un >= 0 && un <= den;
    }
    if (tn != 0) return 0;                             /* parallel, एक line पर नहीं */
    /* collinear (या degenerate points): x पर project करें, या vertical हो तो y पर */
    int useY = rx == 0 && sx == 0;
    long long a1 = useY ? a.y : a.x, b1 = useY ? b.y : b.x, c1 = useY ? c.y : c.x, d1 = useY ? d.y : d.x;
    if (a1 > b1) { long long t = a1; a1 = b1; b1 = t; }
    if (c1 > d1) { long long t = c1; c1 = d1; d1 = t; }
    if (rx == 0 && ry == 0 && (sx || sy)) return on_seg(c, d, a);   /* AB एक बिंदु है */
    if (sx == 0 && sy == 0 && (rx || ry)) return on_seg(a, b, c);
    if (!rx && !ry && !sx && !sy) return a.x == c.x && a.y == c.y;
    return a1 <= d1 && c1 <= b1;
}

int main(void)
{
    P s[30][2];
    for (int it = 0; it < 3000; it++) {
        int k = rnd(2, 30), cnt = 0, want = 0, R = rnd(2, 8);
        for (int i = 0; i < k; i++) for (int j = 0; j < 2; j++) s[i][j] = (P){rnd(-R, R), rnd(-R, R)};
        for (int i = 0; i < k; i++) for (int j = i + 1; j < k; j++) {
            int a = seg_intersect(s[i][0], s[i][1], s[j][0], s[j][1]);
            assert(a == seg_intersect(s[j][1], s[j][0], s[i][0], s[i][1]));   /* symmetric */
            cnt += a; want += check(s[i][0], s[i][1], s[j][0], s[j][1]);
            assert(a == check(s[i][0], s[i][1], s[j][0], s[j][1]));
        }
        assert(cnt == want);
    }
    printf("p16 OK\n");
    return 0;
}
