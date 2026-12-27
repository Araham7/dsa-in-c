/* Problem 02: Aise words group karo jo ek doosre ke anagrams hain.
 *   ["eat","tea","tan","ate","nat","bat"] -> [eat tea ate] [tan nat] [bat]
 * Group ki key = word ke letters SORTED ("aet").  Map: key string -> group id.
 * Yahan map key sorted string ka 64-bit hash hai; kyunki do alag
 * sorted strings TAKRA SAKTI hain, group apni sorted key bhi rakhta hai aur hum use compare karte hain.
 * Groups pehli baar aane ke kram mein dikhte hain; words apna input kram rakhte hain.
 * O(n^2) "har jodi ko sorted roop se compare karo" se jaancha gaya.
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

/* group[i] = word i ka group number (0, 1, 2 ... pehli baar aane ke kram mein); #groups return karta hai */
int group_anagrams(char words[][MAXW], int n, int *group)
{
    char (*keys)[MAXW] = malloc((n + 1) * sizeof *keys);   /* har group ki sorted key */
    HMap *m = hm_new(n);                                   /* hash -> us hash wala pehla group */
    int *next_same_hash = malloc((n + 1) * sizeof(int));   /* hash share karne wale groups ki chain */
    int g = 0;
    for (int i = 0; i < n; i++) {
        char k[MAXW];
        strcpy(k, words[i]);
        qsort(k, strlen(k), 1, cmpc);
        long long h = (long long)fnv64(k), gid = hm_get_or(m, h, -1);
        while (gid >= 0 && strcmp(keys[gid], k) != 0) gid = next_same_hash[gid];   /* asli collision: dhoondhte raho */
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
            assert(gr[i] <= seen_max + 1);            /* groups pehli-baar-aane ke kram mein numbered */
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
