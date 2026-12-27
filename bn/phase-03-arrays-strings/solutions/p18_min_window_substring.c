/* সমস্যা 18: ন্যূনতম window substring। s-এর ক্ষুদ্রতম substring যাতে t-এর প্রতিটি
 *             অক্ষর আছে (সংখ্যাসহ)।
 *   s = "ADOBECODEBANC", t = "ABC" -> "BANC"
 * পরিবর্তনশীল window, shortest-valid template:
 *   need[c]  = t-এর কতগুলো c লাগে;  missing = এখনো দরকারি মোট অক্ষর
 *   s[r] যোগ: কমানোর আগে need[s[r]] > 0 হলে missing--
 *   যতক্ষণ missing == 0: window লিখে রাখো, তারপর s[l] সরাও (need[s[l]] > 0 হলে missing++)
 * O(|s| + |t|)
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "common_rand.h"

/* দৈর্ঘ্য ফেরত দেয় (না থাকলে 0) আর শুরুর index *start দিয়ে */
int min_window(const char *s, const char *t, int *start)
{
    int need[256] = {0}, missing = 0;
    for (const char *p = t; *p; p++) { need[(unsigned char)*p]++; missing++; }
    int n = (int)strlen(s), l = 0, best = n + 1;
    *start = 0;
    for (int r = 0; r < n; r++) {
        if (need[(unsigned char)s[r]]-- > 0) missing--;       /* এখনো দরকার ছিল */
        while (missing == 0) {
            if (r - l + 1 < best) { best = r - l + 1; *start = l; }
            if (++need[(unsigned char)s[l++]] > 0) missing++;  /* একটি দরকারি অক্ষর সরানো হলো */
        }
    }
    return best == n + 1 ? 0 : best;
}

int main(void)
{
    int st;
    int len = min_window("ADOBECODEBANC", "ABC", &st);
    assert(len == 4 && strncmp("ADOBECODEBANC" + st, "BANC", 4) == 0);
    assert(min_window("a", "aa", &st) == 0);
    assert(min_window("aa", "aa", &st) == 2);

    char s[81], t[6];
    for (int it = 0; it < 300; it++) {
        int n = rnd_range(0, 80), m = rnd_range(1, 5);
        for (int i = 0; i < n; i++) s[i] = (char)('a' + rnd_range(0, 3));
        for (int i = 0; i < m; i++) t[i] = (char)('a' + rnd_range(0, 3));
        s[n] = t[m] = '\0';
        int want = 0;
        for (int l = 0; l < n; l++) for (int r = l; r < n; r++) {
            int c[4] = {0}, ok = 1;
            for (int k = l; k <= r; k++) c[s[k] - 'a']++;
            for (int k = 0; k < m; k++) if (--c[t[k] - 'a'] < 0) { ok = 0; break; }
            if (ok && (want == 0 || r - l + 1 < want)) want = r - l + 1;
        }
        assert(min_window(s, t, &st) == want);
    }
    printf("p18 OK\n");
    return 0;
}
