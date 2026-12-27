/* Example 06: Linear vs quadratic vs double hashing - har search par average probes.
 *
 *   linear:    i, i+1, i+2, i+3 ...           saral, cache-friendly, par CLUSTERS banata hai
 *   quadratic: i, i+1, i+4, i+9 ... (i + j^2) primary clusters todta hai
 *   double:    i, i+s, i+2s ...   s = h2(k)   har key ka apna step - "ideal" ke sabse kareeb
 *
 * Theory (uniform hashing), safal search, load factor a:
 *   linear ~ (1 + 1/(1-a)) / 2         double ~ (1/a) ln(1/(1-a))
 * Table size ek prime P hai taaki double hashing ka step har slot tak pahunche.
 * (Prime table par quadratic probing slot milne ki guarantee sirf a <= 0.5 tak deta hai;
 *  is demo mein hum 0.9 par rukte hain aur random keys sanyog se hamesha fit ho jaati hain - README dekho.)
 */
#include <stdio.h>
#include <stdint.h>
#include <math.h>
#include <string.h>

#define P 10007                                       /* prime table size */
static uint32_t key[P]; static char used[P];

static uint32_t h1(uint32_t k) { return k % P; }
static uint32_t h2(uint32_t k) { return 1 + (k / P) % (P - 1); }   /* step 1..P-1 mein, kabhi 0 nahi */

static int slot(uint32_t k, int j, int kind)          /* j-th probe position */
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
