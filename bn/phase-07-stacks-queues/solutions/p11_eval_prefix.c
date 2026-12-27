/* সমস্যা 11: PREFIX expression (operand-এর আগে operator) দুভাবে evaluate করো:
 *   (a) stack দিয়ে ডান-থেকে-বাঁয়ে স্ক্যান (প্রথম pop = বাম operand)
 *   (b) recursion: eval() একটি token পড়ে; operator হলে সে তার
 *       দুটি operand eval() দুবার ডেকে evaluate করে - expression tree অন্তর্নিহিত।
 * দুটোকেই random prefix expression-এ মিলতে হবে।
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <assert.h>
#include "rnd.h"

static long long ap(long long a, char o, long long b) { return o == '+' ? a + b : o == '-' ? a - b : a * b; }

long long eval_stack(const char *e)
{
    char buf[1024], *tok[512]; int n = 0, top = 0; long long st[512];
    strcpy(buf, e);
    for (char *t = strtok(buf, " "); t; t = strtok(NULL, " ")) tok[n++] = t;
    for (int i = n - 1; i >= 0; i--) {
        if (isdigit((unsigned char)tok[i][0])) st[top++] = atoll(tok[i]);
        else { long long a = st[--top], b = st[--top]; st[top++] = ap(a, tok[i][0], b); }
    }
    return st[0];
}

static char *toks[512]; static int pos;
static long long rec(void)
{
    char *t = toks[pos++];
    if (isdigit((unsigned char)t[0])) return atoll(t);
    long long a = rec(), b = rec();                     /* prefix-এ বাম operand আগে আসে */
    return ap(a, t[0], b);
}
long long eval_rec(const char *e)
{
    static char buf[1024]; int n = 0;
    strcpy(buf, e);
    for (char *t = strtok(buf, " "); t; t = strtok(NULL, " ")) toks[n++] = t;
    pos = 0;
    return rec();
}

static void gen(char *s, int depth)
{
    if (depth == 0 || rnd(0, 2) == 0) { char n[8]; snprintf(n, sizeof n, "%d ", rnd(0, 9)); strcat(s, n); return; }
    char o[3] = {"+-*"[rnd(0, 2)], ' ', 0};
    strcat(s, o);
    gen(s, depth - 1);
    gen(s, depth - 1);
}

int main(void)
{
    assert(eval_stack("- * 2 3 4") == 2 && eval_rec("- * 2 3 4") == 2);   /* 2*3 - 4 */
    char s[1024];
    for (int t = 0; t < 3000; t++) {
        s[0] = '\0';
        gen(s, 6);
        assert(eval_stack(s) == eval_rec(s));
    }
    printf("p11 OK\n");
    return 0;
}
