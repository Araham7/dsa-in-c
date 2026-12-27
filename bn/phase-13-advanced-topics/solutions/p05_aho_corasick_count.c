/* সমস্যা 05: k-টি নিষিদ্ধ শব্দের dictionary আর একটি text দেওয়া, (a) মোট
 *             occurrence গোনো (overlap চলবে) আর (b) সেই প্রথম অবস্থান খোঁজো
 *             যেখানে কোনো নিষিদ্ধ শব্দ শেষ হয় (বা -1) - text-এ এক pass-এ।
 * প্রতি node-এ "কতগুলো word এখানে বা কোনো suffix node-এ শেষ হয়" counter
 * সহ Aho-Corasick (BFS চলাকালীন failure link ধরে জমা), তাই প্রতিটি text অক্ষর
 * O(1) - output chain ধরে হাঁটা নেই।
 * Brute force দিয়ে যাচাই।
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "rnd.h"

#define MAXN 4000
static int go_[MAXN][26], fail_[MAXN], cnt_here[MAXN], nodes;

static void build(char (*w)[8], int k)
{
    nodes = 1; memset(go_[0], -1, sizeof go_[0]); cnt_here[0] = 0;
    for (int i = 0; i < k; i++) {
        int v = 0;
        for (const char *p = w[i]; *p; p++) {
            int c = *p - 'a';
            if (go_[v][c] < 0) { go_[v][c] = nodes; memset(go_[nodes], -1, sizeof go_[nodes]); cnt_here[nodes] = 0; nodes++; }
            v = go_[v][c];
        }
        cnt_here[v]++;
    }
    int q[MAXN], h = 0, t = 0;
    for (int c = 0; c < 26; c++) { if (go_[0][c] < 0) go_[0][c] = 0; else { fail_[go_[0][c]] = 0; q[t++] = go_[0][c]; } }
    while (h < t) {
        int v = q[h++];
        cnt_here[v] += cnt_here[fail_[v]];             /* suffix-এ শেষ word এখানেও শেষ হয় (fail[v] BFS-এ আগেই হয়েছে) */
        for (int c = 0; c < 26; c++) {
            int u = go_[v][c];
            if (u < 0) go_[v][c] = go_[fail_[v]][c];
            else { fail_[u] = go_[fail_[v]][c]; q[t++] = u; }
        }
    }
}

long long scan(const char *text, int *first_end)
{
    long long total = 0;
    int v = 0;
    *first_end = -1;
    for (int i = 0; text[i]; i++) {
        v = go_[v][text[i] - 'a'];
        if (cnt_here[v] && *first_end < 0) *first_end = i;
        total += cnt_here[v];
    }
    return total;
}

int main(void)
{
    char w[10][8], t[600];
    char d1[][8] = {"he", "she", "his", "hers"};
    int fe;
    build(d1, 4);
    assert(scan("ushers", &fe) == 3 && fe == 3);
    for (int it = 0; it < 3000; it++) {
        int k = rnd(1, 10), n = rnd(0, 500);
        for (int i = 0; i < k; i++) { int L = rnd(1, 5); for (int j = 0; j < L; j++) w[i][j] = (char)('a' + rnd(0, 2)); w[i][L] = '\0'; }
        for (int i = 0; i < n; i++) t[i] = (char)('a' + rnd(0, 2));
        t[n] = '\0';
        build(w, k);
        long long total = scan(t, &fe), want = 0;
        int wf = -1;
        for (int e = 0; e < n; e++) for (int i = 0; i < k; i++) {
            int L = (int)strlen(w[i]);
            if (e - L + 1 >= 0 && !strncmp(t + e - L + 1, w[i], L)) { want++; if (wf < 0) wf = e; }
        }
        assert(total == want && fe == wf);
    }
    printf("p05 OK\n");
    return 0;
}
