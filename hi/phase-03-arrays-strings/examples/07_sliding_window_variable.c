/*
 * 07_sliding_window_variable.c
 * ----------------------------
 * विषय : परिवर्तनशील-आकार sliding window। Window [l, r] r हिलाने से बढ़ती और
 *         l हिलाने से घटती है, कोई शर्त सच रखते हुए।
 *
 * Template ("सबसे लंबी window जो मान्य रहे"):
 *   l = 0
 *   for r in 0..n-1:
 *       a[r] को window में जोड़ें
 *       जब तक window अमान्य: a[l] हटाएँ, l++
 *       answer = max(answer, r - l + 1)
 *
 * हर index एक बार आता (r) और एक बार जाता (l) है -> कुल O(n), अंदर के
 * while लूप के साथ भी।
 *
 * तब काम करता है जब "मान्य" MONOTONE हो: अगर window मान्य है, तो उसके अंदर की हर
 * छोटी window भी मान्य है (जैसे अऋणात्मक संख्याओं के योग, अलग अक्षर)।
 */

#include <stdio.h>
#include <string.h>
#include <assert.h>

/* योग >= target वाले subarray की सबसे छोटी लंबाई (सभी a[i] > 0), न हो तो 0 */
int min_len_sum_at_least(const int *a, int n, int target)
{
    int l = 0, best = n + 1;
    long long s = 0;
    for (int r = 0; r < n; r++) {
        s += a[r];
        while (s >= target) {                 /* मान्य: घटाने का प्रयास करें */
            if (r - l + 1 < best) best = r - l + 1;
            s -= a[l++];
        }
    }
    return best == n + 1 ? 0 : best;
}

/* बिना दोहराए अक्षरों वाली सबसे लंबी substring */
int longest_unique(const char *s)
{
    int count[256] = {0};
    int l = 0, best = 0;
    for (int r = 0; s[r]; r++) {
        unsigned char c = (unsigned char)s[r];
        count[c]++;
        while (count[c] > 1)                  /* अमान्य: window के अंदर डुप्लिकेट c */
            count[(unsigned char)s[l++]]--;
        if (r - l + 1 > best) best = r - l + 1;
    }
    return best;
}

int main(void)
{
    int a[] = {2, 3, 1, 2, 4, 3};
    printf("min length with sum >= 7: %d\n", min_len_sum_at_least(a, 6, 7));   /* [4,3] */
    assert(min_len_sum_at_least(a, 6, 7) == 2);
    assert(min_len_sum_at_least(a, 6, 100) == 0);

    const char *tests[] = {"abcabcbb", "bbbbb", "pwwkew", "", "dvdf"};
    int expect[] = {3, 1, 3, 0, 3};
    for (int i = 0; i < 5; i++) {
        printf("longest unique in \"%s\" = %d\n", tests[i], longest_unique(tests[i]));
        assert(longest_unique(tests[i]) == expect[i]);
    }
    return 0;
}
