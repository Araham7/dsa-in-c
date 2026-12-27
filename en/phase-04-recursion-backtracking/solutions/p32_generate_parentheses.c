/* Problem 32: Store all balanced parentheses strings of n pairs and check:
 *   - each is balanced (running depth never negative, ends at 0)
 *   - all are distinct and in lexicographic order ('(' < ')')
 *   - the count is Catalan(n)
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>

static char res[20000][20];
static int cnt;

void gen(char *buf, int pos, int open, int close, int n)
{
    if (pos == 2 * n) { buf[pos] = 0; strcpy(res[cnt++], buf); return; }
    if (open < n)     { buf[pos] = '('; gen(buf, pos + 1, open + 1, close, n); }
    if (close < open) { buf[pos] = ')'; gen(buf, pos + 1, open, close + 1, n); }
}

int balanced(const char *s)
{
    int d = 0;
    for (; *s; s++) { d += (*s == '(') ? 1 : -1; if (d < 0) return 0; }
    return d == 0;
}

int main(void)
{
    char buf[20];
    int catalan[] = {1, 1, 2, 5, 14, 42, 132, 429, 1430, 4862};
    for (int n = 0; n <= 9; n++) {
        cnt = 0;
        gen(buf, 0, 0, 0, n);
        assert(cnt == catalan[n]);
        for (int i = 0; i < cnt; i++) {
            assert(balanced(res[i]));
            if (i) assert(strcmp(res[i - 1], res[i]) < 0);
        }
    }
    cnt = 0; gen(buf, 0, 0, 0, 3);
    for (int i = 0; i < cnt; i++) printf("%s ", res[i]);
    printf("\np32 OK\n");
    return 0;
}
