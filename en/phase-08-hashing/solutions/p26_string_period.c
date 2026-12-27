/* Problem 26: Smallest period p of a string: s is made of copies of s[0..p-1].
 *   "abcabcabc" -> 3;  "abab" -> 2;  "aaaa" -> 1;  "abcab" -> 5 (no full repeat)
 * p must divide n, and s has period p  <=>  s[0..n-p) == s[p..n)  (shift by p
 * lines up). With a rolling hash each check is O(1); try divisors of n in
 * increasing order.  O(n + d(n)).
 * Also used for: "is s a repeated substring?" (period < n).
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
        if (rnd(0, 3) == 0 && n) s[rnd(0, n - 1)] ^= 1;  /* sometimes break the pattern */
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
