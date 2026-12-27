/* प्रश्न 02: संतुलित कोष्ठक ( ) [ ] { } < > पहली error के index के साथ
 *             (संतुलित हो तो -1)। एक brute-force checker से जाँचा गया जो
 *             बार-बार पास के मेल खाते जोड़े मिटाता है जब तक कुछ न बदले।
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "rnd.h"

static const char *OPEN = "([{<", *CLOSE = ")]}>";

int check(const char *s)
{
    char st[512]; int pos[512], top = 0;
    for (int i = 0; s[i]; i++) {
        const char *o = strchr(OPEN, s[i]), *c = strchr(CLOSE, s[i]);
        if (o) { st[top] = s[i]; pos[top++] = i; }
        else if (c) {
            if (!top || st[top - 1] != OPEN[c - CLOSE]) return i;
            top--;
        }
    }
    return top ? pos[top - 1] : -1;
}

int brute_balanced(const char *s)
{
    char b[512];
    strcpy(b, s);
    for (int changed = 1; changed; ) {
        changed = 0;
        for (int i = 0; b[i] && b[i + 1]; i++) {
            const char *o = strchr(OPEN, b[i]);
            if (o && b[i + 1] == CLOSE[o - OPEN]) { memmove(b + i, b + i + 2, strlen(b + i + 2) + 1); changed = 1; break; }
        }
    }
    return b[0] == '\0';
}

int main(void)
{
    assert(check("{[<()>]}") == -1 && check("(]") == 1 && check("((") == 1 && check(")(") == 0);
    char s[41];
    const char *all = "()[]{}<>";
    for (int t = 0; t < 20000; t++) {
        int n = rnd(0, 20);
        for (int i = 0; i < n; i++) s[i] = all[rnd(0, 7)];
        s[n] = '\0';
        assert((check(s) == -1) == brute_balanced(s));
    }
    printf("p02 OK\n");
    return 0;
}
