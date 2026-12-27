/* प्रश्न 02: (a) Flood fill: cell (sr, sc) के region - उससे जुड़े समान मूल
 *                 रंग के सभी cells - को नए रंग से रंगें।
 *                 जाल: अगर नया रंग == पुराना रंग, तुरंत लौटें (वरना
 *                 "क्या यह पुराना रंग है?" परीक्षण कभी refill करना बंद नहीं करता)।
 *             (b) बंद islands गिनें: land regions (यहाँ 0 = ज़मीन, 1 = पानी) जो
 *                 border को नहीं छूते। तरकीब: पहले border छूने वाला हर land
 *                 region flood-fill करें, फिर बचे regions गिनें।
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "rnd.h"

#define MAXC 40
static const int dr[] = {-1, 1, 0, 0}, dc[] = {0, 0, -1, 1};

void flood(int img[][MAXC], int R, int C, int sr, int sc, int color)
{
    int old = img[sr][sc];
    if (old == color) return;
    int st[MAXC * MAXC * 4], top = 0;
    st[top++] = sr * MAXC + sc;
    img[sr][sc] = color;
    while (top) {
        int id = st[--top], r = id / MAXC, c = id % MAXC;
        for (int k = 0; k < 4; k++) {
            int nr = r + dr[k], nc = c + dc[k];
            if (nr < 0 || nc < 0 || nr >= R || nc >= C || img[nr][nc] != old) continue;
            img[nr][nc] = color;
            st[top++] = nr * MAXC + nc;
        }
    }
}

int closed_islands(int g[][MAXC], int R, int C)        /* g को नष्ट करता है */
{
    for (int r = 0; r < R; r++) for (int c = 0; c < C; c++)
        if ((r == 0 || c == 0 || r == R - 1 || c == C - 1) && g[r][c] == 0) flood(g, R, C, r, c, 1);
    int n = 0;
    for (int r = 0; r < R; r++) for (int c = 0; c < C; c++) if (g[r][c] == 0) { n++; flood(g, R, C, r, c, 1); }
    return n;
}

/* reference: हर land region को label करें, फिर जाँचें वह border छूता है या नहीं */
static int label_regions(int g[][MAXC], int R, int C, int lab[][MAXC])
{
    int n = 0;
    for (int r = 0; r < R; r++) for (int c = 0; c < C; c++) lab[r][c] = -1;
    for (int r = 0; r < R; r++) for (int c = 0; c < C; c++) {
        if (g[r][c] != 0 || lab[r][c] >= 0) continue;
        int changed = 1;
        lab[r][c] = n;
        while (changed) {                              /* धीमा पर साफ़ सही: stable होने तक बढ़ाएँ */
            changed = 0;
            for (int i = 0; i < R; i++) for (int j = 0; j < C; j++) if (lab[i][j] == n)
                for (int k = 0; k < 4; k++) { int a = i + dr[k], b = j + dc[k]; if (a >= 0 && b >= 0 && a < R && b < C && g[a][b] == 0 && lab[a][b] < 0) { lab[a][b] = n; changed = 1; } }
        }
        n++;
    }
    return n;
}

int main(void)
{
    int img[MAXC][MAXC] = {{1, 1, 1}, {1, 1, 0}, {1, 0, 1}};
    flood(img, 3, 3, 1, 1, 2);
    assert(img[0][0] == 2 && img[1][2] == 0 && img[2][2] == 1);
    flood(img, 3, 3, 0, 0, 2);                         /* समान रंग: लौटना है, loop नहीं */
    int g[MAXC][MAXC], lab[MAXC][MAXC];
    for (int it = 0; it < 200; it++) {
        int R = rnd(1, 15), C = rnd(1, 15);
        for (int r = 0; r < R; r++) for (int c = 0; c < C; c++) g[r][c] = rnd(0, 2) == 0;   /* ज़्यादातर ज़मीन (0) */
        int n = label_regions(g, R, C, lab), want = 0;
        for (int k = 0; k < n; k++) {
            int touches = 0;
            for (int r = 0; r < R; r++) for (int c = 0; c < C; c++) if (lab[r][c] == k && (r == 0 || c == 0 || r == R - 1 || c == C - 1)) touches = 1;
            want += !touches;
        }
        assert(closed_islands(g, R, C) == want);
    }
    printf("p02 OK\n");
    return 0;
}
