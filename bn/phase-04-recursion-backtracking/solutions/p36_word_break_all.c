/* সমস্যা 36: Word break II। s-এ এমনভাবে স্পেস বসাও যাতে প্রতিটি শব্দ
 *             অভিধানে থাকে; সব বাক্যের তালিকা দাও।
 *   s = "catsanddog", dict = {cat, cats, and, sand, dog}
 *     -> "cat sand dog", "cats and dog"
 * বিকল্প: বর্তমান অবস্থানে কোন অভিধান-শব্দ মেলে।
 * "বাকিটা কি ভাঙা যায়?" memoize করো যাতে হতাশাজনক অবস্থান prune হয়।
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>

static const char *dict[] = {"cat", "cats", "and", "sand", "dog", "pine", "apple", "pen", "applepen", "pineapple"};
static const int D = 10;
static char out[64][64];
static int cnt;
static signed char can_memo[64];          /* -1 অজানা, 0 না, 1 হ্যাঁ */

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
    if (pos == n) { cur[len - 1] = '\0'; strcpy(out[cnt++], cur); return; }   /* শেষের স্পেস সরাও */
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
