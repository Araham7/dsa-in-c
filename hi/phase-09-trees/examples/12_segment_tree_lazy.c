/* उदाहरण 12: LAZY PROPAGATION के साथ segment tree: range ADD और range SUM, दोनों O(log n)।
 *
 * [l, r] के हर तत्व में एक-एक करके x जोड़ना O(n log n) होगा।
 * इसकी बजाय, जब node का segment पूरी तरह [l, r] के अंदर हो:
 *   - उसका sum तुरंत update करें:  sum += x * (segment की लंबाई)
 *   - lazy[v] में "बाद में x जोड़ें" लिखें और रुकें (children पर न जाएँ)
 * जब भी बाद में उस node के नीचे जाना हो, हम पहले pending
 * add को दो children तक PUSH करते हैं।
 * असल ज़िंदगी: शिक्षिका पूरे section को 5 grace marks देती है - वह 60 पंक्तियाँ edit करने की
 * बजाय register cover पर "section B के लिए +5" लिखती है;
 * पंक्ति-स्तर के अंक तभी update होते हैं जब कोई एक छात्र को देखे।
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "../solutions/rnd.h"

typedef struct { long long *sum, *lazy; int n; } Lazy;

static void apply(Lazy *s, int v, int len, long long x) { s->sum[v] += x * len; s->lazy[v] += x; }
static void push(Lazy *s, int v, int lo, int mid, int hi)
{
    if (!s->lazy[v]) return;
    apply(s, 2 * v, mid - lo + 1, s->lazy[v]);
    apply(s, 2 * v + 1, hi - mid, s->lazy[v]);
    s->lazy[v] = 0;
}

static void add(Lazy *s, int v, int lo, int hi, int l, int r, long long x)
{
    if (r < lo || hi < l) return;
    if (l <= lo && hi <= r) { apply(s, v, hi - lo + 1, x); return; }   /* पूरा segment: आलसी बनें */
    int mid = (lo + hi) / 2;
    push(s, v, lo, mid, hi);
    add(s, 2 * v, lo, mid, l, r, x);
    add(s, 2 * v + 1, mid + 1, hi, l, r, x);
    s->sum[v] = s->sum[2 * v] + s->sum[2 * v + 1];
}
static long long query(Lazy *s, int v, int lo, int hi, int l, int r)
{
    if (r < lo || hi < l) return 0;
    if (l <= lo && hi <= r) return s->sum[v];
    int mid = (lo + hi) / 2;
    push(s, v, lo, mid, hi);
    return query(s, 2 * v, lo, mid, l, r) + query(s, 2 * v + 1, mid + 1, hi, l, r);
}

int main(void)
{
    for (int it = 0; it < 30; it++) {
        int n = rnd(1, 1000);
        Lazy s = {calloc(4 * n, sizeof(long long)), calloc(4 * n, sizeof(long long)), n};   /* सब शून्य */
        long long *ref = calloc(n, sizeof(long long));
        for (int q = 0; q < 3000; q++) {
            int l = rnd(0, n - 1), r = rnd(l, n - 1);
            if (rnd(0, 1)) {
                long long x = rnd(-100, 100);
                add(&s, 1, 0, n - 1, l, r, x);
                for (int i = l; i <= r; i++) ref[i] += x;
            } else {
                long long want = 0;
                for (int i = l; i <= r; i++) want += ref[i];
                assert(query(&s, 1, 0, n - 1, l, r) == want);
            }
        }
        free(s.sum); free(s.lazy); free(ref);
    }
    printf("lazy segment tree (range add, range sum) OK\n");
    return 0;
}
