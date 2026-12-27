/*
 * 17_generate_parentheses.c
 * -------------------------
 * Topic : Backtracking with CONSTRAINTS that prune invalid prefixes early.
 *
 * All balanced strings of n pairs of parentheses. n = 3:
 *   ((()))  (()())  (())()  ()(())  ()()()
 * Rules while building left to right:
 *   - may add '(' if open < n
 *   - may add ')' if close < open   (never close more than opened)
 * Every branch leads to a valid answer, so nothing is wasted.
 * The count is the Catalan number C(2n, n) / (n + 1): 1, 1, 2, 5, 14, 42, 132 ...
 */

#include <stdio.h>
#include <assert.h>

static long long count;

void gen(char *buf, int pos, int open, int close, int n, int print)
{
    if (pos == 2 * n) {
        buf[pos] = '\0';
        if (print) printf("%s ", buf);
        count++;
        return;
    }
    if (open < n)     { buf[pos] = '('; gen(buf, pos + 1, open + 1, close, n, print); }
    if (close < open) { buf[pos] = ')'; gen(buf, pos + 1, open, close + 1, n, print); }
}

int main(void)
{
    char buf[40];
    gen(buf, 0, 0, 0, 3, 1);
    printf("\n");
    assert(count == 5);
    long long catalan[] = {1, 1, 2, 5, 14, 42, 132, 429, 1430, 4862, 16796, 58786, 208012};
    for (int n = 0; n <= 12; n++) {
        count = 0;
        gen(buf, 0, 0, 0, n, 0);
        assert(count == catalan[n]);
    }
    printf("counts for n = 0..12 match the Catalan numbers\n");
    return 0;
}
