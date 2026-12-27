/* Problem 24: Number of DISTINCT non-empty substrings of s (n up to ~2000).
 *   "abab" -> 7  (a, b, ab, ba, aba, bab, abab)
 * For each length L, insert the double hash of every window into a set,
 * count the distinct hashes.  O(n^2) expected time.
 * (Suffix arrays/automata do it in O(n log n)/O(n) - beyond this phase.)
 * Checked against storing the actual substrings and sorting them.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "hmap.h"
#include "rhash.h"
#include "rnd.h"

long long distinct_substrings(const char *s)
{
    int n = (int)strlen(s);
    RHash h;
    rh_build(&h, s, n);
    long long total = 0;
    HMap *set = hm_new(n);
    for (int L = 1; L <= n; L++) {
        for (int i = 0; i + L <= n; i++) hm_put(set, (long long)rh_get(&h, i, L), 1);
        total += set->used;
        hm_free(set);
        set = hm_new(n);                                 /* fresh set for the next length */
    }
    hm_free(set);
    rh_free(&h);
    return total;
}

static int cmps(const void *a, const void *b) { return strcmp(*(char *const *)a, *(char *const *)b); }

int main(void)
{
    assert(distinct_substrings("abab") == 7 && distinct_substrings("aaa") == 3 && distinct_substrings("") == 0);
    char s[64];
    char *subs[64 * 65 / 2];
    for (int t = 0; t < 200; t++) {
        int n = rnd(0, 60), k = 0;
        for (int i = 0; i < n; i++) s[i] = (char)('a' + rnd(0, 2));
        s[n] = '\0';
        for (int i = 0; i < n; i++) for (int L = 1; i + L <= n; L++) {
            subs[k] = malloc(L + 1); memcpy(subs[k], s + i, L); subs[k][L] = '\0'; k++;
        }
        qsort(subs, k, sizeof(char *), cmps);
        long long want = 0;
        for (int i = 0; i < k; i++) if (i == 0 || strcmp(subs[i], subs[i - 1]) != 0) want++;
        for (int i = 0; i < k; i++) free(subs[i]);
        assert(distinct_substrings(s) == want);
    }
    printf("p24 OK\n");
    return 0;
}
