/* Problem 01: Stack se ek string ulto aur WORDS ka kram ulto.
 *   "stack" -> "kcats";   "I love C" -> "C love I"
 * Har character push karo, wapas pop karo: LIFO ulat deta hai. Words ke liye, characters
 * ki jagah word ki start/end positions push karo.
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>

void reverse_str(char *s)
{
    char st[256];
    int top = 0, n = (int)strlen(s);
    for (int i = 0; i < n; i++) st[top++] = s[i];
    for (int i = 0; i < n; i++) s[i] = st[--top];
}

void reverse_words(const char *in, char *out)
{
    int st_start[128], st_len[128], top = 0;
    for (int i = 0; in[i]; ) {
        while (in[i] == ' ') i++;
        if (!in[i]) break;
        int j = i;
        while (in[j] && in[j] != ' ') j++;
        st_start[top] = i; st_len[top] = j - i; top++;          /* word push karo */
        i = j;
    }
    int k = 0;
    while (top) {
        top--;
        if (k) out[k++] = ' ';
        memcpy(out + k, in + st_start[top], st_len[top]);
        k += st_len[top];
    }
    out[k] = '\0';
}

int main(void)
{
    char a[] = "stack", out[64];
    reverse_str(a); assert(strcmp(a, "kcats") == 0);
    reverse_words("I love C", out);           assert(strcmp(out, "C love I") == 0);
    reverse_words("  data   structures ", out); assert(strcmp(out, "structures data") == 0);
    reverse_words("", out);                   assert(strcmp(out, "") == 0);
    printf("p01 OK\n");
    return 0;
}
