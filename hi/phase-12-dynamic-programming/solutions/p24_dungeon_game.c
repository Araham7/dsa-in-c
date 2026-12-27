/* प्रश्न 24: Dungeon game। एक knight top-left से शुरू होता है और उसे सिर्फ़ right/down चलते हुए
 *             bottom-right पर princess तक पहुँचना है। Cell values उसकी health में जुड़ती हैं (या,
 *             ऋणात्मक हों तो घटती हैं), जो हर समय >= 1 रहनी चाहिए।
 *             न्यूनतम starting health?
 * आगे जाना काम नहीं करता (अब तक के best path को बाद में ज़्यादा health चाहिए हो सकती है)।
 * Princess से उल्टा भरें:
 *   need[r][c] = max(1, min(need[r+1][c], need[r][c+1]) - g[r][c])
 * "need" = cell (r, c) में घुसते समय ज़रूरी न्यूनतम health।
 * Brute force से जाँचा: हर path के लिए, ज़रूरी start health
 * 1 - (उसके साथ न्यूनतम prefix sum) है, कम से कम 1; paths पर न्यूनतम लें।
 */
#include <stdio.h>
#include <assert.h>
#include "rnd.h"

#define MAXC 12
int min_health(int R, int C, int g[][MAXC])
{
    int need[MAXC + 1][MAXC + 1];
    for (int r = R - 1; r >= 0; r--) for (int c = C - 1; c >= 0; c--) {
        int next;
        if (r == R - 1 && c == C - 1) next = 1;        /* आख़िरी cell के बाद उसे बस ज़िंदा रहना है */
        else if (r == R - 1) next = need[r][c + 1];
        else if (c == C - 1) next = need[r + 1][c];
        else next = need[r + 1][c] < need[r][c + 1] ? need[r + 1][c] : need[r][c + 1];
        int h = next - g[r][c];
        need[r][c] = h < 1 ? 1 : h;
    }
    return need[0][0];
}

static int best;
static void paths(int r, int c, int R, int C, int g[][MAXC], int sum, int minpref)
{
    sum += g[r][c];
    if (sum < minpref) minpref = sum;
    if (r == R - 1 && c == C - 1) { int h = 1 - minpref; if (h < 1) h = 1; if (h < best) best = h; return; }
    if (r + 1 < R) paths(r + 1, c, R, C, g, sum, minpref);
    if (c + 1 < C) paths(r, c + 1, R, C, g, sum, minpref);
}

int main(void)
{
    int d[MAXC][MAXC] = {{-2, -3, 3}, {-5, -10, 1}, {10, 30, -5}};
    assert(min_health(3, 3, d) == 7);
    int g[MAXC][MAXC];
    for (int it = 0; it < 3000; it++) {
        int R = rnd(1, 7), C = rnd(1, 7);
        for (int r = 0; r < R; r++) for (int c = 0; c < C; c++) g[r][c] = rnd(-10, 6);
        best = 1 << 30;
        paths(0, 0, R, C, g, 0, 0);
        assert(min_health(R, C, g) == best);
    }
    printf("p24 OK\n");
    return 0;
}
