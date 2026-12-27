/* प्रश्न 25: दो स्ट्रिंग का सबसे लंबा common SUBSTRING (लगातार!)।
 *   "ABABC", "BABCA" -> "BABC"
 * लंबाई L पर binary search (monotone, P23 की तरह):
 *   exists(L): a की सभी लंबाई-L windows के hashes एक set में डालें,
 *              b की windows में hit के लिए scan करें।
 * दोनों स्ट्रिंग के लिए समान RHash parameters इस्तेमाल होते हैं, इसलिए बराबर text => बराबर hash।
 * O(n*m) DP (Phase 12 की झलक) से जाँचा गया: dp[i][j] = dp[i-1][j-1] + 1।
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "hmap.h"
#include "rhash.h"
#include "rnd.h"

static int common_of_len(const RHash *ha, int n, const RHash *hb, int m, int L)  /* b में start या -1 */
{
    HMap *s = hm_new(n);
    for (int i = 0; i + L <= n; i++) hm_put(s, (long long)rh_get(ha, i, L), 1);
    int at = -1;
    for (int j = 0; j + L <= m && at < 0; j++) if (hm_has(s, (long long)rh_get(hb, j, L))) at = j;
    hm_free(s);
    return at;
}

int lcs_substring(const char *a, const char *b, char *out)
{
    int n = (int)strlen(a), m = (int)strlen(b), lo = 1, hi = n < m ? n : m, best = 0, at = 0;
    RHash ha, hb;
    rh_build(&ha, a, n); rh_build(&hb, b, m);
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2, j = common_of_len(&ha, n, &hb, m, mid);
        if (j >= 0) { best = mid; at = j; lo = mid + 1; } else hi = mid - 1;
    }
    rh_free(&ha); rh_free(&hb);
    memcpy(out, b + at, best);
    out[best] = '\0';
    return best;
}

int main(void)
{
    char out[200];
    assert(lcs_substring("ABABC", "BABCA", out) == 4 && strcmp(out, "BABC") == 0);
    assert(lcs_substring("abc", "xyz", out) == 0);
    char a[150], b[150];
    static int dp[151][151];
    for (int t = 0; t < 300; t++) {
        int n = rnd(0, 120), m = rnd(0, 120), best = 0;
        for (int i = 0; i < n; i++) a[i] = (char)('a' + rnd(0, 2));
        for (int i = 0; i < m; i++) b[i] = (char)('a' + rnd(0, 2));
        a[n] = b[m] = '\0';
        for (int i = 1; i <= n; i++) for (int j = 1; j <= m; j++) {
            dp[i][j] = a[i - 1] == b[j - 1] ? dp[i - 1][j - 1] + 1 : 0;
            if (dp[i][j] > best) best = dp[i][j];
        }
        int got = lcs_substring(a, b, out);
        assert(got == best && strstr(a, out) && strstr(b, out));
    }
    printf("p25 OK\n");
    return 0;
}
