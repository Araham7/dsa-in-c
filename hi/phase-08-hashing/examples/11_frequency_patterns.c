/* उदाहरण 11: Frequency counting - सबसे आम hashing pattern।
 *
 *  (a) anagram जाँच: समान अक्षर गिनतियाँ           count[26], O(n)
 *  (b) पहला न दोहराया अक्षर                count[] पर दो passes
 *  (c) int ऐरे का सबसे ज़्यादा आने वाला तत्व         hash map value -> count
 *  (d) "क्या हर गिनती unique है?"                      गिनतियों को गिनें (map का map)
 * छोटे alphabets के लिए, सादा ऐरे ही hash table है (direct addressing)।
 */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <assert.h>

int is_anagram(const char *a, const char *b)
{
    int c[26] = {0};
    if (strlen(a) != strlen(b)) return 0;
    for (; *a; a++, b++) { c[*a - 'a']++; c[*b - 'a']--; }   /* a के लिए +1, b के लिए -1 */
    for (int i = 0; i < 26; i++) if (c[i]) return 0;
    return 1;
}

int first_unique(const char *s)
{
    int c[26] = {0};
    for (const char *p = s; *p; p++) c[*p - 'a']++;
    for (int i = 0; s[i]; i++) if (c[s[i] - 'a'] == 1) return i;
    return -1;
}

/* int ऐरे में सबसे ज़्यादा आने वाला मान (मान कुछ भी हो सकते हैं) - छोटा chaining map */
typedef struct N { int key, cnt; struct N *next; } N;
int most_frequent(const int *a, int n, int *times)
{
    int m = 2 * n + 1, best = a[0], bc = 0;
    N **b = calloc(m, sizeof(N *));
    for (int i = 0; i < n; i++) {
        unsigned h = ((unsigned)a[i] * 2654435761u) % (unsigned)m;
        N *p = b[h];
        while (p && p->key != a[i]) p = p->next;
        if (!p) { p = malloc(sizeof *p); p->key = a[i]; p->cnt = 0; p->next = b[h]; b[h] = p; }
        if (++p->cnt > bc) { bc = p->cnt; best = a[i]; }
    }
    for (int i = 0; i < m; i++) for (N *p = b[i], *nx; p; p = nx) { nx = p->next; free(p); }
    free(b);
    *times = bc;
    return best;
}

int counts_unique(const int *a, int n)              /* मान 0..999 में */
{
    int c[1000] = {0}, seen[1001] = {0};
    for (int i = 0; i < n; i++) c[a[i]]++;
    for (int v = 0; v < 1000; v++) if (c[v]) { if (seen[c[v]]) return 0; seen[c[v]] = 1; }
    return 1;
}

int main(void)
{
    assert(is_anagram("listen", "silent") && !is_anagram("rat", "car"));
    assert(first_unique("leetcode") == 0 && first_unique("loveleetcode") == 2 && first_unique("aabb") == -1);
    int a[] = {4, -1, 7, 4, 7, 4, 100000}, t;
    assert(most_frequent(a, 7, &t) == 4 && t == 3);
    int u[] = {1, 2, 2, 1, 1, 3}, v[] = {1, 2};
    assert(counts_unique(u, 6) && !counts_unique(v, 2));
    printf("frequency patterns OK\n");
    return 0;
}
