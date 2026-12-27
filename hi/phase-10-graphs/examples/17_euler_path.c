/* उदाहरण 17: EULER PATH / CIRCUIT - ऐसा walk जो हर EDGE ठीक एक बार इस्तेमाल करे।
 *
 * Directed graph, मौजूदगी (बिना edges वाले vertices छोड़कर, बाकी connected होने चाहिए):
 *   circuit: हर vertex की in-degree == out-degree
 *   path:    ठीक एक vertex का out - in = 1 (START), एक का in - out = 1
 *            (END), बाकी सब balanced
 * HIERHOLZER: start से unused edges पर तब तक चलें जब तक अटक न जाएँ; वापस
 * आते समय (post-order) vertices लिखें; अंत में उलटें। अटकना-और-पीछे-हटना
 * छोटे detour loops को अपने आप main walk में जोड़ देता है। O(E)।
 * असल ज़िंदगी: Konigsberg bridges पहेली (Euler, 1736); pen उठाए बिना
 * figure बनाना; हर सड़क cover करने वाला snow-plough या postman route;
 * DNA fragments को जोड़ना (de Bruijn graphs)।
 * जाँचा: परिणाम हर edge एक बार इस्तेमाल करता है और लगातार vertices जुड़े हैं।
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "../solutions/graph.h"

/* path लंबाई (E + 1) लौटाता है या Euler path न हो तो 0 */
int euler_path(const Graph *g, int *path)
{
    int n = g->n, *in = calloc(n, sizeof(int)), *out = calloc(n, sizeof(int));
    for (int u = 0; u < n; u++) for (int e = g->head[u]; e != -1; e = g->next[e]) { out[u]++; in[g->to[e]]++; }
    int start = -1, plus = 0, minus = 0;
    for (int u = 0; u < n; u++) {
        if (out[u] - in[u] == 1) { plus++; start = u; }
        else if (in[u] - out[u] == 1) minus++;
        else if (in[u] != out[u]) { plus = 99; }
    }
    if (!((plus == 0 && minus == 0) || (plus == 1 && minus == 1))) { free(in); free(out); return 0; }
    if (start < 0) for (int u = 0; u < n; u++) if (out[u]) { start = u; break; }
    if (start < 0) { free(in); free(out); path[0] = 0; return 1; }   /* कोई edges ही नहीं */

    int *it = malloc(n * sizeof(int)), *st = malloc((g->m + 1) * sizeof(int)), top = 0, k = 0;
    for (int u = 0; u < n; u++) it[u] = g->head[u];    /* हर vertex की अगली unused edge */
    st[top++] = start;
    while (top) {
        int u = st[top - 1];
        if (it[u] != -1) { int e = it[u]; it[u] = g->next[e]; st[top++] = g->to[e]; }   /* एक unused edge पर चलें */
        else path[k++] = st[--top];                    /* अटक गए: u लिखें (post-order) */
    }
    for (int i = 0; i < k / 2; i++) { int t = path[i]; path[i] = path[k - 1 - i]; path[k - 1 - i] = t; }
    free(in); free(out); free(it); free(st);
    return k == g->m + 1 ? k : 0;                      /* कम: edges सब connected नहीं थीं */
}

int main(void)
{
    /* figure-eight: 0->1->2->0 और 0->3->4->0 */
    Graph g;
    g_init(&g, 5, 6);
    int ed[][2] = {{0, 1}, {1, 2}, {2, 0}, {0, 3}, {3, 4}, {4, 0}};
    for (int i = 0; i < 6; i++) g_add(&g, ed[i][0], ed[i][1], 1);
    int p[64];
    int k = euler_path(&g, p);
    printf("Euler circuit:");
    for (int i = 0; i < k; i++) printf(" %d", p[i]);
    printf("\n");
    assert(k == 7 && p[0] == p[6]);
    g_free(&g);

    for (int iter = 0; iter < 1000; iter++) {          /* random walk से graphs बनाएँ -> Euler path होना ही चाहिए */
        int n = rnd(1, 8), len = rnd(0, 25), walk[30];
        g_init(&g, n, len + 1);
        walk[0] = rnd(0, n - 1);
        for (int i = 1; i <= len; i++) { walk[i] = rnd(0, n - 1); g_add(&g, walk[i - 1], walk[i], 1); }
        int *path = malloc((len + 2) * sizeof(int));
        k = euler_path(&g, path);
        assert(k == len + 1);
        int *used = calloc(len + 1, sizeof(int));      /* हर edge ठीक एक बार इस्तेमाल हुई */
        for (int i = 0; i + 1 < k; i++) {
            int found = 0;
            for (int e = g.head[path[i]]; e != -1 && !found; e = g.next[e]) if (g.to[e] == path[i + 1] && !used[e]) { used[e] = 1; found = 1; }
            assert(found);
        }
        free(path); free(used); g_free(&g);
    }
    printf("Euler path OK\n");
    return 0;
}
