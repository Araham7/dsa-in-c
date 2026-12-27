/* Example 08: EDIT DISTANCE (Levenshtein): fewest insertions, deletions and
 *             replacements to turn a into b.   "horse" -> "ros" = 3
 * STATE      D[i][j] = distance between a[0..i) and b[0..j)
 * TRANSITION if a[i-1] == b[j-1]: D[i-1][j-1]                 (free)
 *            else 1 + min( D[i-1][j-1]  replace,
 *                          D[i-1][j]    delete a[i-1],
 *                          D[i][j-1]    insert b[j-1] )
 * BASE       D[i][0] = i (delete everything), D[0][j] = j (insert everything)
 * We also print the actual EDIT SCRIPT by walking the table back.
 * Real life: spell checkers ("did you mean...?"), DNA alignment, fuzzy search.
 * Checked against BFS over strings (the true shortest edit sequence) for tiny inputs.
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "../solutions/rnd.h"

#define MAXL 64
static int D[MAXL + 1][MAXL + 1];
static int min3(int a, int b, int c) { int m = a < b ? a : b; return m < c ? m : c; }

int edit(const char *a, const char *b, int print)
{
    int m = (int)strlen(a), n = (int)strlen(b);
    for (int i = 0; i <= m; i++) D[i][0] = i;
    for (int j = 0; j <= n; j++) D[0][j] = j;
    for (int i = 1; i <= m; i++) for (int j = 1; j <= n; j++)
        D[i][j] = a[i - 1] == b[j - 1] ? D[i - 1][j - 1] : 1 + min3(D[i - 1][j - 1], D[i - 1][j], D[i][j - 1]);
    if (print) {
        char steps[3 * MAXL][40]; int k = 0;
        for (int i = m, j = n; i || j; ) {
            if (i && j && a[i - 1] == b[j - 1]) { i--; j--; }
            else if (i && j && D[i][j] == D[i - 1][j - 1] + 1) { snprintf(steps[k++], 40, "replace '%c' with '%c'", a[i - 1], b[j - 1]); i--; j--; }
            else if (i && D[i][j] == D[i - 1][j] + 1) { snprintf(steps[k++], 40, "delete '%c'", a[i - 1]); i--; }
            else { snprintf(steps[k++], 40, "insert '%c'", b[j - 1]); j--; }
        }
        printf("\"%s\" -> \"%s\" in %d steps:\n", a, b, D[m][n]);
        while (k) printf("   %s\n", steps[--k]);
    }
    return D[m][n];
}

/* BFS over all strings over {a,b} up to length 6: true minimum edits */
static int bfs(const char *a, const char *b)
{
    static int dist[1 << 8][7];                        /* string = (bits, length) */
    static int q[(1 << 8) * 7][2];
    memset(dist, -1, sizeof dist);
    int sa = 0, la = (int)strlen(a), sb = 0, lb = (int)strlen(b), h = 0, t = 0;
    for (int i = 0; i < la; i++) sa |= (a[i] == 'b') << i;
    for (int i = 0; i < lb; i++) sb |= (b[i] == 'b') << i;
    dist[sa][la] = 0; q[t][0] = sa; q[t][1] = la; t++;
    while (h < t) {
        int s = q[h][0], l = q[h][1]; h++;
        if (s == sb && l == lb) return dist[s][l];
        int nx[64][2], k = 0;
        for (int p = 0; p < l; p++) {                  /* delete p, replace p */
            int low = s & ((1 << p) - 1), high = s >> (p + 1);
            nx[k][0] = low | (high << p); nx[k][1] = l - 1; k++;
            nx[k][0] = s ^ (1 << p); nx[k][1] = l; k++;
        }
        if (l < 6) for (int p = 0; p <= l; p++) for (int c = 0; c < 2; c++) {   /* insert c at p */
            int low = s & ((1 << p) - 1), high = s >> p;
            nx[k][0] = low | (c << p) | (high << (p + 1)); nx[k][1] = l + 1; k++;
        }
        for (int i = 0; i < k; i++) if (dist[nx[i][0]][nx[i][1]] < 0) { dist[nx[i][0]][nx[i][1]] = dist[s][l] + 1; q[t][0] = nx[i][0]; q[t][1] = nx[i][1]; t++; }
    }
    return -1;
}

int main(void)
{
    assert(edit("horse", "ros", 1) == 3 && edit("intention", "execution", 0) == 5);
    char a[8], b[8];
    for (int it = 0; it < 1000; it++) {
        int m = rnd(0, 5), n = rnd(0, 5);
        for (int i = 0; i < m; i++) a[i] = rnd(0, 1) ? 'a' : 'b';
        for (int i = 0; i < n; i++) b[i] = rnd(0, 1) ? 'a' : 'b';
        a[m] = b[n] = '\0';
        assert(edit(a, b, 0) == bfs(a, b));
    }
    printf("edit distance OK\n");
    return 0;
}
