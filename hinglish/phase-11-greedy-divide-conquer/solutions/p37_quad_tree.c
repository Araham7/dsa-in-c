/* Problem 37: n x n black/white image ka QUAD TREE banao (n power of two):
 *             agar ek square poora ek rang ka hai to woh LEAF hai; warna use
 *             chaar barabar quadrants (top-left, top-right, bottom-left, bottom-right) mein todo
 *             aur recurse karo.
 * 2-D grid par D&C. Ek jaise areas ek node mein compress hote hain - image
 * compression, map tiles, games mein collision detection aur region queries ke peeche ka idea.
 * Black pixels ke 2-D PREFIX SUM se har square par O(1) mein uniformity check
 * (Phase 3), isliye build kul milaakar O(n^2) hai.
 * Jaancha: tree ko wapas pixels mein decode karne par original image milti hai; node count
 * ek brute recursion se compare kiya jaata hai jo har square dobara scan karta hai.
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "rnd.h"

#define N 64
typedef struct Q { int leaf, val; struct Q *kid[4]; } Q;   /* kid: TL, TR, BL, BR */
static int img[N][N], pre[N + 1][N + 1];

static int black(int r, int c, int s) { return pre[r + s][c + s] - pre[r][c + s] - pre[r + s][c] + pre[r][c]; }

Q *build(int r, int c, int s)
{
    Q *q = calloc(1, sizeof(Q));
    int b = black(r, c, s);
    if (b == 0 || b == s * s) { q->leaf = 1; q->val = b ? 1 : 0; return q; }
    int h = s / 2;
    q->kid[0] = build(r, c, h);     q->kid[1] = build(r, c + h, h);
    q->kid[2] = build(r + h, c, h); q->kid[3] = build(r + h, c + h, h);
    return q;
}

static void paint(const Q *q, int r, int c, int s, int out[N][N])
{
    if (q->leaf) { for (int i = 0; i < s; i++) for (int j = 0; j < s; j++) out[r + i][c + j] = q->val; return; }
    int h = s / 2;
    paint(q->kid[0], r, c, h, out); paint(q->kid[1], r, c + h, h, out);
    paint(q->kid[2], r + h, c, h, out); paint(q->kid[3], r + h, c + h, h, out);
}
static int count(const Q *q) { if (q->leaf) return 1; int k = 1; for (int i = 0; i < 4; i++) k += count(q->kid[i]); return k; }
static void qfree(Q *q) { if (!q->leaf) for (int i = 0; i < 4; i++) qfree(q->kid[i]); free(q); }

static int brute_nodes(int r, int c, int s)
{
    int first = img[r][c], uniform = 1;
    for (int i = 0; i < s && uniform; i++) for (int j = 0; j < s; j++) if (img[r + i][c + j] != first) { uniform = 0; break; }
    if (uniform) return 1;
    int h = s / 2;
    return 1 + brute_nodes(r, c, h) + brute_nodes(r, c + h, h) + brute_nodes(r + h, c, h) + brute_nodes(r + h, c + h, h);
}

int main(void)
{
    static int back[N][N];
    for (int it = 0; it < 200; it++) {
        int n = 1 << rnd(0, 6), blob = rnd(0, 2);
        for (int i = 0; i < n; i++) for (int j = 0; j < n; j++)
            img[i][j] = blob ? ((i / 8 + j / 8) % 2 == 0 && rnd(0, 20)) : rnd(0, 1);   /* blocky ya noisy images */
        for (int i = 0; i <= n; i++) for (int j = 0; j <= n; j++) pre[i][j] = (i && j) ? img[i - 1][j - 1] + pre[i - 1][j] + pre[i][j - 1] - pre[i - 1][j - 1] : 0;
        Q *q = build(0, 0, n);
        paint(q, 0, 0, n, back);
        for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) assert(back[i][j] == img[i][j]);
        assert(count(q) == brute_nodes(0, 0, n));
        qfree(q);
    }
    printf("p37 OK\n");
    return 0;
}
