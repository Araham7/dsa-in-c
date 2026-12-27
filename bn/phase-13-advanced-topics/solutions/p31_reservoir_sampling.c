/* সমস্যা 31: এমন stream থেকে k-টি item সমভাবে random বাছো যার দৈর্ঘ্য
 *             আগে জানা নেই (log লাইন, sensor reading), মেমরিতে শুধু k রেখে।
 * Reservoir sampling (Algorithm R): প্রথম k রাখো; i-তম item (0-based,
 * i >= k)-এর জন্য [0, i]-এ j টানো; j < k হলে এটি slot j বদলায়।
 * প্রতিটি item sample-এ ঠিক k / n probability-তে আসে।
 * Test: অনেক stream চালাও, গোনো প্রতিটি অবস্থান কতবার বাছা হলো - প্রতিটি সংখ্যা
 * T * k / n-এর কাছে হতে হবে (5 standard deviation-এর মধ্যে), আর sample-এ পুনরাবৃত্তি নেই।
 */
#include <stdio.h>
#include <math.h>
#include <assert.h>
#include "rnd.h"

void reservoir(const int *stream, int n, int k, int *out)
{
    for (int i = 0; i < n; i++) {
        if (i < k) out[i] = stream[i];
        else { int j = rnd(0, i); if (j < k) out[j] = stream[i]; }
    }
}

int main(void)
{
    int stream[200], out[200], hits[200];
    for (int cfg = 0; cfg < 6; cfg++) {
        int n = rnd(5, 200), k = rnd(1, n), T = 20000;
        for (int i = 0; i < n; i++) { stream[i] = i; hits[i] = 0; }
        for (int t = 0; t < T; t++) {
            reservoir(stream, n, k, out);
            for (int a = 0; a < k; a++) { hits[out[a]]++; for (int b = 0; b < a; b++) assert(out[a] != out[b]); }
        }
        double p = (double)k / n, mean = T * p, sd = sqrt(T * p * (1 - p)) + 1e-9;
        for (int i = 0; i < n; i++) assert(fabs(hits[i] - mean) <= 5 * sd + 1e-9);
    }
    printf("p31 OK\n");
    return 0;
}
