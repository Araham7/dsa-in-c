/* উদাহরণ 04: AHO-CORASICK - O(text + মোট
 *             pattern দৈর্ঘ্য + match)-এ একসাথে অনেক pattern খোঁজো।
 *
 * 1. সব pattern-এর TRIE বানাও (Phase 9)।
 * 2. FAILURE LINK যোগ করতে BFS: fail[v] = v-এর স্ট্রিংয়ের দীর্ঘতম proper suffix-এর node
 *    যা trie-তেও আছে (KMP-র prefix function, trie-তে সাধারণীকৃত)।
 *    সাথে একটি OUTPUT link chain যাতে suffix-এ শেষ প্রতিটি pattern জানানো হয়।
 * 3. Automaton দিয়ে text-এ একবার চলো ("goto" transition প্রতিটি node আর অক্ষরের
 *    জন্য আগেই বের করা, তাই প্রতিটি text অক্ষর O(1))।
 * বাস্তব জীবন: antivirus signature scanning, network intrusion detection (Snort),
 * খারাপ শব্দ filter করা, DNA-তে অনেক gene motif খোঁজা।
 * যাচাই: প্রতিটি pattern-এর occurrence গণনা বনাম strstr-style brute force।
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

static int out_link[MAXNODES];                         /* (fail link দিয়ে) নিকটতম node যা কোনো word শেষ করে */
void ac_build(void)
{
    int q[MAXNODES], h = 0, t = 0;
    fail_[0] = 0; out_link[0] = -1;
    for (int c = 0; c < 26; c++) {
        if (go_[0][c] < 0) go_[0][c] = 0;              /* root-এ অনুপস্থিত edge root-এ loop করে */
        else { fail_[go_[0][c]] = 0; out_link[go_[0][c]] = -1; q[t++] = go_[0][c]; }
    }
    while (h < t) {
        int v = q[h++];
        for (int c = 0; c < 26; c++) {
            int u = go_[v][c];
            if (u < 0) { go_[v][c] = go_[fail_[v]][c]; continue; }   /* আগেই বের করা transition */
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
        for (int u = v; u > 0; u = out_link[u]) {      /* এই node আর সব suffix node যা word শেষ করে */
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
