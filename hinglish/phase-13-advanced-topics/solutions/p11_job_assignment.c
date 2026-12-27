/* Problem 11: n workers, m jobs; worker i kuch jobs kar sakta hai. Har worker zyada se zyada
 *             ek job leta hai, har job zyada se zyada ek worker. Kiye gaye jobs ki sankhya maximise karo,
 *             aur asli assignment return karo.
 * Kuhn's algorithm (augmenting paths, O(V * E)), max flow (flow.h) se jaancha
 * aur brute force se (har assignment recursively try karo).
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "flow.h"
#include "rnd.h"

#define MX 10
static int adj[MX][MX], n, m, match_job[MX], seen[MX];   /* match_job[j] = job j karne wala worker ya -1 */

static int try_kuhn(int w)
{
    for (int j = 0; j < m; j++) if (adj[w][j] && !seen[j]) {
        seen[j] = 1;
        if (match_job[j] < 0 || try_kuhn(match_job[j])) { match_job[j] = w; return 1; }   /* ise lo ya iske maalik ko khiskao */
    }
    return 0;
}
int kuhn(void)
{
    int r = 0;
    memset(match_job, -1, sizeof match_job);
    for (int w = 0; w < n; w++) { memset(seen, 0, sizeof seen); r += try_kuhn(w); }
    return r;
}

static int brute(int w, int used)
{
    if (w == n) return 0;
    int best = brute(w + 1, used);                     /* worker w khaali rehta hai */
    for (int j = 0; j < m; j++) if (adj[w][j] && !(used >> j & 1)) { int x = 1 + brute(w + 1, used | 1 << j); if (x > best) best = x; }
    return best;
}

int main(void)
{
    for (int it = 0; it < 3000; it++) {
        n = rnd(1, 8); m = rnd(1, 8);
        int p = rnd(1, 4);
        for (int i = 0; i < n; i++) for (int j = 0; j < m; j++) adj[i][j] = rnd(0, 9) < p;
        int k = kuhn();
        int cnt = 0, wused[MX] = {0};                  /* assignment khud valid hona chahiye */
        for (int j = 0; j < m; j++) if (match_job[j] >= 0) { assert(adj[match_job[j]][j] && !wused[match_job[j]]); wused[match_job[j]] = 1; cnt++; }
        assert(cnt == k);
        Flow f;
        flow_init(&f, n + m + 2, n * m + n + m);
        for (int i = 0; i < n; i++) flow_add(&f, n + m, i, 1);
        for (int j = 0; j < m; j++) flow_add(&f, n + j, n + m + 1, 1);
        for (int i = 0; i < n; i++) for (int j = 0; j < m; j++) if (adj[i][j]) flow_add(&f, i, n + j, 1);
        assert(flow_max(&f, n + m, n + m + 1) == k && brute(0, 0) == k);
        flow_free(&f);
    }
    printf("p11 OK\n");
    return 0;
}
