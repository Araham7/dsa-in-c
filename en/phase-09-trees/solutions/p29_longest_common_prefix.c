/* Problem 29: Longest common prefix of n strings.
 *   (a) vertical scan: compare column by column           O(total length)
 *   (b) trie: insert all words; walk down from the root while the node has
 *       exactly ONE child and is not the end of a word.
 *   (c) sort the strings: the LCP of all = LCP of the FIRST and LAST in sorted order.
 * All three must agree.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "rnd.h"

int lcp_vertical(char (*w)[16], int n)
{
    if (n == 0) return 0;
    for (int i = 0; ; i++)
        for (int k = 0; k < n; k++) if (w[k][i] == '\0' || w[k][i] != w[0][i]) return i;
}

typedef struct T { struct T *ch[26]; int end, kids; } T;
int lcp_trie(char (*w)[16], int n)
{
    if (n == 0) return 0;
    T *root = calloc(1, sizeof(T));
    for (int k = 0; k < n; k++) {
        T *t = root;
        for (const char *p = w[k]; *p; p++) {
            int c = *p - 'a';
            if (!t->ch[c]) { t->ch[c] = calloc(1, sizeof(T)); t->kids++; }
            t = t->ch[c];
        }
        t->end = 1;
    }
    int len = 0;
    T *t = root;
    while (t->kids == 1 && !t->end) {
        int c = 0;
        while (!t->ch[c]) c++;
        t = t->ch[c];
        len++;
    }
    /* free the trie (iteratively with an explicit stack of nodes) */
    T *st[4096]; int top = 0;
    st[top++] = root;
    while (top) { T *x = st[--top]; for (int c = 0; c < 26; c++) if (x->ch[c]) st[top++] = x->ch[c]; free(x); }
    return len;
}

static int cmps(const void *a, const void *b) { return strcmp((const char *)a, (const char *)b); }
int lcp_sorted(char (*w)[16], int n)
{
    if (n == 0) return 0;
    qsort(w, n, sizeof w[0], cmps);
    int i = 0;
    while (w[0][i] && w[0][i] == w[n - 1][i]) i++;
    return i;
}

int main(void)
{
    char a[3][16] = {"flower", "flow", "flight"}, b[3][16] = {"dog", "racecar", "car"};
    assert(lcp_vertical(a, 3) == 2 && lcp_trie(a, 3) == 2 && lcp_sorted(a, 3) == 2);
    assert(lcp_vertical(b, 3) == 0 && lcp_trie(b, 3) == 0);
    char w[100][16];
    for (int it = 0; it < 2000; it++) {
        int n = rnd(1, 100), base = rnd(0, 6);
        char pre[8];
        for (int i = 0; i < base; i++) pre[i] = (char)('a' + rnd(0, 1));
        for (int k = 0; k < n; k++) {
            memcpy(w[k], pre, base);
            int extra = rnd(0, 4);
            for (int i = 0; i < extra; i++) w[k][base + i] = (char)('a' + rnd(0, 1));
            w[k][base + extra] = '\0';
        }
        int x = lcp_vertical(w, n), y = lcp_trie(w, n), z = lcp_sorted(w, n);
        assert(x == y && y == z && x >= base);
    }
    printf("p29 OK\n");
    return 0;
}
