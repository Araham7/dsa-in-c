/* Problem 05: Repeatedly remove ADJACENT equal pairs (k = 2), and the general
 *             version removing k adjacent equal characters.
 *   "abbaca" -> "ca"   (bb goes, then aa goes)
 *   "deeedbbcccbdaa", k = 3 -> "aa"
 * Stack of (char, run count): when a run reaches k, pop it. O(n).
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "rnd.h"

void remove_k(const char *s, int k, char *out)
{
    char ch[512]; int cnt[512], top = 0;
    for (; *s; s++) {
        if (top && ch[top - 1] == *s) {
            if (++cnt[top - 1] == k) top--;               /* run complete: remove it */
        } else { ch[top] = *s; cnt[top] = 1; top++; }
    }
    int n = 0;
    for (int i = 0; i < top; i++) for (int j = 0; j < cnt[i]; j++) out[n++] = ch[i];
    out[n] = '\0';
}

void brute(const char *s, int k, char *out)                /* repeat until nothing changes */
{
    strcpy(out, s);
    for (int changed = 1; changed; ) {
        changed = 0;
        int n = (int)strlen(out);
        for (int i = 0; i + k <= n; i++) {
            int same = 1;
            for (int j = 1; j < k; j++) if (out[i + j] != out[i]) same = 0;
            if (same) { memmove(out + i, out + i + k, n - i - k + 1); changed = 1; break; }
        }
    }
}

int main(void)
{
    char out[512], ref[512], s[61];
    remove_k("abbaca", 2, out); assert(strcmp(out, "ca") == 0);
    remove_k("deeedbbcccbdaa", 3, out); assert(strcmp(out, "aa") == 0);
    for (int t = 0; t < 3000; t++) {
        int n = rnd(0, 40), k = rnd(2, 4);
        for (int i = 0; i < n; i++) s[i] = (char)('a' + rnd(0, 2));
        s[n] = '\0';
        remove_k(s, k, out);
        brute(s, k, ref);
        assert(strcmp(out, ref) == 0);
    }
    printf("p05 OK\n");
    return 0;
}
