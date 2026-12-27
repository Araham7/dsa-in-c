/* সমস্যা 33: প্রতিটি vertex-এর জন্য সেই vertex সরানোর পর graph-এ কতগুলো
 *             connected component? (Articulation point ঠিক সেই
 *             vertex যেখানে এই সংখ্যা বাড়ে।)
 * Low-link DFS এটি সরাসরি দেয়। u সরালে u-এর নিজের component ভাঙে
 *     pieces = (u-এর DFS child v যার low[v] >= tin[u]: প্রতিটি এমন subtree বিচ্ছিন্ন হয়)
 *            + (1 যদি u DFS root না হয়: u-এর ওপরের অংশ, বাকি সব
 *                 child-সহ যারা u পেরিয়ে উঠতে পারে, একসাথে থাকে)
 * (একা vertex: 0 pieces - তার component শুধু মিলিয়ে যায়)
 * বাকি component অক্ষত থাকে, তাই
 *     answer[u] = total_components - 1 + pieces.
 * Brute force দিয়ে যাচাই: u delete করে component গোনো।
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "graph.h"

static int *tin, *low, *cut, timer;

static void dfs(const Graph *g, int u, int in_edge)
{
    tin[u] = low[u] = timer++;
    for (int e = g->head[u]; e != -1; e = g->next[e]) {
        if ((e ^ 1) == in_edge) continue;
        int v = g->to[e];
        if (tin[v] >= 0) { if (tin[v] < low[u]) low[u] = tin[v]; continue; }
        dfs(g, v, e);
        if (low[v] < low[u]) low[u] = low[v];
        if (low[v] >= tin[u]) cut[u]++;               /* v-এর subtree শুধু u-তে ঝুলে আছে */
    }
}

void components_after_removal(const Graph *g, int *ans)
{
    int n = g->n, comps = 0;
    tin = malloc(n * sizeof(int)); low = malloc(n * sizeof(int)); cut = calloc(n, sizeof(int));
    char *is_root = calloc(n, 1);
    for (int i = 0; i < n; i++) tin[i] = -1;
    timer = 0;
    for (int s = 0; s < n; s++) if (tin[s] < 0) { comps++; is_root[s] = 1; dfs(g, s, -1); }
    for (int u = 0; u < n; u++) {
        int pieces = cut[u] + (is_root[u] ? 0 : 1);    /* root-এর ওপরে কিছু নেই */
        ans[u] = comps - 1 + pieces;
    }
    free(tin); free(low); free(cut); free(is_root);
}

static int count_without(const Graph *g, int skip)
{
    int n = g->n, c = 0, *st = malloc((g->m + 1) * sizeof(int));
    char *seen = calloc(n, 1);
    for (int s = 0; s < n; s++) {
        if (seen[s] || s == skip) continue;
        c++;
        int top = 0; st[top++] = s; seen[s] = 1;
        while (top) { int u = st[--top]; for (int e = g->head[u]; e != -1; e = g->next[e]) { int v = g->to[e]; if (v != skip && !seen[v]) { seen[v] = 1; st[top++] = v; } } }
    }
    free(st); free(seen);
    return c;
}

int main(void)
{
    for (int it = 0; it < 1000; it++) {
        int n = rnd(1, 25), m = rnd(0, 35);
        Graph g;
        g_random(&g, n, m, 0, 0, 1, 1);
        int ans[25];
        components_after_removal(&g, ans);
        for (int u = 0; u < n; u++) assert(ans[u] == count_without(&g, u));
        g_free(&g);
    }
    printf("p33 OK\n");
    return 0;
}
