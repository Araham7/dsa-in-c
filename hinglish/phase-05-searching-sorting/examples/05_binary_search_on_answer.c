/*
 * 05_binary_search_on_answer.c
 * ----------------------------
 * Topic : "ANSWER par binary search". Hum array mein search nahi karte; hum
 *         sambhav jawabon ki range mein search karte hain, ek MONOTONE haan/nahi test se.
 *
 * Problem: weights w[i] wale n packages ko D din mein KRAM SE ship karna hai.
 * Har din ship total <= capacity wala ek lagaatar group le jaata hai.
 * Minimum capacity dhoondho.
 *
 *   can_ship(cap) : har din greedily bharo; zaroori din gino; days <= D ?
 *   Monotone: agar capacity c chalti hai, to har capacity > c bhi chalti hai.
 *
 *   capacity:  ... 13 14 [15] 16 17 ...
 *   can_ship:  ... no no  YES YES YES ...   <- pehla YES dhoondho
 *
 *   search range: lo = max(w) (sabse bhaari fit hona chahiye), hi = sum(w) (1 din)
 * Keemat: O(n log(sum)).
 */

#include <stdio.h>
#include <assert.h>

int can_ship(const int *w, int n, int days, long long cap)
{
    int used = 1;
    long long load = 0;
    for (int i = 0; i < n; i++) {
        if (load + w[i] > cap) { used++; load = 0; }   /* naya din shuru karo */
        load += w[i];
    }
    return used <= days;
}

long long min_capacity(const int *w, int n, int days)
{
    long long lo = 0, hi = 0;
    for (int i = 0; i < n; i++) { if (w[i] > lo) lo = w[i]; hi += w[i]; }
    while (lo < hi) {                                  /* can_ship = yes wala pehla cap dhoondho */
        long long mid = lo + (hi - lo) / 2;
        if (can_ship(w, n, days, mid)) hi = mid;       /* chalta hai: shayad kuch chhota bhi chale */
        else lo = mid + 1;                             /* fail: zyada chahiye */
    }
    return lo;
}

int main(void)
{
    int w[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    long long c = min_capacity(w, 10, 5);
    printf("minimum capacity for 5 days = %lld\n", c);
    assert(c == 15);
    /* brute check: har capacity try karo */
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
