/* Problem 35: Itinerary dobara banao: flight tickets (from, to) ki list; "JFK" se shuru karke
 *             HAR ticket theek ek baar use karo; agar kai
 *             itineraries sambhav hon, LEXICOGRAPHICALLY sabse chhota return karo.
 *   [MUC LHR] [JFK MUC] [SFO SJC] [LHR SFO]  ->  JFK MUC LHR SFO SJC
 * Yeh ek EULER PATH hai. Hierholzer ka algorithm, har airport ke
 * outgoing tickets SORTED kram mein visit karte hue, sabse chhota deta hai (adjacency
 * lists sort karna kaafi hai; jaldi atakne ka matlab bas yeh hai ki woh branch
 * baad mein, aakhir mein jodi jaati hai).
 * Airports 3-letter codes hain -> distinct codes sort karke integer ids.
 * Brute-force backtracking se jaancha (tickets sorted kram mein try karo, pehla
 * poora mila path = sabse chhota).
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "rnd.h"

typedef char Code[4];
typedef struct { int from, to; } T;
static int cmpc(const void *a, const void *b) { return strcmp((const char *)a, (const char *)b); }
static int cmpT(const void *a, const void *b) { const T *x = a, *y = b; return x->from != y->from ? x->from - y->from : x->to - y->to; }

/* id jodiyon ki tarah tickets; ids sorted codes ke ranks hain, isliye id kram == code kram */
int itinerary(const T *tk, int m, int start, int *out)
{
    T *t = malloc((m + 1) * sizeof(T));
    memcpy(t, tk, m * sizeof(T));
    qsort(t, m, sizeof(T), cmpT);                      /* har airport ke tickets ab saath-saath aur sorted */
    int maxid = start;
    for (int i = 0; i < m; i++) { if (t[i].from > maxid) maxid = t[i].from; if (t[i].to > maxid) maxid = t[i].to; }
    int *first = malloc((maxid + 2) * sizeof(int)), *next_unused = malloc((maxid + 2) * sizeof(int));
    for (int a = 0; a <= maxid + 1; a++) first[a] = m;
    for (int i = m - 1; i >= 0; i--) first[t[i].from] = i;
    for (int a = 0; a <= maxid; a++) next_unused[a] = first[a];
    int *st = malloc((m + 2) * sizeof(int)), top = 0, k = 0;
    st[top++] = start;
    while (top) {
        int u = st[top - 1], i = next_unused[u];
        if (i < m && t[i].from == u) { next_unused[u]++; st[top++] = t[i].to; }   /* sabse chhota unused ticket */
        else out[k++] = st[--top];
    }
    for (int i = 0; i < k / 2; i++) { int x = out[i]; out[i] = out[k - 1 - i]; out[k - 1 - i] = x; }
    free(t); free(first); free(next_unused); free(st);
    return k;
}

static T bt[20]; static int bm, bused[20], bpath[22], found;
static void back(int u, int depth)
{
    if (found) return;
    bpath[depth] = u;
    if (depth == bm) { found = 1; return; }
    for (int i = 0; i < bm && !found; i++)             /* bt sorted hai: tickets lexicographic kram mein try karta hai */
        if (!bused[i] && bt[i].from == u && (i == 0 || bt[i].from != bt[i - 1].from || bt[i].to != bt[i - 1].to || bused[i - 1])) {
            bused[i] = 1; back(bt[i].to, depth + 1); bused[i] = 0;
        }
}

int main(void)
{
    Code names[] = {"JFK", "LHR", "MUC", "SFO", "SJC"};   /* pehle se sorted -> ids 0..4 */
    T demo[] = {{2, 1}, {0, 2}, {3, 4}, {1, 3}};
    int out[32];
    int k = itinerary(demo, 4, 0, out);
    printf("itinerary:");
    for (int i = 0; i < k; i++) printf(" %s", names[out[i]]);
    printf("\n");
    assert(k == 5 && out[1] == 2 && out[2] == 1 && out[3] == 3 && out[4] == 4);
    Code codes[8], uniq[8];
    for (int it = 0; it < 2000; it++) {
        int na = rnd(1, 5), m = rnd(0, 9);
        for (int i = 0; i < na; i++) { snprintf(codes[i], 4, "%c%c%c", 'A' + rnd(0, 3), 'A' + rnd(0, 3), 'A' + rnd(0, 3)); }
        memcpy(uniq, codes, sizeof codes);
        qsort(uniq, na, sizeof(Code), cmpc);
        int nu = 0;
        for (int i = 0; i < na; i++) if (!nu || strcmp(uniq[i], uniq[nu - 1])) { if (nu != i) memcpy(uniq[nu], uniq[i], 4); nu++; }
        /* random WALK se tickets banao taaki valid itinerary hamesha maujood ho */
        int walk = rnd(0, nu - 1), start = walk;
        T tk[20];
        for (int i = 0; i < m; i++) { int nx = rnd(0, nu - 1); tk[i].from = walk; tk[i].to = nx; walk = nx; }
        for (int i = m - 1; i > 0; i--) { int j = rnd(0, i); T x = tk[i]; tk[i] = tk[j]; tk[j] = x; }
        k = itinerary(tk, m, start, out);
        memcpy(bt, tk, m * sizeof(T));
        qsort(bt, m, sizeof(T), cmpT);
        bm = m; found = 0;
        memset(bused, 0, sizeof bused);
        back(start, 0);
        assert(found && k == m + 1);
        for (int i = 0; i <= m; i++) assert(out[i] == bpath[i]);
    }
    printf("p35 OK\n");
    return 0;
}
