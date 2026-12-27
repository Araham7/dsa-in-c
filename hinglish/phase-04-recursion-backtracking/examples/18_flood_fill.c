/*
 * 18_flood_fill.c
 * ---------------
 * Topic : BINA backtracking ke grid par recursion (cells marked rehte hain).
 *         "Paint bucket" tool: ek cell ke aas-paas ka juda area dobara rango.
 *         Islands ginna = kitni baar hum naya flood fill shuru karte hain.
 *
 *   fill(r, c): agar seema se bahar ya purana rang nahi -> return
 *               (r, c) ko dobara rango; 4 padosiyon ko fill karo
 * Har cell ek baar ranga jaata hai -> O(R * C). (Phase 10 ise DFS kehta hai.)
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
    if (r < 0 || r >= R || c < 0 || c >= C) return;   /* map se bahar */
    if (grid[r][c] != from) return;                    /* paani ya pehle dekha hua */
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
                fill(r, c, '1', (char)('A' + islands - 1));   /* har island ko label karo */
            }
    for (int r = 0; r < R; r++) printf("%s\n", grid[r]);
    printf("islands: %d\n", islands);
    assert(islands == 4);
    return 0;
}
