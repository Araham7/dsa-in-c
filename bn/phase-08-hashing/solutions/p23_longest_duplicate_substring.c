/* সমস্যা 23: দীর্ঘতম substring যা অন্তত দুবার আসে (উপস্থিতি overlap করতে পারে)।
 *   "banana" -> "ana";  "abcd" -> ""
 * মূল তথ্য: দৈর্ঘ্য L-এর পুনরাবৃত্ত substring থাকলে L-1-এরও আছে
 * (তার শেষ char সরাও)। তাই "exists(L)" monotone -> L-এ BINARY SEARCH।
 * exists(L): দৈর্ঘ্য L-এর প্রতিটি window-র double-hash একটি hash set-এ রাখো;
 * repeat = আগে দেখা hash।  মোট O(n log n)।
 * একাধিক দীর্ঘতম উত্তর থাকলে যেকোনো একটি গ্রহণযোগ্য (পরীক্ষা দৈর্ঘ্য যাচাই করে
 * আর ফেরত দেওয়া স্ট্রিং সত্যিই দুবার আসে কি না)।
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "hmap.h"
#include "rhash.h"
#include "rnd.h"

static int repeat_of_len(const RHash *h, int n, int L)   /* দ্বিতীয় উপস্থিতির সঙ্গীর start, বা -1 */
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
        int best = 0, at = 0;                            /* brute: start-এর প্রতিটি জোড়া */
        for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) {
            int L = 0;
            while (j + L < n && s[i + L] == s[j + L]) L++;
            if (L > best || (L == best && L > 0 && i < at)) { best = L; at = i; }
        }
        longest_dup(s, out);
        assert((int)strlen(out) == best);
        int found = 0;                                   /* এটি সত্যিই দুবার আসে */
        for (int i = 0; i + best <= n; i++) found += memcmp(s + i, out, best) == 0;
        assert(best == 0 || found >= 2);
    }
    printf("p23 OK\n");
    return 0;
}
