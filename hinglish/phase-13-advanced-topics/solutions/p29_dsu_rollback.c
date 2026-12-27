/* Problem 29: UNDO kar sakne wala Union-Find: union(a, b), same(a, b), components(),
 *             save() -> ek checkpoint, rollback(checkpoint) -> tab se har union undo.
 * Offline dynamic connectivity, "choice try karo phir undo" backtracking, aadi mein use.
 * Niyam: union by SIZE, aur KOI path compression nahi (compression kai parents badalta hai,
 * jinhe record karna mehnga hoga). Har union ek badla parent aur
 * size stack par push karta hai; rollback pop karta hai. Union by size ki wajah se find O(log n) hai.
 * Har step par component labels ki poori copy rakhne wale brute force se jaancha gaya.
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "rnd.h"

#define N 60
static int par[N], sz[N], comps, stk[100000], top;       /* stk mein woh child root hai jo joda gaya tha */

static int find(int x) { while (par[x] != x) x = par[x]; return x; }
void dsu_init(int n) { for (int i = 0; i < n; i++) { par[i] = i; sz[i] = 1; } comps = n; top = 0; }
int dsu_union(int a, int b)
{
    a = find(a); b = find(b);
    if (a == b) return 0;
    if (sz[a] < sz[b]) { int t = a; a = b; b = t; }
    par[b] = a; sz[a] += sz[b]; comps--;
    stk[top++] = b;                                    /* undo ke liye kaafi: b ka parent a hai */
    return 1;
}
int save(void) { return top; }
void rollback(int cp) { while (top > cp) { int b = stk[--top], a = par[b]; sz[a] -= sz[b]; par[b] = b; comps++; } }

int main(void)
{
    static int lab[2000][N];                           /* brute: har safal union ke baad labels */
    for (int it = 0; it < 200; it++) {
        int n = rnd(1, N), steps = 0;
        dsu_init(n);
        for (int i = 0; i < n; i++) lab[0][i] = i;
        int cps[50], ncp = 0, cpstep[50];
        for (int op = 0; op < 1500; op++) {
            int t = rnd(0, 9), a = rnd(0, n - 1), b = rnd(0, n - 1);
            if (t < 5) {
                if (dsu_union(a, b)) {
                    steps++;
                    int la = lab[steps - 1][a], lb = lab[steps - 1][b];
                    for (int i = 0; i < n; i++) lab[steps][i] = lab[steps - 1][i] == lb ? la : lab[steps - 1][i];
                }
            } else if (t < 7) assert((find(a) == find(b)) == (lab[steps][a] == lab[steps][b]));
            else if (t == 7 && ncp < 50) { cps[ncp] = save(); cpstep[ncp] = steps; ncp++; }
            else if (t >= 8 && ncp) { int j = rnd(0, ncp - 1); rollback(cps[j]); steps = cpstep[j]; ncp = j; }   /* baad ke checkpoints khatam */
            int c = 0;
            for (int i = 0; i < n; i++) { int seen = 0; for (int j = 0; j < i && !seen; j++) seen = lab[steps][j] == lab[steps][i]; c += !seen; }
            assert(c == comps);
        }
    }
    printf("p29 OK\n");
    return 0;
}
