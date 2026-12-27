/* प्रश्न 07: Pacific Atlantic पानी बहाव। Heights grid; Pacific ऊपर और
 *             बाएँ किनारे छूता है, Atlantic नीचे और दाएँ। पानी ऐसे पड़ोसी की ओर
 *             बहता है जिसकी height <= current की हो। कौन से cells
 *             दोनों समुद्रों तक पहुँच सकते हैं?
 * बहाव उलटें: हर समुद्र से, चढ़ाई पर BFS (height >= वाले पड़ोसियों तक)।
 * दोनों searches से पहुँचे cells उत्तर हैं।  हर cell से search (O((R*C)^2)) की
 * जगह O(R*C), जो reference है।
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "rnd.h"

#define MAXC 25
static const int dr[] = {-1, 1, 0, 0}, dc[] = {0, 0, -1, 1};

static void uphill(int h[][MAXC], int R, int C, char seen[][MAXC], int pacific)
{
    int q[MAXC * MAXC], hd = 0, t = 0;
    for (int r = 0; r < R; r++) for (int c = 0; c < C; c++) {
        int edge = pacific ? (r == 0 || c == 0) : (r == R - 1 || c == C - 1);
        if (edge) { seen[r][c] = 1; q[t++] = r * MAXC + c; }
    }
    while (hd < t) {
        int id = q[hd++], r = id / MAXC, c = id % MAXC;
        for (int k = 0; k < 4; k++) {
            int nr = r + dr[k], nc = c + dc[k];
            if (nr < 0 || nc < 0 || nr >= R || nc >= C || seen[nr][nc] || h[nr][nc] < h[r][c]) continue;
            seen[nr][nc] = 1;
            q[t++] = nr * MAXC + nc;
        }
    }
}

int both_oceans(int h[][MAXC], int R, int C, char out[][MAXC])
{
    char p[MAXC][MAXC] = {{0}}, a[MAXC][MAXC] = {{0}};
    uphill(h, R, C, p, 1);
    uphill(h, R, C, a, 0);
    int n = 0;
    for (int r = 0; r < R; r++) for (int c = 0; c < C; c++) { out[r][c] = p[r][c] && a[r][c]; n += out[r][c]; }
    return n;
}

static void reaches(int h[][MAXC], int R, int C, int sr, int sc, int *pac, int *atl)   /* एक cell से ढलान पर search */
{
    char seen[MAXC][MAXC] = {{0}};
    int q[MAXC * MAXC], hd = 0, t = 0;
    seen[sr][sc] = 1; q[t++] = sr * MAXC + sc;
    *pac = *atl = 0;
    while (hd < t) {
        int id = q[hd++], r = id / MAXC, c = id % MAXC;
        if (r == 0 || c == 0) *pac = 1;
        if (r == R - 1 || c == C - 1) *atl = 1;
        for (int k = 0; k < 4; k++) { int nr = r + dr[k], nc = c + dc[k]; if (nr >= 0 && nc >= 0 && nr < R && nc < C && !seen[nr][nc] && h[nr][nc] <= h[r][c]) { seen[nr][nc] = 1; q[t++] = nr * MAXC + nc; } }
    }
}

int main(void)
{
    int h[MAXC][MAXC];
    char out[MAXC][MAXC];
    for (int it = 0; it < 200; it++) {
        int R = rnd(1, 15), C = rnd(1, 15);
        for (int r = 0; r < R; r++) for (int c = 0; c < C; c++) h[r][c] = rnd(0, 6);
        both_oceans(h, R, C, out);
        for (int r = 0; r < R; r++) for (int c = 0; c < C; c++) { int p, a; reaches(h, R, C, r, c, &p, &a); assert(out[r][c] == (p && a)); }
    }
    printf("p07 OK\n");
    return 0;
}
