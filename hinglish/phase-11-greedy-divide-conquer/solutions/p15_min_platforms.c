/* Problem 15: Minimum railway PLATFORMS taaki koi train intezaar na kare. Train i station par
 *             arr[i] se dep[i] tak INCLUSIVE hai (10:00 par jaane wali train
 *             10:00 par aane wali ko ab bhi rokti hai). Times HHMM hain.
 * Arrivals aur departures alag-alag sort karo; time kram mein sweep karo; barabar time par
 * ARRIVAL pehle process karo (kyunki interval inclusive hai).
 * Iske khilaaf jaancha: kisi bhi minute par maujood trains ki maximum sankhya.
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "rnd.h"

static int cmp(const void *a, const void *b) { return *(const int *)a - *(const int *)b; }

int platforms(int *arr, int *dep, int n)
{
    qsort(arr, n, sizeof(int), cmp);
    qsort(dep, n, sizeof(int), cmp);
    int i = 0, j = 0, cur = 0, best = 0;
    while (i < n) {
        if (arr[i] <= dep[j]) { cur++; i++; if (cur > best) best = cur; }   /* <= : barabari par arrival pehle */
        else { cur--; j++; }
    }
    return best;
}

static int to_min(int hhmm) { return hhmm / 100 * 60 + hhmm % 100; }

int main(void)
{
    int a[] = {900, 940, 950, 1100, 1500, 1800}, d[] = {910, 1200, 1120, 1130, 1900, 2000};
    assert(platforms(a, d, 6) == 3);
    int x[100], y[100], ox[100], oy[100];
    for (int it = 0; it < 2000; it++) {
        int n = rnd(1, 100);
        for (int i = 0; i < n; i++) {
            int s = rnd(0, 1300), len = rnd(0, 120), e = s + len;
            x[i] = ox[i] = s / 60 * 100 + s % 60;
            y[i] = oy[i] = e / 60 * 100 + e % 60;
        }
        int most = 0;
        for (int t = 0; t < 1440; t++) { int c = 0; for (int i = 0; i < n; i++) c += to_min(ox[i]) <= t && t <= to_min(oy[i]); if (c > most) most = c; }
        assert(platforms(x, y, n) == most);
    }
    printf("p15 OK\n");
    return 0;
}
