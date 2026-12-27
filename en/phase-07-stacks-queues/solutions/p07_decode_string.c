/* Problem 07: Decode strings like  k[encoded]  meaning 'encoded' repeated k times.
 *   "3[a]2[bc]" -> "aaabcbc",   "3[a2[c]]" -> "accaccacc",   "2[abc]3[cd]ef" -> "abcabccdcdcdef"
 * Two stacks: counts and partially built strings.
 *   digit -> build k
 *   '['   -> push (current string, k); start a fresh current string
 *   ']'   -> pop (prev, k); current = prev + current repeated k times
 *   letter-> append to current
 */
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <assert.h>

#define MAXL 4096

void decode(const char *s, char *out)
{
    static char str_stack[32][MAXL];
    int cnt_stack[32], top = 0, k = 0;
    char cur[MAXL] = "";
    for (; *s; s++) {
        if (isdigit((unsigned char)*s)) k = k * 10 + (*s - '0');
        else if (*s == '[') {
            strcpy(str_stack[top], cur);
            cnt_stack[top++] = k;
            cur[0] = '\0';
            k = 0;
        } else if (*s == ']') {
            char rep[MAXL] = "";
            int times = cnt_stack[--top];
            for (int i = 0; i < times; i++) strcat(rep, cur);
            strcpy(cur, str_stack[top]);
            strcat(cur, rep);
        } else {
            size_t n = strlen(cur);
            cur[n] = *s; cur[n + 1] = '\0';
        }
    }
    strcpy(out, cur);
}

int main(void)
{
    char out[MAXL];
    decode("3[a]2[bc]", out);        assert(strcmp(out, "aaabcbc") == 0);
    decode("3[a2[c]]", out);         assert(strcmp(out, "accaccacc") == 0);
    decode("2[abc]3[cd]ef", out);    assert(strcmp(out, "abcabccdcdcdef") == 0);
    decode("10[x]", out);            assert(strcmp(out, "xxxxxxxxxx") == 0);
    decode("abc", out);              assert(strcmp(out, "abc") == 0);
    printf("p07 OK\n");
    return 0;
}
