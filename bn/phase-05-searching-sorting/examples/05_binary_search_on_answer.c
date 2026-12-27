/*
 * 05_binary_search_on_answer.c
 * ----------------------------
 * বিষয় : "উত্তরের ওপর binary search"। আমরা অ্যারেতে খুঁজি না; আমরা
 *         সম্ভাব্য উত্তরের পরিসরে খুঁজি, একটি MONOTONE হ্যাঁ/না পরীক্ষা দিয়ে।
 *
 * সমস্যা: ওজন w[i]-এর n-টি package D দিনে ক্রমে ship করতে হবে।
 * প্রতিদিন জাহাজ মোট <= ক্ষমতার একটি পরপর দল নেয়।
 * ন্যূনতম ক্ষমতা খোঁজো।
 *
 *   can_ship(cap) : প্রতিদিন greedily ভরো; দরকারি দিন গোনো; days <= D ?
 *   Monotone: ক্ষমতা c চললে প্রতিটি ক্ষমতা > c-ও চলে।
 *
 *   capacity:  ... 13 14 [15] 16 17 ...
 *   can_ship:  ... no no  YES YES YES ...   <- প্রথম YES খোঁজো
 *
 *   search পরিসর: lo = max(w) (সবচেয়ে ভারীটা ধরতে হবে), hi = sum(w) (1 দিন)
 * খরচ: O(n log(sum))।
 */

#include <stdio.h>
#include <assert.h>

int can_ship(const int *w, int n, int days, long long cap)
{
    int used = 1;
    long long load = 0;
    for (int i = 0; i < n; i++) {
        if (load + w[i] > cap) { used++; load = 0; }   /* নতুন দিন শুরু করো */
        load += w[i];
    }
    return used <= days;
}

long long min_capacity(const int *w, int n, int days)
{
    long long lo = 0, hi = 0;
    for (int i = 0; i < n; i++) { if (w[i] > lo) lo = w[i]; hi += w[i]; }
    while (lo < hi) {                                  /* can_ship = yes এমন প্রথম cap খোঁজো */
        long long mid = lo + (hi - lo) / 2;
        if (can_ship(w, n, days, mid)) hi = mid;       /* চলে: হয়তো ছোটটাও চলে */
        else lo = mid + 1;                             /* ব্যর্থ: আরও লাগবে */
    }
    return lo;
}

int main(void)
{
    int w[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    long long c = min_capacity(w, 10, 5);
    printf("minimum capacity for 5 days = %lld\n", c);
    assert(c == 15);
    /* brute যাচাই: প্রতিটি ক্ষমতা চেষ্টা করো */
    for (int d = 1; d <= 10; d++) {
        long long best = -1;
        for (long long cap = 1; cap <= 55 && best < 0; cap++) {
            int ok = 1;
            for (int i = 0; i < 10; i++) if (w[i] > cap) ok = 0;
            if (ok && can_ship(w, 10, d, cap)) best = cap;
        }
        assert(min_capacity(w, 10, d) == best);
    }
    return 0;
}
