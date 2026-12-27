/* प्रश्न 30: अक्षर एक-एक करके आते हैं। हर एक के बाद, अब तक ठीक एक बार आया
 *             पहला अक्षर print करें (कोई न हो तो '#')।
 *   "aabc" -> "a#bb"
 * count[26] और उम्मीदवारों की queue रखें; जब तक front की गिनती > 1 हो front से
 * pop करें। हर अक्षर queue में एक बार आता/जाता है -> कुल O(n)।
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "rnd.h"

void first_unique(const char *s, char *out)
{
    int cnt[26] = {0};
    char q[4096]; int head = 0, tail = 0;
    int i = 0;
    for (; s[i]; i++) {
        int c = s[i] - 'a';
        if (++cnt[c] == 1) q[tail++] = s[i];
        while (head < tail && cnt[q[head] - 'a'] > 1) head++;
        out[i] = head < tail ? q[head] : '#';
    }
    out[i] = '\0';
}

int main(void)
{
    char out[4096], s[4096];
    first_unique("aabc", out); assert(strcmp(out, "a#bb") == 0);
    first_unique("zz", out);   assert(strcmp(out, "z#") == 0);
    for (int t = 0; t < 200; t++) {
        int n = rnd(1, 300);
        for (int i = 0; i < n; i++) s[i] = (char)('a' + rnd(0, 5));
        s[n] = '\0';
        first_unique(s, out);
        for (int i = 0; i < n; i++) {                /* brute: पहले count-1 char के लिए prefix scan करें */
            char want = '#';
            for (int j = 0; j <= i && want == '#'; j++) {
                int c = 0;
                for (int k = 0; k <= i; k++) c += s[k] == s[j];
                if (c == 1) want = s[j];
            }
            assert(out[i] == want);
        }
    }
    printf("p30 OK\n");
    return 0;
}
