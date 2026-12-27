/* प्रश्न 30: insert, remove और get_random वाला set, सब औसत O(1) में।
 *   - ऐरे 'vals' तत्व रखता है (random pick = vals[rand % n])
 *   - hash map मान -> 'vals' में उसका index
 *   remove(x): आख़िरी तत्व को x के slot में ले जाएँ, map में उसका index ठीक करें,
 *              ऐरे छोटा करें।  (Set में क्रम मायने नहीं रखता।)
 * एक धीमे ऐरे set से जाँचा गया; get_random को membership और एक
 * मोटी uniformity परीक्षण के लिए जाँचा गया।
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "hmap.h"
#include "rnd.h"

typedef struct { int vals[100000]; int n; HMap *pos; } RSet;

int rs_insert(RSet *s, int x)
{
    if (hm_has(s->pos, x)) return 0;
    hm_put(s->pos, x, s->n);
    s->vals[s->n++] = x;
    return 1;
}
int rs_remove(RSet *s, int x)
{
    long long i;
    if (!hm_get(s->pos, x, &i)) return 0;
    int last = s->vals[--s->n];
    s->vals[i] = last;                                /* ख़ाली जगह आख़िरी तत्व से भरें */
    hm_put(s->pos, last, i);
    hm_del(s->pos, x);                                /* put के बाद: x आख़िरी के बराबर हो सकता है */
    return 1;
}
int rs_random(const RSet *s) { return s->vals[rnd(0, s->n - 1)]; }

int main(void)
{
    static RSet s;
    s.pos = hm_new(16);
    int ref[200], rn = 0;
    for (int t = 0; t < 100000; t++) {
        int x = rnd(0, 199), op = rnd(0, 2);
        int in = 0, at = -1;
        for (int i = 0; i < rn; i++) if (ref[i] == x) { in = 1; at = i; }
        if (op == 0) { assert(rs_insert(&s, x) == !in); if (!in) ref[rn++] = x; }
        else if (op == 1) { assert(rs_remove(&s, x) == in); if (in) ref[at] = ref[--rn]; }
        else if (s.n) {
            int r = rs_random(&s), ok = 0;
            for (int i = 0; i < rn; i++) ok |= ref[i] == r;
            assert(ok);
        }
        assert(s.n == rn);
    }
    /* uniformity: 5 तत्व, 50000 draws, हर एक को लगभग 10000 मिलने चाहिए */
    RSet *u = calloc(1, sizeof(RSet));
    u->pos = hm_new(8);
    for (int i = 0; i < 5; i++) rs_insert(u, i * 10);
    int cnt[5] = {0};
    for (int i = 0; i < 50000; i++) cnt[rs_random(u) / 10]++;
    for (int i = 0; i < 5; i++) assert(cnt[i] > 9000 && cnt[i] < 11000);
    hm_free(u->pos); free(u);
    hm_free(s.pos);
    printf("p30 OK\n");
    return 0;
}
