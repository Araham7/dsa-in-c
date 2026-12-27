/* Problem 36: Word break II. Insert spaces into s so every word is in the
 *             dictionary; list ALL sentences.
 *   s = "catsanddog", dict = {cat, cats, and, sand, dog}
 *     -> "cat sand dog", "cats and dog"
 * Choice: which dictionary word matches at the current position.
 * Memoize "can the rest be broken at all?" to prune hopeless positions.
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>

static const char *dict[] = {"cat", "cats", "and", "sand", "dog", "pine", "apple", "pen", "applepen", "pineapple"};
static const int D = 10;
static char out[64][64];
static int cnt;
static signed char can_memo[64];          /* -1 unknown, 0 no, 1 yes */

int can(const char *s, int pos)
{
    int n = (int)strlen(s);
    if (pos == n) return 1;
    if (can_memo[pos] >= 0) return can_memo[pos];
    for (int w = 0; w < D; w++) {
        int L = (int)strlen(dict[w]);
        if (pos + L <= n && !strncmp(s + pos, dict[w], L) && can(s, pos + L)) return can_memo[pos] = 1;
    }
    return can_memo[pos] = 0;
}

void build(const char *s, int pos, char *cur, int len)
{
    int n = (int)strlen(s);
    if (pos == n) { cur[len - 1] = '\0'; strcpy(out[cnt++], cur); return; }   /* drop trailing space */
    if (!can(s, pos)) return;                                                   /* prune */
    for (int w = 0; w < D; w++) {
        int L = (int)strlen(dict[w]);
        if (pos + L > n || strncmp(s + pos, dict[w], L)) continue;
        memcpy(cur + len, dict[w], L);
        cur[len + L] = ' ';
        build(s, pos + L, cur, len + L + 1);
    }
}

int run(const char *s)
{
    char cur[128];
    cnt = 0;
    memset(can_memo, -1, sizeof can_memo);
    build(s, 0, cur, 0);
    return cnt;
}

int main(void)
{
    assert(run("catsanddog") == 2);
    for (int i = 0; i < cnt; i++) printf("\"%s\"\n", out[i]);
    assert(run("pineapplepenapple") == 3);
    assert(run("catsandog") == 0);
    printf("p36 OK\n");
    return 0;
}
