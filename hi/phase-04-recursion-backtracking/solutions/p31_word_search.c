/* प्रश्न 31: Word search। क्या शब्द ग्रिड में है, जो
 *             क्षैतिज/ऊर्ध्वाधर पास के cells से बना हो, हर cell एक बार?
 *   board ABCE / SFCS / ADEE:  "ABCCED" हाँ, "SEE" हाँ, "ABCB" नहीं
 * हर शुरुआती cell के लिए: word[k] मिलाता DFS; cell को कुछ देर '#' से
 * overwrite करके इस्तेमाल हुआ चिह्नित करें, बाद में वापस करें (backtrack)।
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>

#define R 3
#define C 4
static char b[R][C + 1] = {"ABCE", "SFCS", "ADEE"};

int dfs(int r, int c, const char *w)
{
    if (*w == '\0') return 1;                               /* सब मेल खा गया */
    if (r < 0 || c < 0 || r >= R || c >= C || b[r][c] != *w) return 0;
    char save = b[r][c];
    b[r][c] = '#';                                          /* इस्तेमाल हुआ चिह्नित करें */
    int ok = dfs(r + 1, c, w + 1) || dfs(r - 1, c, w + 1) || dfs(r, c + 1, w + 1) || dfs(r, c - 1, w + 1);
    b[r][c] = save;                                         /* वापस करें */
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
    assert(exist("ADFBCCEESE"));        /* 10 cells से साँप की तरह: A D F B C C E E S E */
    assert(!exist("ABCESCFSADEEE"));    /* 13 अक्षर पर बोर्ड में सिर्फ़ 12 cells */
    assert(exist("A") && !exist("Z") && exist("ESCF"));
    char copy[R][C + 1];
    memcpy(copy, b, sizeof b);
    exist("ABCCED");
    assert(memcmp(copy, b, sizeof b) == 0);                 /* खोज के बाद बोर्ड वापस */
    printf("p31 OK\n");
    return 0;
}
