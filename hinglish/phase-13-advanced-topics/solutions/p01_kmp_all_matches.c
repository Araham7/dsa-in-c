/* Problem 01: KMP se text mein pattern ki saari occurrences dhoondho, aur yeh bhi gino
 *             ki pattern ka HAR PREFIX text mein kitni baar aata hai.
 * Part 2 trick: text par KMP automaton chalao; har text position par
 * matched lambai j ka matlab prefix j yahan khatam hota hai - aur uske saare BORDERS bhi
 * (pi[j-1], pi[pi[j-1]-1], ...). j ko seedhe gino, phir aakhir mein ek baar counts ko
 * border chain mein neeche bhejo (lambe prefixes pehle).  O(n + m).
 * Brute force se check kiya.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "rnd.h"

static void prefix_function(const char *p, int m, int *pi)
{
    pi[0] = 0;
    for (int i = 1, k = 0; i < m; i++) { while (k && p[i] != p[k]) k = pi[k - 1]; if (p[i] == p[k]) k++; pi[i] = k; }
}

/* matches[] = start positions; cnt[len] = lambai len (1..m) ke prefix ki occurrences */
int kmp(const char *t, const char *p, int *matches, long long *cnt)
{
    int n = (int)strlen(t), m = (int)strlen(p), k = 0;
    int *pi = malloc(m * sizeof(int));
    prefix_function(p, m, pi);
    for (int len = 0; len <= m; len++) cnt[len] = 0;
    for (int i = 0, j = 0; i < n; i++) {
        while (j && t[i] != p[j]) j = pi[j - 1];
        if (t[i] == p[j]) j++;
        cnt[j]++;                                      /* prefix j i par khatam hota hai */
        if (j == m) { matches[k++] = i - m + 1; j = pi[j - 1]; }
    }
    for (int len = m; len >= 1; len--) if (pi[len - 1]) cnt[pi[len - 1]] += cnt[len];   /* borders bhi wahan khatam hote hain */
    free(pi);
    return k;
}

int main(void)
{
    char t[400], p[10];
    int mt[400];
    long long cnt[11];
    for (int it = 0; it < 5000; it++) {
        int n = rnd(0, 300), m = rnd(1, 8);
        for (int i = 0; i < n; i++) t[i] = (char)('a' + rnd(0, 1));
        for (int i = 0; i < m; i++) p[i] = (char)('a' + rnd(0, 1));
        t[n] = p[m] = '\0';
        int k = kmp(t, p, mt, cnt), j = 0;
        for (int i = 0; i + m <= n; i++) if (!strncmp(t + i, p, m)) { assert(j < k && mt[j] == i); j++; }
        assert(j == k);
        for (int len = 1; len <= m; len++) {
            long long want = 0;
            for (int i = 0; i + len <= n; i++) want += !strncmp(t + i, p, len);
            assert(cnt[len] == want);
        }
    }
    printf("p01 OK\n");
    return 0;
}
