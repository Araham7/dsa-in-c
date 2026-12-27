/* Problem 08: Kya n vertices aur undirected edges ki list ek TREE banati hai?
 *   Tree  <=>  theek n - 1 edges AUR connected  (tab koi cycle nahi ho sakti)
 *           <=>  theek n - 1 edges AUR koi cycle nahi   (tab connected hona hi chahiye)
 * Union-find: same set mein pehle se maujood do vertices ko jodne wali koi bhi edge cycle band karti hai.
 * Redundant edge count bhi return karta hai. Brute force se jaancha (connectivity ke liye
 * BFS, edge count).
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "rnd.h"

static int find(int *p, int x) { while (p[x] != x) x = p[x] = p[p[x]]; return x; }

int valid_tree(int n, int (*e)[2], int m)
{
    if (m != n - 1) return 0;
    int *p = malloc(n * sizeof(int)), ok = 1;
    for (int i = 0; i < n; i++) p[i] = i;
    for (int i = 0; i < m && ok; i++) {
        int a = find(p, e[i][0]), b = find(p, e[i][1]);
        if (a == b) ok = 0;                            /* cycle (ya self-loop) */
        else p[a] = b;
    }
    free(p);
    return ok;
}

int main(void)
{
    int a[][2] = {{0, 1}, {0, 2}, {0, 3}, {1, 4}}, b[][2] = {{0, 1}, {1, 2}, {2, 3}, {1, 3}, {1, 4}};
    assert(valid_tree(5, a, 4) && !valid_tree(5, b, 5));
    int e[20][2];
    for (int it = 0; it < 5000; it++) {
        int n = rnd(1, 10), m = rnd(n - 2 < 0 ? 0 : n - 2, n);
        for (int i = 0; i < m; i++) { e[i][0] = rnd(0, n - 1); e[i][1] = rnd(0, n - 1); }
        int seen[10] = {0}, q[10], h = 0, t = 0;       /* BFS connectivity */
        seen[0] = 1; q[t++] = 0;
        while (h < t) { int u = q[h++]; for (int i = 0; i < m; i++) for (int s = 0; s < 2; s++) if (e[i][s] == u && !seen[e[i][1 - s]]) { seen[e[i][1 - s]] = 1; q[t++] = e[i][1 - s]; } }
        int want = m == n - 1 && t == n;
        assert(valid_tree(n, e, m) == want);
    }
    printf("p08 OK\n");
    return 0;
}
