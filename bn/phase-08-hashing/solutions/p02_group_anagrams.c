/* সমস্যা 02: একে অপরের anagram এমন শব্দ group করো।
 *   ["eat","tea","tan","ate","nat","bat"] -> [eat tea ate] [tan nat] [bat]
 * Group-এর key = শব্দের অক্ষর SORTED ("aet")।  Map: key স্ট্রিং -> group id।
 * এখানে map key হলো sorted স্ট্রিংয়ের 64-bit hash; কারণ দুটি আলাদা
 * sorted স্ট্রিং সংঘর্ষ করতে পারে, group তার sorted key-ও রাখে আর আমরা তা তুলনা করি।
 * Group প্রথম উপস্থিতির ক্রমে আসে; শব্দ তাদের input ক্রম রাখে।
 * O(n^2) "প্রতিটি জোড়া sorted রূপে তুলনা" দিয়ে যাচাই।
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <assert.h>
#include "hmap.h"
#include "rnd.h"

#define MAXW 16
static int cmpc(const void *x, const void *y) { return *(const char *)x - *(const char *)y; }
static uint64_t fnv64(const char *s) { uint64_t h = 1469598103934665603ULL; while (*s) { h ^= (unsigned char)*s++; h *= 1099511628211ULL; } return h; }

/* group[i] = শব্দ i-এর group নম্বর (0, 1, 2 ... প্রথম উপস্থিতির ক্রমে); #groups ফেরত দেয় */
int group_anagrams(char words[][MAXW], int n, int *group)
{
    char (*keys)[MAXW] = malloc((n + 1) * sizeof *keys);   /* প্রতিটি group-এর sorted key */
    HMap *m = hm_new(n);                                   /* hash -> সেই hash-এর প্রথম group */
    int *next_same_hash = malloc((n + 1) * sizeof(int));   /* hash ভাগ করা group-এর chain */
    int g = 0;
    for (int i = 0; i < n; i++) {
        char k[MAXW];
        strcpy(k, words[i]);
        qsort(k, strlen(k), 1, cmpc);
        long long h = (long long)fnv64(k), gid = hm_get_or(m, h, -1);
        while (gid >= 0 && strcmp(keys[gid], k) != 0) gid = next_same_hash[gid];   /* আসল collision: খুঁজতে থাকো */
        if (gid < 0) {
            gid = g++;
            strcpy(keys[gid], k);
            next_same_hash[gid] = (int)hm_get_or(m, h, -1);
            hm_put(m, h, gid);
        }
        group[i] = (int)gid;
    }
    free(keys); free(next_same_hash); hm_free(m);
    return g;
}

int main(void)
{
    char w[6][MAXW] = {"eat", "tea", "tan", "ate", "nat", "bat"};
    int g[6];
    assert(group_anagrams(w, 6, g) == 3);
    assert(g[0] == 0 && g[1] == 0 && g[3] == 0 && g[2] == 1 && g[4] == 1 && g[5] == 2);
    static char ws[1000][MAXW];
    int gr[1000];
    for (int t = 0; t < 30; t++) {
        int n = rnd(1, 1000);
        for (int i = 0; i < n; i++) { int L = rnd(0, 4); for (int j = 0; j < L; j++) ws[i][j] = (char)('a' + rnd(0, 3)); ws[i][L] = '\0'; }
        int k = group_anagrams(ws, n, gr), seen_max = -1;
        for (int i = 0; i < n; i++) {
            assert(gr[i] <= seen_max + 1);            /* group প্রথম-উপস্থিতির ক্রমে নম্বরযুক্ত */
            if (gr[i] > seen_max) seen_max = gr[i];
        }
        assert(seen_max + 1 == k);
        for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) {
            char a[MAXW], b[MAXW];
            strcpy(a, ws[i]); strcpy(b, ws[j]);
            qsort(a, strlen(a), 1, cmpc); qsort(b, strlen(b), 1, cmpc);
            assert((strcmp(a, b) == 0) == (gr[i] == gr[j]));
        }
    }
    printf("p02 OK\n");
    return 0;
}
