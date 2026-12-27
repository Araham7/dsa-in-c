/* সমস্যা 01: Stack দিয়ে একটি স্ট্রিং উল্টাও আর শব্দের ক্রম উল্টাও।
 *   "stack" -> "kcats";   "I love C" -> "C love I"
 * প্রতিটি অক্ষর push করো, আবার pop করো: LIFO উল্টে দেয়। শব্দের জন্য অক্ষরের
 * বদলে শব্দের start/end অবস্থান push করো।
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
        st_start[top] = i; st_len[top] = j - i; top++;          /* শব্দ push করো */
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
