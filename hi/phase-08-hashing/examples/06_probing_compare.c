/* उदाहरण 06: Linear बनाम quadratic बनाम double hashing - हर search पर औसत probes।
 *
 *   linear:    i, i+1, i+2, i+3 ...           सरल, cache-friendly, पर CLUSTERS बनाता है
 *   quadratic: i, i+1, i+4, i+9 ... (i + j^2) primary clusters तोड़ता है
 *   double:    i, i+s, i+2s ...   s = h2(k)   हर key का अपना step - "ideal" के सबसे क़रीब
 *
 * सिद्धांत (uniform hashing), सफल search, load factor a:
 *   linear ~ (1 + 1/(1-a)) / 2         double ~ (1/a) ln(1/(1-a))
 * Table आकार एक prime P है ताकि double hashing का step हर slot तक पहुँचे।
 * (Prime table पर quadratic probing slot मिलने की गारंटी सिर्फ़ a <= 0.5 तक देता है;
 *  इस demo में हम 0.9 पर रुकते हैं और random keys संयोग से हमेशा fit हो जाती हैं - README देखें।)
 */
#include <stdio.h>
#include <stdint.h>
#include <math.h>
#include <string.h>

#define P 10007                                       /* prime table आकार */
static uint32_t key[P]; static char used[P];

static uint32_t h1(uint32_t k) { return k % P; }
static uint32_t h2(uint32_t k) { return 1 + (k / P) % (P - 1); }   /* step 1..P-1 में, कभी 0 नहीं */

static int slot(uint32_t k, int j, int kind)          /* j-वाँ probe स्थान */
{
    if (kind == 0) return (int)((h1(k) + (uint64_t)j) % P);
    if (kind == 1) return (int)((h1(k) + (uint64_t)j * j) % P);
    return (int)((h1(k) + (uint64_t)j * h2(k)) % P);
}

static double run(int kind, double load)
{
    memset(used, 0, sizeof used);
    int n = (int)(load * P);
    uint32_t x = 12345;
    uint32_t keys[P];
    for (int i = 0; i < n; i++) {
        x ^= x << 13; x ^= x >> 17; x ^= x << 5;      /* xorshift random keys */
        keys[i] = x;
        for (int j = 0; j < P; j++) { int s = slot(x, j, kind); if (!used[s]) { used[s] = 1; key[s] = x; break; } }
    }
    long probes = 0;
    for (int i = 0; i < n; i++)
        for (int j = 0; ; j++) { probes++; if (key[slot(keys[i], j, kind)] == keys[i]) break; }
    return (double)probes / n;
}

int main(void)
{
    printf("load   linear  quadratic  double   | theory linear  double\n");
    double loads[] = {0.25, 0.5, 0.75, 0.9};
    for (int i = 0; i < 4; i++) {
        double a = loads[i];
        printf("%.2f  %7.2f  %9.2f  %6.2f   | %13.2f  %6.2f\n", a, run(0, a), run(1, a), run(2, a),
               (1 + 1 / (1 - a)) / 2, (1 / a) * log(1 / (1 - a)));
    }
    return 0;
}
