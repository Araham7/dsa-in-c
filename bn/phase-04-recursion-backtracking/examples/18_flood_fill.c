/*
 * 18_flood_fill.c
 * ---------------
 * বিষয় : backtracking ছাড়া গ্রিডে recursion (ঘর চিহ্নিত থাকে)।
 *         "Paint bucket" tool: একটি ঘরের চারপাশের সংযুক্ত অংশ আবার রাঙাও।
 *         দ্বীপ গোনা = কতবার আমরা নতুন flood fill শুরু করি।
 *
 *   fill(r, c): সীমার বাইরে বা পুরোনো রঙ না হলে -> return
 *               (r, c) আবার রাঙাও; 4 প্রতিবেশী fill করো
 * প্রতিটি ঘর একবার রাঙানো হয় -> O(R * C)। (Phase 10 একে DFS বলে।)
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
    if (r < 0 || r >= R || c < 0 || c >= C) return;   /* মানচিত্রের বাইরে */
    if (grid[r][c] != from) return;                    /* জল বা আগে দেখা */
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
                fill(r, c, '1', (char)('A' + islands - 1));   /* প্রতিটি দ্বীপে লেবেল দাও */
            }
    for (int r = 0; r < R; r++) printf("%s\n", grid[r]);
    printf("islands: %d\n", islands);
    assert(islands == 4);
    return 0;
}
