/*
 * 07_sliding_window_variable.c
 * ----------------------------
 * বিষয় : পরিবর্তনশীল-আকার sliding window। Window [l, r] r সরালে বাড়ে আর
 *         l সরালে কমে, কোনো শর্ত সত্য রেখে।
 *
 * Template ("দীর্ঘতম window যা বৈধ থাকে"):
 *   l = 0
 *   for r in 0..n-1:
 *       a[r] window-এ যোগ করো
 *       যতক্ষণ window অবৈধ: a[l] সরাও, l++
 *       answer = max(answer, r - l + 1)
 *
 * প্রতিটি index একবার ঢোকে (r) আর একবার বেরোয় (l) -> মোট O(n), ভেতরের
 * while লুপ থাকলেও।
 *
 * কাজ করে যখন "বৈধ" MONOTONE: কোনো window বৈধ হলে তার ভেতরের প্রতিটি
 * ছোট window-ও বৈধ (যেমন অঋণাত্মক সংখ্যার যোগফল, ভিন্ন অক্ষর)।
 */

#include <stdio.h>
#include <string.h>
#include <assert.h>

/* যোগফল >= target subarray-এর ক্ষুদ্রতম দৈর্ঘ্য (সব a[i] > 0), না থাকলে 0 */
int min_len_sum_at_least(const int *a, int n, int target)
{
    int l = 0, best = n + 1;
    long long s = 0;
    for (int r = 0; r < n; r++) {
        s += a[r];
        while (s >= target) {                 /* বৈধ: ছোট করার চেষ্টা করো */
            if (r - l + 1 < best) best = r - l + 1;
            s -= a[l++];
        }
    }
    return best == n + 1 ? 0 : best;
}

/* পুনরাবৃত্ত অক্ষরহীন দীর্ঘতম substring */
int longest_unique(const char *s)
{
    int count[256] = {0};
    int l = 0, best = 0;
    for (int r = 0; s[r]; r++) {
        unsigned char c = (unsigned char)s[r];
        count[c]++;
        while (count[c] > 1)                  /* অবৈধ: window-এর ভেতরে ডুপ্লিকেট c */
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
