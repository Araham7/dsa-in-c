/* Problem 23: Longest substring that occurs at least TWICE (occurrences may overlap).
 *   "banana" -> "ana";  "abcd" -> ""
 * Key fact: if a repeated substring of length L exists, one of length L-1 does too
 * (drop its last char). So "exists(L)" is monotone -> BINARY SEARCH on L.
 * exists(L): put the double-hash of every window of length L into a hash set;
 * a repeat = a hash seen before.  Total O(n log n).
 * If several longest answers exist, any one is accepted (the test checks the length
 * and that the returned string really occurs twice).
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "hmap.h"
#include "rhash.h"
#include "rnd.h"

static int repeat_of_len(const RHash *h, int n, int L)   /* start of the 2nd occurrence's partner, or -1 */
{
    HMap *s = hm_new(n);
    int ans = -1;
    for (int i = 0; i + L <= n && ans < 0; i++) {
        long long v = (long long)rh_get(h, i, L), first;
        if (hm_get(s, v, &first)) ans = (int)first;
        else hm_put(s, v, i);
    }
    hm_free(s);
    return ans;
}

void longest_dup(const char *str, char *out)
{
    int n = (int)strlen(str), lo = 1, hi = n - 1, best_len = 0, best_at = 0;
    RHash h;
    rh_build(&h, str, n);
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2, at = repeat_of_len(&h, n, mid);
        if (at >= 0) { best_len = mid; best_at = at; lo = mid + 1; }
        else hi = mid - 1;
    }
    rh_free(&h);
    memcpy(out, str + best_at, best_len);
    out[best_len] = '\0';
}

int main(void)
{
    char out[300];
    longest_dup("banana", out); assert(strcmp(out, "ana") == 0);
    longest_dup("abcd", out);   assert(strcmp(out, "") == 0);
    longest_dup("aaaa", out);   assert(strcmp(out, "aaa") == 0);
    char s[200];
    for (int t = 0; t < 300; t++) {
        int n = rnd(0, 120);
        for (int i = 0; i < n; i++) s[i] = (char)('a' + rnd(0, 2));
        s[n] = '\0';
        int best = 0, at = 0;                            /* brute: every pair of starts */
        for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) {
            int L = 0;
            while (j + L < n && s[i + L] == s[j + L]) L++;
            if (L > best || (L == best && L > 0 && i < at)) { best = L; at = i; }
        }
        longest_dup(s, out);
        assert((int)strlen(out) == best);
        int found = 0;                                   /* it really appears twice */
        for (int i = 0; i + best <= n; i++) found += memcmp(s + i, out, best) == 0;
        assert(best == 0 || found >= 2);
    }
    printf("p23 OK\n");
    return 0;
}
