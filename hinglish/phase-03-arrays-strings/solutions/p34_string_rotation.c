/* Problem 34: Kya b, a ka rotation hai?   "waterbottle" / "erbottlewat" -> haan
 * Mukhya baat: a ka har rotation a + a ke andar aata hai.
 *   "waterbottlewaterbottle" mein "erbottlewat" hai.
 * Barabar lengths check karo, phir KMP se a+a mein b dhoondho -> O(n).
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

int kmp_contains(const char *t, int n, const char *p, int m)
{
    if (m == 0) return 1;
    int *pi = malloc(m * sizeof *pi);
    if (!pi) return -1;
    pi[0] = 0;
    for (int i = 1, k = 0; i < m; i++) {
        while (k > 0 && p[i] != p[k]) k = pi[k - 1];
        if (p[i] == p[k]) k++;
        pi[i] = k;
    }
    int found = 0;
    for (int i = 0, j = 0; i < n && !found; i++) {
        while (j > 0 && t[i] != p[j]) j = pi[j - 1];
        if (t[i] == p[j]) j++;
        if (j == m) found = 1;
    }
    free(pi);
    return found;
}

int is_rotation(const char *a, const char *b)
{
    int n = (int)strlen(a);
    if ((int)strlen(b) != n) return 0;
    char *aa = malloc(2 * n + 1);
    if (!aa) return -1;
    memcpy(aa, a, n);
    memcpy(aa + n, a, n);
    aa[2 * n] = '\0';
    int r = kmp_contains(aa, 2 * n, b, n);
    free(aa);
    return r;
}

int main(void)
{
    assert(is_rotation("waterbottle", "erbottlewat"));
    assert(!is_rotation("waterbottle", "erbottlewta"));
    assert(is_rotation("aa", "aa") && is_rotation("", ""));
    assert(!is_rotation("abc", "abcd"));
    printf("p34 OK\n");
    return 0;
}
