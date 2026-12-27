/*
 * 05_binary_search_on_answer.c
 * ----------------------------
 * विषय : "उत्तर पर binary search"। हम ऐरे में नहीं खोजते; हम
 *         संभव उत्तरों की रेंज में खोजते हैं, एक MONOTONE हाँ/नहीं जाँच से।
 *
 * समस्या: वज़न w[i] वाले n packages को D दिन में क्रम से ship करना है।
 * हर दिन जहाज़ कुल <= क्षमता वाला एक लगातार समूह ले जाता है।
 * न्यूनतम क्षमता खोजें।
 *
 *   can_ship(cap) : हर दिन greedily भरें; ज़रूरी दिन गिनें; days <= D ?
 *   Monotone: अगर क्षमता c चलती है, तो हर क्षमता > c भी चलती है।
 *
 *   capacity:  ... 13 14 [15] 16 17 ...
 *   can_ship:  ... no no  YES YES YES ...   <- पहला YES खोजें
 *
 *   search रेंज: lo = max(w) (सबसे भारी समाना चाहिए), hi = sum(w) (1 दिन)
 * लागत: O(n log(sum))।
 */

#include <stdio.h>
#include <assert.h>

int can_ship(const int *w, int n, int days, long long cap)
{
    int used = 1;
    long long load = 0;
    for (int i = 0; i < n; i++) {
        if (load + w[i] > cap) { used++; load = 0; }   /* नया दिन शुरू करें */
        load += w[i];
    }
    return used <= days;
}

long long min_capacity(const int *w, int n, int days)
{
    long long lo = 0, hi = 0;
    for (int i = 0; i < n; i++) { if (w[i] > lo) lo = w[i]; hi += w[i]; }
    while (lo < hi) {                                  /* can_ship = yes वाला पहला cap खोजें */
        long long mid = lo + (hi - lo) / 2;
        if (can_ship(w, n, days, mid)) hi = mid;       /* चलता है: शायद कुछ छोटा भी चले */
        else lo = mid + 1;                             /* विफल: ज़्यादा चाहिए */
    }
    return lo;
}

int main(void)
{
    int w[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    long long c = min_capacity(w, 10, 5);
    printf("minimum capacity for 5 days = %lld\n", c);
    assert(c == 15);
    /* brute जाँच: हर क्षमता आज़माएँ */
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
