/* Problem 31: Aisi stream se k items UNIFORMLY random chuno jiski lambai tumhe
 *             pehle se nahi pata (log lines, sensor readings), memory mein sirf k rakhte hue.
 * Reservoir sampling (Algorithm R): pehle k rakho; i-th item (0-based,
 * i >= k) ke liye [0, i] mein j nikaalo; agar j < k, yeh slot j badalta hai.
 * Har item sample mein exact k / n probability se aata hai.
 * Test: kai streams chalao, gino har position kitni baar chuni gayi - har ginti
 * T * k / n ke paas honi chahiye (5 standard deviations ke andar), aur samples mein koi dohraav nahi.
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
