/*
 * 09_largest_rectangle.c
 * ----------------------
 * বিষয় : Histogram-এ বৃহত্তম আয়তক্ষেত্র - monotonic stack-এর প্রদর্শনী।
 *
 *   heights [2 1 5 6 2 3] -> 10 (বার 5 আর 6, প্রস্থ 2)
 *
 * প্রতিটি বারে তার পূর্ণ উচ্চতা ব্যবহারকারী বৃহত্তম আয়তক্ষেত্র বাঁ আর
 * ডানে ছোট বার পর্যন্ত ছড়ায়। ঊর্ধ্বমুখী উচ্চতার index-এর stack রাখো।
 * i-তে ছোট বার এলে বার j pop করো: তার ডান সীমা i, বাম
 * সীমা stack-এর নতুন top -> প্রস্থ = i - top - 1।
 * Stack খালি করতে শেষে উচ্চতা-0-এর বার যোগ করো। O(n)।
 */

#include <stdio.h>
#include <assert.h>

long long largest_rectangle(const int *h, int n)
{
    int st[2000], top = 0;
    long long best = 0;
    for (int i = 0; i <= n; i++) {
        int cur = (i == n) ? 0 : h[i];                    /* sentinel বার */
        while (top && h[st[top - 1]] >= cur) {
            int j = st[--top];
            int left = top ? st[top - 1] : -1;           /* আগের ছোট বার */
            long long area = (long long)h[j] * (i - left - 1);
            if (area > best) best = area;
        }
        st[top++] = i;
    }
    return best;
}

int main(void)
{
    int h[] = {2, 1, 5, 6, 2, 3};
    printf("largest rectangle = %lld\n", largest_rectangle(h, 6));
    assert(largest_rectangle(h, 6) == 10);

    int r[300];
    unsigned s = 7;
    for (int t = 0; t < 200; t++) {
        int n = t % 300;
        for (int i = 0; i < n; i++) { s = s * 1103515245u + 12345u; r[i] = (int)(s >> 16) % 20; }
        long long best = 0;
        for (int i = 0; i < n; i++) {                     /* brute force: প্রতিটি (i, j) পরিসর */
            int mn = r[i];
            for (int j = i; j < n; j++) { if (r[j] < mn) mn = r[j]; if ((long long)mn * (j - i + 1) > best) best = (long long)mn * (j - i + 1); }
        }
        assert(largest_rectangle(r, n) == best);
    }
    return 0;
}
