/* সমস্যা 31: Word search। শব্দটি কি গ্রিডে আছে, যা
 *             আনুভূমিক/উল্লম্ব পাশাপাশি ঘর দিয়ে গঠিত, প্রতিটি ঘর একবার?
 *   board ABCE / SFCS / ADEE:  "ABCCED" হ্যাঁ, "SEE" হ্যাঁ, "ABCB" না
 * প্রতিটি শুরুর ঘরে: word[k] মেলানো DFS; ঘরটিকে সাময়িকভাবে '#' দিয়ে
 * overwrite করে ব্যবহৃত চিহ্নিত করো, পরে ফিরিয়ে দাও (backtrack)।
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>

#define R 3
#define C 4
static char b[R][C + 1] = {"ABCE", "SFCS", "ADEE"};

int dfs(int r, int c, const char *w)
{
    if (*w == '\0') return 1;                               /* সব মিলেছে */
    if (r < 0 || c < 0 || r >= R || c >= C || b[r][c] != *w) return 0;
    char save = b[r][c];
    b[r][c] = '#';                                          /* ব্যবহৃত চিহ্নিত করো */
    int ok = dfs(r + 1, c, w + 1) || dfs(r - 1, c, w + 1) || dfs(r, c + 1, w + 1) || dfs(r, c - 1, w + 1);
    b[r][c] = save;                                         /* ফিরিয়ে দাও */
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
    assert(exist("ADFBCCEESE"));        /* 10টি ঘর দিয়ে সাপের মতো: A D F B C C E E S E */
    assert(!exist("ABCESCFSADEEE"));    /* 13টি অক্ষর কিন্তু বোর্ডে মাত্র 12টি ঘর */
    assert(exist("A") && !exist("Z") && exist("ESCF"));
    char copy[R][C + 1];
    memcpy(copy, b, sizeof b);
    exist("ABCCED");
    assert(memcmp(copy, b, sizeof b) == 0);                 /* খোঁজের পর বোর্ড ফিরে এসেছে */
    printf("p31 OK\n");
    return 0;
}
