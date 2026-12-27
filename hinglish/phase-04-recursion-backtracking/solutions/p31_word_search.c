/* Problem 31: Word search. Kya word grid mein hai, jo
 *             horizontally/vertically paas ke cells se bana ho, har cell ek baar?
 *   board ABCE / SFCS / ADEE:  "ABCCED" haan, "SEE" haan, "ABCB" nahi
 * Har start cell ke liye: word[k] match karta DFS; cell ko kuch der '#' se
 * overwrite karke use hua mark karo, baad mein wapas karo (backtrack).
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>

#define R 3
#define C 4
static char b[R][C + 1] = {"ABCE", "SFCS", "ADEE"};

int dfs(int r, int c, const char *w)
{
    if (*w == '\0') return 1;                               /* sab match ho gaya */
    if (r < 0 || c < 0 || r >= R || c >= C || b[r][c] != *w) return 0;
    char save = b[r][c];
    b[r][c] = '#';                                          /* use hua mark karo */
    int ok = dfs(r + 1, c, w + 1) || dfs(r - 1, c, w + 1) || dfs(r, c + 1, w + 1) || dfs(r, c - 1, w + 1);
    b[r][c] = save;                                         /* wapas karo */
    return ok;
}

int exist(const char *w)
{
    for (int r = 0; r < R; r++) for (int c = 0; c < C; c++) if (dfs(r, c, w)) return 1;
    return 0;
}

int main(void)
{
    assert(exist("ABCCED") && exist("SEE") && !exist("ABCB"));
    assert(exist("ADFBCCEESE"));        /* 10 cells se saanp ki tarah: A D F B C C E E S E */
    assert(!exist("ABCESCFSADEEE"));    /* 13 letters par board mein sirf 12 cells */
    assert(exist("A") && !exist("Z") && exist("ESCF"));
    char copy[R][C + 1];
    memcpy(copy, b, sizeof b);
    exist("ABCCED");
    assert(memcmp(copy, b, sizeof b) == 0);                 /* search ke baad board wapas */
    printf("p31 OK\n");
    return 0;
}
