/*
 * 18_flood_fill.c
 * ---------------
 * विषय : बिना backtracking के ग्रिड पर recursion (cells चिह्नित रहते हैं)।
 *         "Paint bucket" tool: एक cell के आसपास का जुड़ा क्षेत्र दोबारा रंगें।
 *         द्वीप गिनना = कितनी बार हम नया flood fill शुरू करते हैं।
 *
 *   fill(r, c): अगर सीमा से बाहर या पुराना रंग नहीं -> return
 *               (r, c) को दोबारा रंगें; 4 पड़ोसियों को fill करें
 * हर cell एक बार रंगा जाता है -> O(R * C)। (Phase 10 इसे DFS कहता है।)
 */

#include <stdio.h>
#include <assert.h>

#define R 5
#define C 6
static char grid[R][C + 1] = {
    "11000.",
    "11010.",
    "00011.",
    "10000.",
    "11011.",
};

void fill(int r, int c, char from, char to)
{
    if (r < 0 || r >= R || c < 0 || c >= C) return;   /* मानचित्र से बाहर */
    if (grid[r][c] != from) return;                    /* पानी या पहले देखा हुआ */
    grid[r][c] = to;
    fill(r + 1, c, from, to);
    fill(r - 1, c, from, to);
    fill(r, c + 1, from, to);
    fill(r, c - 1, from, to);
}

int main(void)
{
    int islands = 0;
    for (int r = 0; r < R; r++)
        for (int c = 0; c < C; c++)
            if (grid[r][c] == '1') {
                islands++;
                fill(r, c, '1', (char)('A' + islands - 1));   /* हर द्वीप को label करें */
            }
    for (int r = 0; r < R; r++) printf("%s\n", grid[r]);
    printf("islands: %d\n", islands);
    assert(islands == 4);
    return 0;
}
