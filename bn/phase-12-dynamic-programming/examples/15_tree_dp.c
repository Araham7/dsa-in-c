/* উদাহরণ 15: TREE-তে DP - প্রতিটি node-এর উত্তর তার children-এর উত্তর থেকে
 *             (post-order), প্রায়ই প্রতি node-এ দুটি মান নিয়ে।
 * Maximum weight INDEPENDENT SET (কোনো দুটি বাছা node পাশাপাশি নয়) - "house robber III":
 *   take[v] = w[v] + children-এর ওপর skip[c]-এর যোগফল
 *   skip[v] = children-এর ওপর max(take[c], skip[c])-এর যোগফল
 *   answer  = max(take[root], skip[root])
 * একই tree-তে minimum VERTEX COVER-ও (প্রতিটি edge-এর একটি বাছা প্রান্ত থাকে):
 *   in[v]  = 1 + sum min(in[c], out[c])        out[v] = sum in[c]
 * (Kőnig / complement তথ্য যাচাই: tree-তে cover size = n - max independent set
 *  unit weight-এর জন্য।)
 * বাস্তব জীবন: party-তে employee ডাকা যেখানে কেউ তার সরাসরি
 * boss-এর সাথে আসে না, মোট মজা maximise করে (চিরাচরিত "company party" সমস্যা)।
 * উল্টো BFS ক্রমে iterative post-order - কোনো recursion depth সমস্যা নেই।
 * Subset-এ brute force দিয়ে যাচাই।
 */
#include <stdio.h>
#include <assert.h>
#include "../solutions/rnd.h"

#define MAXN 2000
static int parent[MAXN], order[MAXN], head[MAXN], nxt[MAXN];

long long max_independent(int n, const int *w, long long *cover)   /* parent[] দিয়ে দেওয়া tree, root 0 */
{
    static long long take[MAXN], skip[MAXN], cin[MAXN], cout[MAXN];
    for (int v = 0; v < n; v++) head[v] = -1;
    for (int v = 1; v < n; v++) { nxt[v] = head[parent[v]]; head[parent[v]] = v; }
    int h = 0, t = 0;
    order[t++] = 0;
    while (h < t) { int v = order[h++]; for (int c = head[v]; c != -1; c = nxt[c]) order[t++] = c; }
    for (int i = n - 1; i >= 0; i--) {                 /* উল্টো BFS ক্রম: parent-এর আগে children */
        int v = order[i];
        take[v] = w[v]; skip[v] = 0; cin[v] = 1; cout[v] = 0;
        for (int c = head[v]; c != -1; c = nxt[c]) {
            take[v] += skip[c];
            skip[v] += take[c] > skip[c] ? take[c] : skip[c];
            cin[v] += cin[c] < cout[c] ? cin[c] : cout[c];
            cout[v] += cin[c];                         /* v cover-এ নেই: প্রতিটি child থাকতে হবে */
        }
    }
    *cover = cin[0] < cout[0] ? cin[0] : cout[0];
    return take[0] > skip[0] ? take[0] : skip[0];
}

int main(void)
{
    int w[MAXN], ones[MAXN];
    long long cover;
    for (int i = 0; i < MAXN; i++) ones[i] = 1;
    for (int it = 0; it < 2000; it++) {
        int n = rnd(1, 15);
        for (int v = 1; v < n; v++) parent[v] = rnd(0, v - 1);
        for (int v = 0; v < n; v++) w[v] = rnd(0, 20);
        long long best = 0, best1 = 0, minc = n;
        for (int mask = 0; mask < (1 << n); mask++) {
            int indep = 1, isCover = 1;
            long long s = 0;
            for (int v = 1; v < n; v++) {
                int a = mask >> v & 1, b = mask >> parent[v] & 1;
                if (a && b) indep = 0;
                if (!a && !b) isCover = 0;
            }
            for (int v = 0; v < n; v++) if (mask >> v & 1) s += w[v];
            if (indep && s > best) best = s;
            if (indep && __builtin_popcount(mask) > best1) best1 = __builtin_popcount(mask);
            if (isCover && __builtin_popcount(mask) < minc) minc = __builtin_popcount(mask);
        }
        assert(max_independent(n, w, &cover) == best);
        assert(max_independent(n, ones, &cover) == best1 && cover == minc && cover == n - best1);
    }
    printf("tree DP OK\n");
    return 0;
}
