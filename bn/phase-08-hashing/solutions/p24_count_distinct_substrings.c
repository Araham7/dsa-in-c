/* সমস্যা 24: s-এর DISTINCT অ-ফাঁকা substring-এর সংখ্যা (n ~2000 পর্যন্ত)।
 *   "abab" -> 7  (a, b, ab, ba, aba, bab, abab)
 * প্রতিটি দৈর্ঘ্য L-এ প্রতিটি window-র double hash একটি set-এ রাখো,
 * distinct hash গোনো।  O(n^2) প্রত্যাশিত সময়।
 * (Suffix array/automata এটি O(n log n)/O(n)-এ করে - এই phase-এর বাইরে।)
 * আসল substring রেখে আর sort করে যাচাই।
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
        set = hm_new(n);                                 /* পরের দৈর্ঘ্যের জন্য নতুন set */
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
