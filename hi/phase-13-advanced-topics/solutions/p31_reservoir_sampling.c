/* प्रश्न 31: ऐसी stream से k items UNIFORMLY random चुनें जिसकी लंबाई आपको
 *             पहले से नहीं पता (log lines, sensor readings), मेमोरी में सिर्फ़ k रखते हुए।
 * Reservoir sampling (Algorithm R): पहले k रखें; i-वें item (0-based,
 * i >= k) के लिए [0, i] में j निकालें; अगर j < k, यह slot j बदलता है।
 * हर item sample में ठीक k / n probability से आता है।
 * Test: कई streams चलाएँ, गिनें हर position कितनी बार चुनी गई - हर गिनती
 * T * k / n के पास होनी चाहिए (5 standard deviations के अंदर), और samples में कोई दोहराव नहीं।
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
