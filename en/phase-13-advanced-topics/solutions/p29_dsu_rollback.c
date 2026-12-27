/* Problem 29: Union-Find that can UNDO: union(a, b), same(a, b), components(),
 *             save() -> a checkpoint, rollback(checkpoint) -> undo every union since.
 * Used in offline dynamic connectivity, "try a choice then undo" backtracking, etc.
 * Rules: union by SIZE, and NO path compression (compression changes many parents,
 * which would be expensive to record). Each union pushes the one changed parent and
 * size onto a stack; rollback pops. find is O(log n) because of union by size.
 * Checked against a brute force that keeps a full copy of component labels per step.
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "rnd.h"

#define N 60
static int par[N], sz[N], comps, stk[100000], top;       /* stk holds the child root that was attached */

static int find(int x) { while (par[x] != x) x = par[x]; return x; }
void dsu_init(int n) { for (int i = 0; i < n; i++) { par[i] = i; sz[i] = 1; } comps = n; top = 0; }
int dsu_union(int a, int b)
{
    a = find(a); b = find(b);
    if (a == b) return 0;
    if (sz[a] < sz[b]) { int t = a; a = b; b = t; }
    par[b] = a; sz[a] += sz[b]; comps--;
    stk[top++] = b;                                    /* enough to undo: b's parent is a */
    return 1;
}
int save(void) { return top; }
void rollback(int cp) { while (top > cp) { int b = stk[--top], a = par[b]; sz[a] -= sz[b]; par[b] = b; comps++; } }

int main(void)
{
    static int lab[2000][N];                           /* brute: labels after each successful union */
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
            else if (t >= 8 && ncp) { int j = rnd(0, ncp - 1); rollback(cps[j]); steps = cpstep[j]; ncp = j; }   /* later checkpoints die */
            int c = 0;
            for (int i = 0; i < n; i++) { int seen = 0; for (int j = 0; j < i && !seen; j++) seen = lab[steps][j] == lab[steps][i]; c += !seen; }
            assert(c == comps);
        }
    }
    printf("p29 OK\n");
    return 0;
}
