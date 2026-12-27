/* प्रश्न 04: सबसे लंबे VALID (सही बने) parentheses SUBSTRING की लंबाई।
 *   "(()" -> 2,  ")()())" -> 4,  "" -> 0
 * INDICES का stack जिसके नीचे एक "base" हो = वर्तमान valid run से ठीक पहले का
 * index (-1 से शुरू)।
 *   '(' -> push i
 *   ')' -> pop; अगर stack अब ख़ाली है, i push करें (नया base); वरना
 *          length = i - top   (top = इस valid run से पहले का index)
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "rnd.h"

int longest_valid(const char *s)
{
    int st[512], top = 0, best = 0;
    st[top++] = -1;
    for (int i = 0; s[i]; i++) {
        if (s[i] == '(') st[top++] = i;
        else {
            top--;
            if (top == 0) st[top++] = i;                 /* बिना मेल ')': नया base */
            else if (i - st[top - 1] > best) best = i - st[top - 1];
        }
    }
    return best;
}

static int valid(const char *s, int a, int b)           /* s[a..b) संतुलित? */
{
    int d = 0;
    for (int i = a; i < b; i++) { d += s[i] == '(' ? 1 : -1; if (d < 0) return 0; }
    return d == 0;
}

int main(void)
{
    assert(longest_valid("(()") == 2 && longest_valid(")()())") == 4 && longest_valid("") == 0 && longest_valid("()(())") == 6);
    char s[61];
    for (int t = 0; t < 3000; t++) {
        int n = rnd(0, 40), best = 0;
        for (int i = 0; i < n; i++) s[i] = rnd(0, 1) ? '(' : ')';
        s[n] = '\0';
        for (int a = 0; a < n; a++) for (int b = a + 2; b <= n; b += 2) if (b - a > best && valid(s, a, b)) best = b - a;
        assert(longest_valid(s) == best);
    }
    printf("p04 OK\n");
    return 0;
}
