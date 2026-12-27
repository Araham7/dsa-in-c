/* Example 02: Z-ALGORITHM. z[i] = i se shuru hone wale sabse lambe substring ki lambai jo
 *             s ka PREFIX bhi hai.     s = "aabxaab" -> z = - 1 0 0 3 1 0
 * Window [l, r) = prefix se match karne wala sabse right segment use karke O(n) mein nikalta hai:
 * uske andar z[i] 0 ki jagah z[i - l] se shuru ho sakta hai.
 * Pattern search:  pattern + '$' + text  ka z - z == |pattern| wali har position
 * ek match hai ('$' kisi bhi string mein nahi aana chahiye).
 * Asli zindagi: KMP jaise hi kaam; kai logon ko Z yaad rakhna aasaan lagta hai.
 * O(n^2) definition se jaancha gaya.
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "../solutions/rnd.h"

void z_function(const char *s, int n, int *z)
{
    z[0] = n;
    for (int i = 1, l = 0, r = 0; i < n; i++) {
        z[i] = 0;
        if (i < r) z[i] = r - i < z[i - l] ? r - i : z[i - l];   /* window jo pehle se jaanti hai use dobara use karo */
        while (i + z[i] < n && s[z[i]] == s[i + z[i]]) z[i]++;
        if (i + z[i] > r) { l = i; r = i + z[i]; }
    }
}

int z_search(const char *t, const char *p, int *pos)
{
    char s[2048];
    int m = (int)strlen(p), n = (int)strlen(t), z[2048], k = 0;
    snprintf(s, sizeof s, "%s$%s", p, t);
    z_function(s, m + 1 + n, z);
    for (int i = m + 1; i < m + 1 + n; i++) if (z[i] >= m) pos[k++] = i - m - 1;
    return k;
}

int main(void)
{
    int z[2048], pos[2048];
    z_function("aabxaab", 7, z);
    assert(z[1] == 1 && z[2] == 0 && z[4] == 3 && z[5] == 1);
    char s[400], t[400], p[8];
    for (int it = 0; it < 3000; it++) {
        int n = rnd(1, 300);
        for (int i = 0; i < n; i++) s[i] = (char)('a' + rnd(0, 2));
        s[n] = '\0';
        z_function(s, n, z);
        for (int i = 1; i < n; i++) { int k = 0; while (i + k < n && s[k] == s[i + k]) k++; assert(z[i] == k); }
        int tn = rnd(0, 300), m = rnd(1, 5);
        for (int i = 0; i < tn; i++) t[i] = (char)('a' + rnd(0, 1));
        for (int i = 0; i < m; i++) p[i] = (char)('a' + rnd(0, 1));
        t[tn] = p[m] = '\0';
        int k = z_search(t, p, pos), j = 0;
        for (int i = 0; i + m <= tn; i++) if (!strncmp(t + i, p, m)) { assert(j < k && pos[j] == i); j++; }
        assert(j == k);
    }
    printf("Z-algorithm OK\n");
    return 0;
}
