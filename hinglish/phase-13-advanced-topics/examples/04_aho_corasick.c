/* Example 04: AHO-CORASICK - O(text + kul
 *             pattern lambai + matches) mein ek saath KAI patterns search karo.
 *
 * 1. Saare patterns ka TRIE banao (Phase 9).
 * 2. FAILURE LINKS jodne ke liye BFS: fail[v] = v ki string ke sabse lambe proper suffix ka node
 *    jo trie mein bhi ho (KMP ka prefix function, trie tak saamaanya kiya).
 *    Saath hi ek OUTPUT link chain taaki suffix par khatam har pattern report ho.
 * 3. Automaton se text par ek baar chalo ("goto" transitions har node aur letter
 *    ke liye pehle se nikaale gaye hain, isliye har text character O(1) hai).
 * Asli zindagi: antivirus signature scanning, network intrusion detection (Snort),
 * bad words filter karna, DNA mein kai gene motifs dhoondhna.
 * Jaancha: har pattern ki occurrences ki ginti vs strstr-style brute force.
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "../solutions/rnd.h"

#define MAXNODES 2000
static int go_[MAXNODES][26], fail_[MAXNODES], word_end[MAXNODES][8], nend[MAXNODES], nodes;

void ac_init(void) { nodes = 1; memset(go_[0], -1, sizeof go_[0]); nend[0] = 0; }

void ac_add(const char *p, int id)
{
    int v = 0;
    for (; *p; p++) {
        int c = *p - 'a';
        if (go_[v][c] < 0) { go_[v][c] = nodes; memset(go_[nodes], -1, sizeof go_[nodes]); nend[nodes] = 0; nodes++; }
        v = go_[v][c];
    }
    word_end[v][nend[v]++] = id;
}

static int out_link[MAXNODES];                         /* (fail links se) sabse paas ka node jo kisi word ko khatam karta hai */
void ac_build(void)
{
    int q[MAXNODES], h = 0, t = 0;
    fail_[0] = 0; out_link[0] = -1;
    for (int c = 0; c < 26; c++) {
        if (go_[0][c] < 0) go_[0][c] = 0;              /* root par missing edge root par loop karta hai */
        else { fail_[go_[0][c]] = 0; out_link[go_[0][c]] = -1; q[t++] = go_[0][c]; }
    }
    while (h < t) {
        int v = q[h++];
        for (int c = 0; c < 26; c++) {
            int u = go_[v][c];
            if (u < 0) { go_[v][c] = go_[fail_[v]][c]; continue; }   /* pehle se nikaala transition */
            fail_[u] = go_[fail_[v]][c];
            out_link[u] = nend[fail_[u]] ? fail_[u] : out_link[fail_[u]];
            q[t++] = u;
        }
    }
}

void ac_count(const char *text, long long *cnt)
{
    int v = 0;
    for (; *text; text++) {
        v = go_[v][*text - 'a'];
        for (int u = v; u > 0; u = out_link[u]) {      /* yeh node aur saare suffix nodes jo words khatam karte hain */
            for (int k = 0; k < nend[u]; k++) cnt[word_end[u][k]]++;
            if (out_link[u] < 0) break;
        }
    }
}

int main(void)
{
    char pats[][8] = {"he", "she", "his", "hers"};
    long long cnt[8] = {0};
    ac_init();
    for (int i = 0; i < 4; i++) ac_add(pats[i], i);
    ac_build();
    ac_count("ushers", cnt);
    assert(cnt[0] == 1 && cnt[1] == 1 && cnt[2] == 0 && cnt[3] == 1);
    char p[8][6], t[500];
    for (int it = 0; it < 2000; it++) {
        int k = rnd(1, 8), n = rnd(0, 400);
        ac_init();
        for (int i = 0; i < k; i++) { int L = rnd(1, 4); for (int j = 0; j < L; j++) p[i][j] = (char)('a' + rnd(0, 2)); p[i][L] = '\0'; ac_add(p[i], i); }
        ac_build();
        for (int i = 0; i < n; i++) t[i] = (char)('a' + rnd(0, 2));
        t[n] = '\0';
        long long c[8] = {0};
        ac_count(t, c);
        for (int i = 0; i < k; i++) {
            long long want = 0;
            int L = (int)strlen(p[i]);
            for (int s = 0; s + L <= n; s++) want += !strncmp(t + s, p[i], L);
            assert(c[i] == want);
        }
    }
    printf("Aho-Corasick OK\n");
    return 0;
}
