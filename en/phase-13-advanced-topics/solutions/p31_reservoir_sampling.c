/* Problem 31: Pick k items UNIFORMLY at random from a stream whose length you don't
 *             know in advance (log lines, sensor readings), keeping only k in memory.
 * Reservoir sampling (Algorithm R): keep the first k; for the i-th item (0-based,
 * i >= k) draw j in [0, i]; if j < k, it replaces slot j.
 * Every item ends up in the sample with probability exactly k / n.
 * Test: run many streams, count how often each position is chosen - each count must
 * be close to T * k / n (within 5 standard deviations), and samples have no repeats.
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
