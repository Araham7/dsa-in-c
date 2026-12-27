/* সমস্যা 18: Shortest common SUPERsequence: ক্ষুদ্রতম স্ট্রিং যাতে a আর b দুটোই
 *             subsequence হিসেবে থাকে। একটি বানাও।   "abac", "cab" -> "cabac" (দৈর্ঘ্য 5)
 * দৈর্ঘ্য = |a| + |b| - LCS(a, b)। LCS table-এ উল্টো চলে বানাও:
 * মেলা অক্ষর একবার লেখা হয়; নইলে যে দিক থেকে সরছি
 * সেই দিকের অক্ষর লেখো। শেষে যেকোনো স্ট্রিংয়ের বাকি অংশ যোগ করো।
 * যাচাই: ফলে দুটি স্ট্রিং subsequence হিসেবে আছে আর সঠিক দৈর্ঘ্য
 * (ছোট alphabet-এ সেই দৈর্ঘ্যের সব স্ট্রিংয়ে brute force-এর সাথে তুলনা)।
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "rnd.h"

#define MAXL 60
static int L[MAXL + 1][MAXL + 1];

int scs(const char *a, const char *b, char *out)
{
    int m = (int)strlen(a), n = (int)strlen(b);
    for (int i = 0; i <= m; i++) for (int j = 0; j <= n; j++)
        L[i][j] = (!i || !j) ? 0 : a[i - 1] == b[j - 1] ? L[i - 1][j - 1] + 1 : (L[i - 1][j] > L[i][j - 1] ? L[i - 1][j] : L[i][j - 1]);
    int k = m + n - L[m][n], i = m, j = n;
    out[k] = '\0';
    while (i && j) {
        if (a[i - 1] == b[j - 1]) { out[--k] = a[i - 1]; i--; j--; }
        else if (L[i - 1][j] >= L[i][j - 1]) out[--k] = a[--i];
        else out[--k] = b[--j];
    }
    while (i) out[--k] = a[--i];
    while (j) out[--k] = b[--j];
    return m + n - L[m][n];
}

static int is_subseq(const char *s, const char *t) { for (; *t; t++) if (*s == *t) s++; return !*s; }

int main(void)
{
    char out[2 * MAXL + 1];
    assert(scs("abac", "cab", out) == 5 && is_subseq("abac", out) && is_subseq("cab", out));
    char a[8], b[8], t[16];
    for (int it = 0; it < 1500; it++) {
        int m = rnd(0, 5), n = rnd(0, 5);
        for (int i = 0; i < m; i++) a[i] = (char)('a' + rnd(0, 1));
        for (int i = 0; i < n; i++) b[i] = (char)('a' + rnd(0, 1));
        a[m] = b[n] = '\0';
        int k = scs(a, b, out);
        assert((int)strlen(out) == k && is_subseq(a, out) && is_subseq(b, out));
        int found_shorter = 0;                         /* {a,b}-তে k-1 দৈর্ঘ্যের কোনো স্ট্রিং দুটোকে ধারণ করে না */
        if (k > 0) for (int code = 0; code < (1 << (k - 1)) && !found_shorter; code++) {
            for (int i = 0; i < k - 1; i++) t[i] = (code >> i & 1) ? 'b' : 'a';
            t[k - 1] = '\0';
            found_shorter = is_subseq(a, t) && is_subseq(b, t);
        }
        assert(!found_shorter);
    }
    printf("p18 OK\n");
    return 0;
}
