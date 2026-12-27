/* Problem 04: Word ladder: fewest words in a chain from 'begin' to 'end', changing
 *             ONE letter at a time, every word after 'begin' in the dictionary.
 *   hit -> hot -> dot -> dog -> cog   = 5 words      (0 if impossible)
 * Graph: words are vertices, an edge joins words that differ in one letter.
 * BFS from begin. To find neighbours, try all 25 other letters at each position
 * and look the new word up (sorted dictionary + binary search, O(L * 25 * log n)),
 * instead of comparing against all n words.
 * Checked against a BFS that tests every pair of words directly.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "rnd.h"

#define L 3                                            /* all words have length L */
typedef char Word[L + 1];
static int cmpw(const void *a, const void *b) { return strcmp((const char *)a, (const char *)b); }

int ladder(const char *begin, const char *end, Word *dict, int n)
{
    if (!strcmp(begin, end)) return 1;
    qsort(dict, n, sizeof(Word), cmpw);
    int *dist = calloc(n, sizeof(int)), *q = malloc(n * sizeof(int)), h = 0, t = 0, answer = 0;
    Word cur;
    strcpy(cur, begin);
    int dcur = 1;                                      /* distance of the word in 'cur' */
    for (;;) {
        for (int i = 0; i < L && !answer; i++) {       /* expand 'cur' */
            char keep = cur[i];
            for (char ch = 'a'; ch <= 'z'; ch++) {
                if (ch == keep) continue;
                cur[i] = ch;
                Word *f = bsearch(cur, dict, n, sizeof(Word), cmpw);
                if (f && !dist[f - dict]) {
                    dist[f - dict] = dcur + 1;
                    if (!strcmp(*f, end)) { answer = dcur + 1; break; }
                    q[t++] = (int)(f - dict);
                }
            }
            cur[i] = keep;
        }
        if (answer || h == t) break;
        int u = q[h++];
        strcpy(cur, dict[u]);
        dcur = dist[u];
    }
    free(dist); free(q);
    return answer;
}

static int diff1(const char *a, const char *b) { int d = 0; for (int i = 0; i < L; i++) d += a[i] != b[i]; return d == 1; }

int main(void)
{
    Word d[] = {"hot", "dot", "dog", "lot", "log", "cog"};
    assert(ladder("hit", "cog", d, 6) == 5);
    Word d2[] = {"hot", "dot", "dog", "lot", "log"};
    assert(ladder("hit", "cog", d2, 5) == 0);          /* "cog" not in the dictionary */

    Word words[401], copy[400], b, e;
    for (int it = 0; it < 200; it++) {
        int n = rnd(1, 400), m = 0;
        for (int i = 0; i < n; i++) { for (int j = 0; j < L; j++) words[i][j] = (char)('a' + rnd(0, 3)); words[i][L] = '\0'; }
        qsort(words, n, sizeof(Word), cmpw);
        for (int i = 0; i < n; i++) if (!m || strcmp(words[i], words[m - 1])) { if (m != i) strcpy(words[m], words[i]); m++; }   /* dedupe */
        for (int j = 0; j < L; j++) b[j] = (char)('a' + rnd(0, 3));
        b[L] = '\0';
        strcpy(e, words[rnd(0, m - 1)]);
        int dist[401] = {0}, q[401], h = 0, t = 0, want = 0;   /* reference: begin is extra vertex m */
        strcpy(words[m], b);
        dist[m] = 1; q[t++] = m;
        while (h < t) {
            int u = q[h++];
            if (!strcmp(words[u], e)) { want = dist[u]; break; }
            for (int v = 0; v < m; v++) if (!dist[v] && diff1(words[u], words[v])) { dist[v] = dist[u] + 1; q[t++] = v; }
        }
        for (int i = 0; i < m; i++) strcpy(copy[i], words[i]);
        assert(ladder(b, e, copy, m) == want);
    }
    printf("p04 OK\n");
    return 0;
}
