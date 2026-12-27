/* Problem 22: Remove k digits from a number (string) to make it as SMALL as
 *             possible.  "1432219", k=3 -> "1219";  "10200", k=1 -> "200";  "10", k=2 -> "0"
 * Greedy with a monotonic (increasing) stack: while the previous digit is BIGGER
 * than the current one and removals remain, remove it (a smaller digit earlier
 * makes the number smaller). Remove leftover k from the end; strip leading zeros.
 * Verified by brute force over all ways to delete k digits.
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "rnd.h"

void remove_k(const char *num, int k, char *out)
{
    char st[128]; int top = 0;
    for (const char *p = num; *p; p++) {
        while (k && top && st[top - 1] > *p) { top--; k--; }
        st[top++] = *p;
    }
    top -= k;                                         /* still have removals: drop from the end */
    if (top < 0) top = 0;
    int start = 0;
    while (start < top && st[start] == '0') start++;  /* leading zeros */
    if (start == top) { strcpy(out, "0"); return; }
    memcpy(out, st + start, top - start);
    out[top - start] = '\0';
}

static void norm(char *s) { int i = 0; while (s[i] == '0' && s[i + 1]) i++; memmove(s, s + i, strlen(s + i) + 1); if (!*s) strcpy(s, "0"); }
static int less_num(const char *a, const char *b) { size_t x = strlen(a), y = strlen(b); return x != y ? x < y : strcmp(a, b) < 0; }

int main(void)
{
    char out[128];
    remove_k("1432219", 3, out); assert(strcmp(out, "1219") == 0);
    remove_k("10200", 1, out);   assert(strcmp(out, "200") == 0);
    remove_k("10", 2, out);      assert(strcmp(out, "0") == 0);
    char s[16], best[16], cand[16];
    for (int t = 0; t < 2000; t++) {
        int n = rnd(1, 12), k = rnd(0, n);
        for (int i = 0; i < n; i++) s[i] = (char)('0' + rnd(0, 9));
        s[n] = '\0';
        best[0] = '\0';
        for (int m = 0; m < (1 << n); m++) {
            if (__builtin_popcount(m) != k) continue;
            int c = 0;
            for (int i = 0; i < n; i++) if (!(m >> i & 1)) cand[c++] = s[i];
            cand[c] = '\0';
            if (!c) strcpy(cand, "0");
            norm(cand);
            if (!best[0] || less_num(cand, best)) strcpy(best, cand);
        }
        remove_k(s, k, out);
        assert(strcmp(out, best) == 0);
    }
    printf("p22 OK\n");
    return 0;
}
