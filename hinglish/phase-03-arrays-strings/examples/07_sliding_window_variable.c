/*
 * 07_sliding_window_variable.c
 * ----------------------------
 * Topic : Variable-size sliding window. Window [l, r] r hilane se BADHTI aur
 *         l hilane se GHATTI hai, koi shart sach rakhte hue.
 *
 * Template ("sabse lambi window jo valid rahe"):
 *   l = 0
 *   for r in 0..n-1:
 *       a[r] ko window mein jodo
 *       jab tak window INVALID: a[l] hatao, l++
 *       answer = max(answer, r - l + 1)
 *
 * Har index ek baar aata (r) aur ek baar jaata (l) hai -> kul O(n), andar ke
 * while loop ke saath bhi.
 *
 * Tab kaam karta hai jab "valid" MONOTONE ho: agar window valid hai, to uske andar ki har
 * chhoti window bhi valid hai (jaise NON-NEGATIVE numbers ke jod, alag characters).
 */

#include <stdio.h>
#include <string.h>
#include <assert.h>

/* jod >= target wale subarray ki sabse chhoti length (saare a[i] > 0), na ho to 0 */
int min_len_sum_at_least(const int *a, int n, int target)
{
    int l = 0, best = n + 1;
    long long s = 0;
    for (int r = 0; r < n; r++) {
        s += a[r];
        while (s >= target) {                 /* valid: ghatane ki koshish karo */
            if (r - l + 1 < best) best = r - l + 1;
            s -= a[l++];
        }
    }
    return best == n + 1 ? 0 : best;
}

/* bina dohraye characters wali sabse lambi substring */
int longest_unique(const char *s)
{
    int count[256] = {0};
    int l = 0, best = 0;
    for (int r = 0; s[r]; r++) {
        unsigned char c = (unsigned char)s[r];
        count[c]++;
        while (count[c] > 1)                  /* invalid: window ke andar duplicate c */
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
