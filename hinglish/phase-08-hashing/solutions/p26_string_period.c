/* Problem 26: String ka sabse chhota period p: s, s[0..p-1] ki copies se bana hai.
 *   "abcabcabc" -> 3;  "abab" -> 2;  "aaaa" -> 1;  "abcab" -> 5 (koi poora repeat nahi)
 * p ko n ko bhaag dena chahiye, aur s ka period p hai  <=>  s[0..n-p) == s[p..n)  (p se khiskaane par
 * line milti hai). Rolling hash ke saath har check O(1) hai; n ke divisors ko
 * badhte kram mein try karo.  O(n + d(n)).
 * Iske liye bhi use hota hai: "kya s ek dohraya substring hai?" (period < n).
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "rhash.h"
#include "rnd.h"

int smallest_period(const char *s)
{
    int n = (int)strlen(s);
    if (n == 0) return 0;
    RHash h;
    rh_build(&h, s, n);
    int ans = n;
    for (int p = 1; p < n; p++)
        if (n % p == 0 && rh_get(&h, 0, n - p) == rh_get(&h, p, n - p)) { ans = p; break; }
    rh_free(&h);
    return ans;
}

int main(void)
{
    assert(smallest_period("abcabcabc") == 3 && smallest_period("abab") == 2 && smallest_period("aaaa") == 1 && smallest_period("abcab") == 5);
    char s[300];
    for (int t = 0; t < 3000; t++) {
        int p = rnd(1, 6), reps = rnd(1, 8), n = 0;
        char unit[8];
        for (int i = 0; i < p; i++) unit[i] = (char)('a' + rnd(0, 1));
        for (int r = 0; r < reps; r++) for (int i = 0; i < p; i++) s[n++] = unit[i];
        if (rnd(0, 3) == 0 && n) s[rnd(0, n - 1)] ^= 1;  /* kabhi-kabhi pattern todo */
        s[n] = '\0';
        int want = n;
        for (int q = 1; q <= n; q++) {
            if (n % q) continue;
            int ok = 1;
            for (int i = q; i < n && ok; i++) ok = s[i] == s[i - q];
            if (ok) { want = q; break; }
        }
        assert(smallest_period(s) == want);
    }
    printf("p26 OK\n");
    return 0;
}
