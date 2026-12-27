/* সমস্যা 12: স্ট্রিং এমনভাবে সাজাও যাতে কোনো দুটি পাশাপাশি অক্ষর সমান না হয়
 *             (বা জানাও অসম্ভব)।
 *   "aab" -> "aba";   "aaab" -> অসম্ভব
 * সম্ভব  <=>  সবচেয়ে বেশি আসা অক্ষর সর্বোচ্চ ceil(n/2) বার আসে।
 * Greedy গঠন: অক্ষর frequency অনুযায়ী sort করো (সবচেয়ে বেশি আগে) আর
 * জোড় অবস্থান 0, 2, 4, ... ভরো তারপর বিজোড় 1, 3, 5, ... সবচেয়ে বেশি আসা
 * অক্ষর, আগে জোড় slot-এ রাখা, কখনো নিজেকে ছুঁতে পারে না।
 * যাচাই: output সমান প্রতিবেশী-হীন একটি permutation, আর
 * "অসম্ভব" গণনা শর্তের সাথে মেলে (আর ছোট input-এ brute force-এর সাথে)।
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "rnd.h"

int reorganize(const char *s, char *out)
{
    int n = (int)strlen(s), f[26] = {0}, order[26];
    for (int i = 0; i < n; i++) f[s[i] - 'a']++;
    for (int c = 0; c < 26; c++) order[c] = c;
    for (int i = 1; i < 26; i++) for (int j = i; j > 0 && f[order[j]] > f[order[j - 1]]; j--) { int t = order[j]; order[j] = order[j - 1]; order[j - 1] = t; }
    if (f[order[0]] > (n + 1) / 2) return 0;
    int pos = 0;
    for (int k = 0; k < 26; k++) {
        int c = order[k];
        for (int t = 0; t < f[c]; t++) {
            if (pos >= n) pos = 1;                     /* জোড় ভরে গেছে: বিজোড়ে এগোও */
            out[pos] = (char)('a' + c);
            pos += 2;
        }
    }
    out[n] = '\0';
    return 1;
}

static int found;
static void perm(char *s, int k, int n) { if (found) return; if (k == n) { found = 1; return; } for (int i = k; i < n; i++) { char t = s[k]; s[k] = s[i]; s[i] = t; if (k == 0 || s[k] != s[k - 1]) perm(s, k + 1, n); t = s[k]; s[k] = s[i]; s[i] = t; } }

int main(void)
{
    char out[64], s[64];
    assert(reorganize("aab", out) && !strcmp(out, "aba") && !reorganize("aaab", out));
    for (int it = 0; it < 5000; it++) {
        int n = rnd(1, it < 2000 ? 8 : 50);
        for (int i = 0; i < n; i++) s[i] = (char)('a' + rnd(0, 3));
        s[n] = '\0';
        int ok = reorganize(s, out);
        if (ok) {
            int a[26] = {0}, b[26] = {0};
            for (int i = 0; i < n; i++) { a[s[i] - 'a']++; b[out[i] - 'a']++; if (i) assert(out[i] != out[i - 1]); }
            assert(!memcmp(a, b, sizeof a));
        }
        if (n <= 8) { char c[64]; strcpy(c, s); found = 0; perm(c, 0, n); assert(ok == found); }
    }
    printf("p12 OK\n");
    return 0;
}
